"""Size the unnamed .text code and attribute it to classes and callers."""
import bisect, collections, contextlib, io, re, runpy, struct
from pathlib import Path

with contextlib.redirect_stdout(io.StringIO()):
    g = runpy.run_path(str(Path(__file__).with_name("classes.py")))
tables, parents, image, A = g["tables"], g["parents"], g["image"], g["A"]
functions, shell, resolve = g["functions"], g["shell"], g["resolve"]
status, callees = {}, {}
for line in (A / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
    r = line.split("\t")
    status[int(r[0], 16)] = r[3]
for line in (A / "functions.tsv").read_text(encoding="utf-8").splitlines():
    r = line.split("\t")
    callees[int(r[0], 16)] = [resolve(int(c, 16)) for c in r[4].split(",") if c and ":" not in c]

text = sorted(a for a, (s, sec) in functions.items() if sec == ".text" and a >= 0x79800)
unnamed = {a for a in text if status.get(a) == "unmatched"}
print(f".text functions {len(text)}, unnamed {len(unnamed)}, {sum(functions[a][0] for a in unnamed)} bytes")

# Contiguous stretches that are mostly unnamed.
STEP = 0x1000
block = collections.defaultdict(lambda: [0, 0, 0])
for a in text:
    b = block[a // STEP]
    b[0] += a in unnamed
    b[1] += 1
    b[2] += functions[a][0] if a in unnamed else 0
runs = []
for k in sorted(block):
    u, n, size = block[k]
    if u * 2 < n:
        continue
    if runs and k - runs[-1][1] <= 1:
        runs[-1][1:] = [k, runs[-1][2] + u, runs[-1][3] + size]
    else:
        runs.append([k, k, u, size])

def strings_in(lo, hi):
    found = []
    for i in range(lo, hi - 3):
        v = struct.unpack_from("<I", image, i - 0x10000)[0] - 0x10000
        if 0 < v < len(image) - 40:
            m = re.match(rb"(?:[\x20-\x7e]\0){6,}|[\x20-\x7e]{8,}", image[v:v + 40])
            if m:
                s = m.group().replace(b"\0", b"").decode()
                if s not in found:
                    found.append(s)
    return found

virtual = {m: n for n, methods in tables.values() for m in methods}
from_shell = {c for a in shell for c in callees.get(a, [])}
for lo, hi, u, size in runs:
    lo, hi = lo * STEP, (hi + 1) * STEP
    inside = [a for a in unnamed if lo <= a < hi]
    names = collections.Counter(virtual[a] for a in inside if a in virtual)
    print(f"\n{lo:#x}-{hi:#x}: {u} unnamed, {size} bytes; "
          f"{sum(a in from_shell for a in inside)} called by XShell; "
          f"{sum(a in virtual for a in inside)} in class tables {list(names)[:5]}")
    print("   strings:", strings_in(lo, hi)[:6])
