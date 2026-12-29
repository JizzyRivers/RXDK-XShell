"""Check the virtual tables in src/ against the console's binary.

Every slot of the linked program's tables must hold the function that
tools/console_functions.tsv gives for the console's, no slot may be missing
from the end, and the same type information must come before them. Run after
tools/relink_rxdk.sh.

Usage: python tools/test_vtables.py
"""
import re
import struct
import sys

import console_map
import delink
from console_map import EXE, ROOT, read

PURE_CALL = 0x92459  # the console's __purecall


def word(address):
    return delink.u32(address)


def through_thunk(va):
    """Where an incremental-link thunk goes; other addresses are unchanged."""
    if va in delink.THUNKS and delink.image[va - delink.BASE] == 0xE9:
        return (va + 5 + struct.unpack_from("<i", delink.image, va + 1 - delink.BASE)[0]) & 0xFFFFFFFF
    return va


def is_code_address(va, functions):
    """True for a word that could be another slot, listed by the analysis or not."""
    return delink.CODE_START <= va < delink.APP_CODE.stop and not delink.is_wide_text(va, functions)


def type_name(info, at):
    """The class named by the type information at `info`; `at` reads bytes."""
    descriptor = struct.unpack("<I", at(info + 12, 4))[0]
    return at(descriptor + 8, 64).split(b"\0")[0]


def adjustor_failures(adjustors, names, symbols, exe):
    """Each jump moves `this` back as far as the console's, to the same method."""
    failures = []
    for address, (name, back) in adjustors.items():
        theirs = delink.image[address - delink.BASE:address - delink.BASE + 8]
        jump = through_thunk((address + 8 + struct.unpack("<i", theirs[4:8])[0]) & 0xFFFFFFFF)
        if theirs[:4] != bytes([0x83, 0xE9, back, 0xE9]):
            failures.append(f"{name}: the console's jump does not move `this` by {back}")
            continue
        at = symbols.get("_" + name)
        ours = read(exe, at, 8) if at else b""
        if ours[:4] != theirs[:4] or \
                (at + 8 + struct.unpack("<i", ours[4:8])[0]) != symbols.get(names.get(jump)):
            failures.append(f"{name}: the program's jump differs")
    return failures


def main():
    tables, adjustors = [], {}
    for path in sorted((ROOT / "src").glob("*.cpp")):
        source = path.read_text(encoding="utf-8")
        tables += re.findall(r"^// ([0-9a-f]{8})\nconst VTable<(\d+)> (\w+) = \{\n    (\w+),\n    \{\n(.*?)    \},",
                             source, re.M | re.S)
        for address, back in re.findall(r"^ADJUSTOR\(Adjust_([0-9a-f]+), (\d+), ", source, re.M):
            adjustors[int(address, 16)] = (f"Adjust_{address}", int(back))
    names = console_map.functions()
    # What a slot of the console's holds, and what ours must hold for it.
    names.update({address: "_" + name for address, (name, _) in adjustors.items()})
    names[PURE_CALL] = "_PureCall"
    functions = {int(l.split("\t")[0], 16)
                 for l in (delink.A / "functions.tsv").read_text(encoding="utf-8").splitlines()}
    functions |= set(names)
    symbols = console_map.symbols()
    exe = EXE.read_bytes()
    original = lambda a, n: delink.image[a - delink.BASE:a - delink.BASE + n]
    starts = {int(t[0], 16) for t in tables}

    failures, total = [], 0
    for address, count, name, info, body in tables:
        address = int(address, 16)
        slots = len(re.findall(r"\b(?:PLAIN_)?SLOT\(", body))
        total += int(count)
        if slots != int(count):
            failures.append(f"{name}: declared with {count} slots, lists {slots}")
        ours = symbols.get("_" + name)
        if ours is None:
            failures.append(f"{name}: not in the linked program")
            continue
        for i in range(int(count)):
            target = through_thunk(word(address + 4 * i))
            symbol = names.get(target)
            if symbol not in symbols:
                failures.append(f"{name} slot {i}: nothing in the program for {target:08x}")
            elif struct.unpack("<I", read(exe, ours + 4 + 4 * i, 4))[0] != symbols[symbol]:
                failures.append(f"{name} slot {i}: the program does not hold {symbol}")
        end = address + 4 * int(count)
        if end not in starts and is_code_address(word(end), functions):
            failures.append(f"{name}: the console's table goes on after {count} slots")
        theirs = word(address - 4)
        held = struct.unpack("<I", read(exe, ours, 4))[0]
        if (info == "nullptr") != (theirs == 0) or (held == 0) != (theirs == 0):
            failures.append(f"{name}: type information is missing or unexpected")
        elif theirs and type_name(held, lambda a, n: read(exe, a, n)) != type_name(theirs, original):
            failures.append(f"{name}: type information names another class")
    failures += adjustor_failures(adjustors, names, symbols, exe)
    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures or not tables else 'OK'}: {len(tables)} tables, {total} slots, "
          f"{len(adjustors)} adjustors checked")
    return 1 if failures or not tables else 0


if __name__ == "__main__":
    sys.exit(main())
