"""Check the variables src/ took over from the console's data.

Each must have one definition, no other reader of the console's copy, and the
value the console's binary gave it. Run after tools/relink_rxdk.sh.

Usage: python tools/test_variables.py
"""
import re
import struct
import sys

import delink

ROOT = delink.ROOT
EXE = ROOT / "analysis" / "xshell_rxdk.exe"
MAP = ROOT / "analysis" / "xshell_rxdk.map"
# The console's static objects that are still where it kept them. Their members are
# reached through the object, so no reference names them: a "variable" inside one
# is a member, and moving it would split the object. Sizes are from src/.
OBJECTS = [(0x1C5050, 0x26C, "g_settings"), (0x1C5830, 0xD4, "g_frame"),
           (0x1C5908, 0x418, "g_config"), (0x1C5D28, 0x50, "g_hardDisk"),
           (0x1C5DA0, 8 * 0x64, "g_memoryUnitData"), (0x1C60C0, 0x24, "g_programList")]

def read(exe, address, size):
    """Bytes at a virtual address of the linked program; zeros where it holds none."""
    header = struct.unpack_from("<I", exe, 0x3C)[0]
    count = struct.unpack_from("<H", exe, header + 6)[0]
    optional = struct.unpack_from("<H", exe, header + 20)[0]
    base = struct.unpack_from("<I", exe, header + 24 + 28)[0]
    for i in range(count):
        virtual, rva, stored, raw = struct.unpack_from("<IIII", exe, header + 24 + optional + 40 * i + 8)
        offset = address - base - rva
        if 0 <= offset < max(virtual, stored):
            return exe[raw + offset:raw + min(offset + size, stored)].ljust(size, b"\0")
    raise ValueError(f"{address:08x} is in no section")

def main():
    moved = delink.moved_variables()
    failures = []
    declared = len(re.findall(r"^extern (?!\"C\")", (ROOT / "src" / "variables.h").read_text(), re.M))
    if len(moved) != declared:
        failures.append(f"{declared} declared in variables.h, {len(moved)} checked")
    ordered = sorted(moved)
    for (a, size, _, name), (b, _, _, other) in zip(ordered, ordered[1:]):
        if a + size > b:
            failures.append(f"{name} overlaps {other}")
    readers = [int(line.split("\t")[0], 16) for line in
               (ROOT / "analysis" / "data_refs.tsv").read_text().splitlines()]
    text = MAP.read_text(encoding="utf-8", errors="replace")
    exe = EXE.read_bytes()
    for address, size, initial, name in moved:
        for start, length, owner in OBJECTS:
            if address < start + length and start < address + size:
                failures.append(f"{name} is part of {owner}")
        if any(address <= value < address + size for value in readers):
            failures.append(f"{name}: the console's copy is still read")
        found = re.search(rf"^([0-9a-f]+)\s.*\s_{name}$", text, re.M)
        if not found:
            failures.append(f"{name}: not in the linked program")
            continue
        where = 0x10000 + int(found.group(1), 16)  # lld's map is relative to the image base
        if read(exe, where, size) != initial.to_bytes(size, "little"):
            failures.append(f"{name}: does not start as the console's did")
    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures else 'OK'}: {len(moved)} variables defined in src/")
    return 1 if failures else 0

if __name__ == "__main__":
    sys.exit(main())
