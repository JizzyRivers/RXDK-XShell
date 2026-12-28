"""Write analysis/names.tsv (address, symbol) for the decompiler.

Usage: python make_names.py <xdk xbox lib dir>
"""
import sys
from pathlib import Path

from delink import A, kernel_imports

names = {}
for line in (A / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
    addr, _, _, status, name, _, _ = line.split("\t")
    if status == "named":
        names[int(addr, 16)] = name
for slot, name in kernel_imports(Path(sys.argv[1])).items():
    names[slot] = name
names[0x2C7FF] = "_main"
(A / "names.tsv").write_text("".join(f"{a:08x}\t{n}\n" for a, n in sorted(names.items())), encoding="utf-8")
print(len(names), "names")
