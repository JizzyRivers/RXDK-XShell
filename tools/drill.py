"""Follow the call that never returns: trace a function's calls, then recurse.

Usage: python drill.py <original function address> <work dir>
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
A = ROOT / "analysis"
image = (A / "xshell.exe").read_bytes()
DELTA = int((A / "delta.txt").read_text())  # carried .text block: new - original
functions = {int(l.split("\t")[0], 16): int(l.split("\t")[1])
             for l in (A / "functions.tsv").read_text(encoding="utf-8").splitlines()}


def thunk(t):
    if 0x77A60 <= t < 0x79800 and image[t - 0x10000] == 0xE9:
        return t + 5 + struct.unpack_from("<i", image, t - 0x10000 + 1)[0]
    return t


def shift(address):
    if 0x11000 <= address < 0x2CBA0:
        return 0x1000
    if 0x77A60 <= address < 0xDF88A:
        return DELTA
    return None


def calls(start):
    found = []
    for line in (A / "refs.tsv").read_text(encoding="utf-8").splitlines():
        a, _, t = line.split("\t")
        a = int(a, 16)
        if start <= a < start + functions[start] and image[a - 0x10000] in (0xE8, 0xFF):
            targets = [int(v, 16) for v in t.split(",") if v and ":" not in v]
            found.append((a, thunk(targets[0]) if targets else 0))
    return found


function, work = int(sys.argv[1], 16), sys.argv[2]
for depth in range(8):
    sites = calls(function)
    if not sites:
        print(f"{function:x} makes no calls: the fault is inside it")
        break
    points = {a + shift(function): (a, target) for a, target in sites}
    output = subprocess.run(
        [sys.executable, str(ROOT / "tools" / "xemu_trace.py"), str(A / "xshell_5849.xbe"),
         str(A / "xshell_5849.map"), work] + [f"{p:x}" for p in points],
        capture_output=True, text=True, cwd=ROOT).stdout
    hits = [int(m, 16) for m in re.findall(r"^hit ([0-9a-f]+)\s", output, re.M)]
    hits = [h for h in hits if h in points]
    if not hits:
        print(f"{function:x}: none of its calls was reached: the fault is before the first one")
        break
    site, target = points[hits[-1]]
    print(f"in {function:x}: last call reached is at {site:x} -> {target:x} "
          f"({len(hits)} of {len(sites)} sites hit)")
    if target not in functions or shift(target) is None:
        print("target is a library, import or indirect call; stopping here")
        break
    function = target
