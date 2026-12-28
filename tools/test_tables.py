"""Check the constant tables in src/tables.cpp against the console's binary.

Each must hold what the console's holds. A pointer to text is followed on both
sides, so it is the text that is compared. Run after tools/relink_rxdk.sh.

Usage: python tools/test_tables.py
"""
import re
import struct
import sys

import delink
from test_variables import EXE, MAP, read

# name, console address, number of entries, one entry's fields: struct codes,
# and "t" for a pointer to UTF-16 text. A count of None is a single string.
TABLES = [
    ("g_noMeridiem", 0x1D3CE8, None, ""),
    ("g_dateFormat", 0x1D3DF0, None, ""),
    ("g_longDateFormat", 0x1D412C, None, ""),
    ("g_longYearFirstFormat", 0x1D4170, None, ""),
    ("g_passLeftTrigger", 0x1D404C, None, ""),
    ("g_passRightTrigger", 0x1D4050, None, ""),
    ("g_passY", 0x1D4054, None, ""),
    ("g_passX", 0x1D4058, None, ""),
    ("g_passRight", 0x1D405C, None, ""),
    ("g_passLeft", 0x1D4060, None, ""),
    ("g_passDown", 0x1D4064, None, ""),
    ("g_passUp", 0x1D4068, None, ""),
    ("g_emptyTitle", 0x1D3E28, None, ""),
    ("g_narrowFormat", 0x1D3E38, None, ""),
    ("g_defaultEepromKey", 0x7EDA8, 16, "B"),
    ("g_crcTable", 0x7EDB8, 256, "I"),
    ("g_unitBits", 0x1BC750, 8, "I"),
    ("g_unitBits", 0x1BC554, 8, "I"),   # the console kept three copies
    ("g_unitBits", 0x1BDD88, 8, "I"),
    ("g_languages", 0x1BCB98, 9, "II"),
    ("g_clusters", 0x1BCFB8, 5, "II"),
    ("g_countries", 0x1BCFE0, 24, "II"),
    ("g_liveErrors", 0x1BD0A0, 0x152, "It"),
    ("g_timeZones", 0x1C1DC0, 75, "IHhhhtBBBBtBBBB"),
]


def text(at):
    """The UTF-16 string at an address, given a reader of two bytes at a time."""
    out = b""
    while (pair := at(len(out))) != b"\0\0":
        out += pair
    return out.decode("utf-16le")


def entries(at, address, count, fields):
    """The table at an address as values, with text pointers followed."""
    if count is None:
        return text(lambda n: at(address + n, 2))
    layout = "<" + fields.replace("t", "I")
    size = struct.calcsize("=" + layout[1:])
    # None of these has padding between its fields.
    out = []
    for i in range(count):
        values = list(struct.unpack(layout, at(address + size * i, size)))
        codes = [c for c in fields]
        for n, code in enumerate(codes):
            if code == "t" and values[n]:
                values[n] = text(lambda k, p=values[n]: at(p + k, 2))
        out.append(tuple(values))
    return out


def original(address, size):
    return delink.image[address - delink.BASE:address - delink.BASE + size]


def main():
    linked = MAP.read_text(encoding="utf-8", errors="replace")
    exe = EXE.read_bytes()
    failures = []
    for name, address, count, fields in TABLES:
        found = re.search(rf"^([0-9a-f]+)\s.*\s_{name}$", linked, re.M)
        if not found:
            failures.append(f"{name}: not in the linked program")
            continue
        where = 0x10000 + int(found.group(1), 16)
        ours = entries(lambda a, n: read(exe, a, n), where, count, fields)
        theirs = entries(original, address, count, fields)
        if ours != theirs:
            failures.append(f"{name}: not what the console has at {address:08x}")
    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures else 'OK'}: {len(TABLES)} tables checked")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
