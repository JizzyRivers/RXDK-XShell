"""Check the variables src/ defines in place of the console's data.

Each must be in the linked program and start with the value the console's
binary gave it. Run after tools/relink_rxdk.sh.

Usage: python tools/test_variables.py
"""
import sys

import console_map
import delink


def main():
    moved = console_map.variables()
    failures = []
    ordered = sorted(moved)
    for (a, size, name), (b, _, other) in zip(ordered, ordered[1:]):
        if a + size > b:
            failures.append(f"{name} overlaps {other}")
    symbols = console_map.symbols()
    exe = console_map.EXE.read_bytes()
    for address, size, name in moved:
        where = symbols.get("_" + name)
        if where is None:
            failures.append(f"{name}: not in the linked program")
            continue
        theirs = delink.image[address - delink.BASE:address - delink.BASE + size].ljust(size, b"\0")
        if console_map.read(exe, where, size) != theirs:
            failures.append(f"{name}: does not start as the console's did")
    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures or not moved else 'OK'}: {len(moved)} variables defined in src/")
    return 1 if failures or not moved else 0


if __name__ == "__main__":
    sys.exit(main())
