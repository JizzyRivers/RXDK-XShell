"""Summarize analysis/functions.tsv: size per section and .text -> library calls."""
import collections
from pathlib import Path

path = Path(__file__).resolve().parent.parent / "analysis" / "functions.tsv"
funcs = {}
for line in path.read_text(encoding="utf-8").splitlines():
    addr, size, section, name, callees = line.split("\t")
    funcs[addr] = (int(size), section, name, [c for c in callees.split(",") if c])

count, size_by, named = collections.Counter(), collections.Counter(), collections.Counter()
for size, section, name, _ in funcs.values():
    count[section] += 1
    size_by[section] += size
    named[section] += not name.startswith(("FUN_", "thunk_FUN_"))

print(f"{'section':8} {'funcs':>6} {'bytes':>8} {'named':>6}")
for s in sorted(count, key=size_by.get, reverse=True):
    print(f"{s:8} {count[s]:6} {size_by[s]:8} {named[s]:6}")

boundary = collections.defaultdict(set)
for _, section, _, callees in funcs.values():
    if section != ".text":
        continue
    for c in callees:
        if c in funcs and funcs[c][1] != ".text":
            boundary[funcs[c][1]].add(c)
print("\nDistinct library functions called from .text:")
for s, targets in sorted(boundary.items(), key=lambda kv: -len(kv[1])):
    print(f"  {s:8} {len(targets)}")
