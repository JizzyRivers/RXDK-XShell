"""List the calls from XShell's own code that a relink does not send to a library.

Usage: python gaps.py <library dir> [--all]
A call target outside the application stays on the copy carried over from the
console's binary unless it has a single matched name that a linked library
exports. Each such target is listed with the reason.
"""
import collections
import struct
import sys
from pathlib import Path

from delink import (A, APP_CODE, BASE, CODE_START, LAST_FUNC, RXDK_CRT, RXDK_NAMES, image,
                    load_sections)
from match_symbols import public_symbols


def thunk(va):
    if 0 <= va - BASE < len(image) - 5 and 0x77A65 <= va < 0x79716 and image[va - BASE] == 0xE9:
        return (va + 5 + struct.unpack_from("<i", image, va + 1 - BASE)[0]) & 0xFFFFFFFF
    return va


def app(va):
    return CODE_START <= va < LAST_FUNC + 0x400 or va in APP_CODE or 0x77A65 <= va < 0x79716


def main(lib_dir):
    exported = set()
    for path in Path(lib_dir).glob("*.[lL]ib"):
        exported |= public_symbols(path)
    symbols = {}
    for line in (A / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        addr, _, _, status, name, _, _ = line.split("\t")
        symbols[int(addr, 16)] = (status, name)
    sections = load_sections()
    # For an RXDK library directory, delink.py's overrides count as linked.
    rxdk = not (Path(lib_dir) / "xboxkrnl.lib").exists()
    overridden = dict(RXDK_CRT) if rxdk else {}
    if rxdk:
        overridden.update({a: n for a, n in RXDK_NAMES.items() if n in exported})
    calls = collections.Counter()
    for line in (A / "refs.tsv").read_text(encoding="utf-8").splitlines():
        addr, length, targets = line.split("\t")
        addr = int(addr, 16)
        if not app(addr) or image[addr - BASE] not in (0xE8, 0xE9):
            continue
        for target in (int(t, 16) for t in targets.split(",") if t and ":" not in t):
            target = thunk(target)
            if not app(target):
                calls[target] += 1
    rows = []
    for target, count in calls.items():
        section = next((s[0] for s in sections if s[1] <= target < s[2]), "?")
        status, name = symbols.get(target, ("unmatched", ""))
        if target in overridden or status == "named" and name in exported:
            continue
        reason = {"named": "name not exported", "ambiguous": "several matches"}.get(status, "no match")
        rows.append((section, reason, target, count, name))
    print(f"library targets called by the application: {len(calls)}, on carried code: {len(rows)}")
    for row, n in sorted(collections.Counter((s, r) for s, r, *_ in rows).items()):
        print(f"  {row[0]:9} {row[1]:18} {n}")
    for section, reason, target, count, name in sorted(rows):
        print(f"{section}\t{reason}\t{target:08x}\t{count}\t{name[:150]}")


if __name__ == "__main__":
    main(sys.argv[1])
