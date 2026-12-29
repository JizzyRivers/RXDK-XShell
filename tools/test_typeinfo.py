"""Check the type information in src/typeinfo.cpp against the console's binary.

Each locator and named type is followed in the console's binary and the linked
program together. DynamicCast tells classes apart by the address of their type
descriptor, so one console descriptor must be exactly one of ours. Run after
tools/relink_rxdk.sh.

Usage: python tools/test_typeinfo.py
"""
import re
import struct
import sys

import delink
from console_map import EXE, MAP, ROOT, read


class Differ:
    def __init__(self, exe):
        self.exe = exe
        self.types = {}
        self.failures = []

    def words(self, theirs, ours, count):
        return (struct.unpack(f"<{count}I", delink.image[theirs - delink.BASE:theirs - delink.BASE + 4 * count]),
                struct.unpack(f"<{count}I", read(self.exe, ours, 4 * count)))

    def type(self, theirs, ours):
        if self.types.setdefault(theirs, ours) != ours:
            self.failures.append(f"type {theirs:08x} is defined twice")
        at = theirs + 8 - delink.BASE
        name = delink.image[at:delink.image.index(b"\0", at) + 1]
        if read(self.exe, ours + 8, len(name)) != name:
            self.failures.append(f"type {theirs:08x}: the name differs from {name!r}")

    def locator(self, theirs, ours):
        a, b = self.words(theirs, ours, 5)
        if a[:3] != b[:3]:
            self.failures.append(f"locator {theirs:08x}: offsets {b[:3]}, the console has {a[:3]}")
        self.type(a[3], b[3])
        a, b = self.words(a[4], b[4], 4)
        if a[:3] != b[:3]:
            self.failures.append(f"locator {theirs:08x}: hierarchy {b[:3]}, the console has {a[:3]}")
            return
        for x, y in zip(*self.words(a[3], b[3], a[2])):
            base_a, base_b = self.words(x, y, 6)
            if base_a[1:] != base_b[1:]:
                self.failures.append(f"base {x:08x}: {base_b[1:]}, the console has {base_a[1:]}")
            self.type(base_a[0], base_b[0])


def main():
    source = (ROOT / "src" / "typeinfo.cpp").read_text(encoding="utf-8")
    locators = re.findall(r'^extern "C" const Locator (\w+) = .*// ([0-9a-f]{8})$', source, re.M)
    types = re.findall(r'^extern "C" TypeDescriptor<\d+> (\w+) = .*// ([0-9a-f]{8})$', source, re.M)
    linked = MAP.read_text(encoding="utf-8", errors="replace")
    symbols = {name: 0x10000 + int(at, 16)
               for at, name in re.findall(r"^([0-9a-f]+)\s.*\s(_\w+)$", linked, re.M)}
    differ = Differ(EXE.read_bytes())
    for follow, entries in ((differ.locator, locators), (differ.type, types)):
        for name, address in entries:
            if "_" + name not in symbols:
                differ.failures.append(f"{name}: not in the linked program")
            else:
                follow(int(address, 16), symbols["_" + name])
    failures = differ.failures
    for line in failures[:40]:
        print("FAIL:", line)
    bad = failures or not locators
    print(f"{'FAIL' if bad else 'OK'}: {len(locators)} locators, {len(differ.types)} types, "
          f"{len(failures)} failures")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
