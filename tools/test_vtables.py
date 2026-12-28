"""Check the virtual tables in src/vtables.cpp against the console's binary.

Every slot must name the function the console's table reaches, no slot may be
missing from the end, and the linked program must hold those functions'
addresses with the same type information before them. Run after
tools/relink_rxdk.sh.

Usage: python tools/test_vtables.py
"""
import re
import struct
import sys

import delink
from test_variables import EXE, MAP, ROOT, read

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


def left_behind():
    """Tables src/ still takes from the console: ones reaching its own functions."""
    replaced = delink.source_addresses()[0]
    out = []
    for path in sorted((ROOT / "src").glob("*.[ch]*")):
        if path.name == "vtables.cpp":
            continue
        for name, address in re.findall(r"(\w+)(?:\[\w*\])?\s+XS_ORIGINAL\(([0-9a-f]{8})\)",
                                        path.read_text(encoding="utf-8")):
            address = int(address, 16)
            if delink.CODE_START <= address < delink.APP_CODE.stop \
                    and any(through_thunk(word(address + 4 * i)) in replaced for i in range(3)):
                out.append(f"{path.name}: {name} is a table still in the console's binary")
    return out


def main():
    source = (ROOT / "src" / "vtables.cpp").read_text(encoding="utf-8")
    declared = {name: (int(address, 16), macro) for name, macro, address in re.findall(
        r'^extern "C" \w+ (\w+)(?:\(\)|\[\]) (XS_SLOT|XS_ORIGINAL)\(([0-9a-f]{8})\);', source, re.M)}
    tables = re.findall(r"^// ([0-9a-f]{8})\nconst VTable<(\d+)> (\w+) = \{\n    (\w+),\n    \{\n(.*?)    \},",
                        source, re.M | re.S)
    functions = {int(l.split("\t")[0], 16)
                 for l in (delink.A / "functions.tsv").read_text(encoding="utf-8").splitlines()}
    functions |= delink.source_addresses()[0]
    linked = MAP.read_text(encoding="utf-8", errors="replace")
    symbols = {name: 0x10000 + int(at, 16)
               for at, name in re.findall(r"^([0-9a-f]+)\s.*\s(_\w+)$", linked, re.M)}
    exe = EXE.read_bytes()
    original = lambda a, n: delink.image[a - delink.BASE:a - delink.BASE + n]
    starts = {int(t[0], 16) for t in tables}

    failures, total = [], 0
    for address, count, name, info, body in tables:
        address, slots = int(address, 16), re.findall(r"SLOT\((\w+)\)", body)
        total += len(slots)
        if len(slots) != int(count):
            failures.append(f"{name}: declared with {count} slots, lists {len(slots)}")
        ours = symbols.get("_" + name)
        if ours is None:
            failures.append(f"{name}: not in the linked program")
            continue
        for i, slot in enumerate(slots):
            target, macro = declared[slot]
            if through_thunk(word(address + 4 * i)) != target:
                failures.append(f"{name} slot {i}: {slot} is not what the console has")
            symbol = f"_xs_{'new' if macro == 'XS_SLOT' else 'at'}_{target:08x}"
            if symbol not in symbols or struct.unpack("<I", read(exe, ours + 4 + 4 * i, 4))[0] != symbols[symbol]:
                failures.append(f"{name} slot {i}: the program does not hold {symbol}")
        end = address + 4 * len(slots)
        if end not in starts and is_code_address(word(end), functions):
            failures.append(f"{name}: the console's table goes on after {len(slots)} slots")
        theirs = word(address - 4)
        held = struct.unpack("<I", read(exe, ours, 4))[0]
        if (info == "nullptr") != (theirs == 0) or (held == 0) != (theirs == 0):
            failures.append(f"{name}: type information is missing or unexpected")
        elif theirs and type_name(held, lambda a, n: read(exe, a, n)) != type_name(theirs, original):
            failures.append(f"{name}: type information names another class")
    failures += left_behind()
    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures or not tables else 'OK'}: {len(tables)} tables, {total} slots checked")
    return 1 if failures or not tables else 0


if __name__ == "__main__":
    sys.exit(main())
