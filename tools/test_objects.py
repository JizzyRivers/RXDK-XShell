"""Check that src/objects.cpp's objects start as the console's did.

Run after tools/relink_rxdk.sh.

Usage: python tools/test_objects.py
"""
import re
import sys

import delink
from console_map import EXE, MAP, ROOT, read


def initial(address, size):
    """The console's bytes before anything runs; memory it holds none for is zero."""
    for name, low, high in delink.load_sections():
        if low <= address < high:
            break
    return delink.image[address - delink.BASE:address - delink.BASE + size].ljust(size, b"\0")


def main():
    source = (ROOT / "src" / "objects.cpp").read_text(encoding="utf-8")
    source += (ROOT / "src" / "button_hints.cpp").read_text(encoding="utf-8")
    entries = re.findall(r"\b(g_\w+)\b[^\n]*?// ([0-9a-f]{8})$", source, re.M)
    linked = MAP.read_text(encoding="utf-8", errors="replace")
    symbols = {name: 0x10000 + int(at, 16)
               for at, name in re.findall(r"^([0-9a-f]+)\s.*\s(_\w+)$", linked, re.M)}
    exe = EXE.read_bytes()
    failures = []
    for name, address in entries:
        address = int(address, 16)
        if "_" + name not in symbols:
            failures.append(f"{name}: not in the linked program")
            continue
        # g_buttonHints's six picture and label pointers come before its numbers;
        # every other object is checked over its first word or whole size.
        size = 0x68 if name == "g_buttonHints" else 4
        if read(exe, symbols["_" + name], size) != initial(address, size):
            failures.append(f"{name}: does not start as the console's did")
    for line in failures:
        print("FAIL:", line)
    bad = failures or len(entries) < 12
    print(f"{'FAIL' if bad else 'OK'}: {len(entries)} objects checked")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
