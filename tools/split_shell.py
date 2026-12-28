"""Separate XShell's own code from library code and list what it calls.

XShell was linked incrementally: a table of 5-byte jumps at the start of .text
leads only to the functions of its own object files. Those sit at the front of
the XONLINE section, ahead of the real Xbox Live library code.

Reads analysis/{xshell.exe,functions.tsv,symbols.tsv}.
Writes analysis/shell_functions.tsv and analysis/shell_dependencies.tsv.
"""
import collections
import struct
from pathlib import Path

A = Path(__file__).resolve().parent.parent / "analysis"
BASE = 0x10000

image = (A / "xshell.exe").read_bytes()
funcs = {}
for line in (A / "functions.tsv").read_text(encoding="utf-8").splitlines():
    addr, size, section, name, callees = line.split("\t")
    funcs[int(addr, 16)] = (int(size), section, name, [c for c in callees.split(",") if c])
symbols = {}
for line in (A / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
    addr, _, _, status, name, rxdk, _ = line.split("\t")
    symbols[int(addr, 16)] = (status, name, rxdk)


def thunk_target(addr):
    size, section, _, _ = funcs.get(addr, (0, "", "", []))
    if section == ".text" and size == 5 and image[addr - BASE] == 0xE9:
        return addr + 5 + struct.unpack_from("<i", image, addr - BASE + 1)[0]
    return None


# The jump table is the block of thunks at the front of .text; a gap of 256
# bytes or more ends it.
targets, last = set(), None
for a in sorted(funcs):
    if funcs[a][1] == ".text" and thunk_target(a) is not None:
        if last is not None and a - last >= 0x100:
            break
        targets.add(thunk_target(a))
        last = a
print(f"jump table: {len(targets)} entries, ends near {last:#x}")
start, end = min(targets), max(targets)
shell = sorted(a for a in funcs if start <= a <= end)

kinds = collections.Counter()
bytes_by_kind = collections.Counter()
with open(A / "shell_functions.tsv", "w", encoding="utf-8") as out:
    out.write("address\tsize\tkind\tname\n")
    for a in shell:
        status, name, _ = symbols[a]
        kind = {"named": "header-generated", "ambiguous": "ambiguous", "unmatched": "own"}[status]
        kinds[kind] += 1
        bytes_by_kind[kind] += funcs[a][0]
        out.write(f"{a:08x}\t{funcs[a][0]}\t{kind}\t{name}\n")

calls = collections.Counter()
for a in shell:
    for c in funcs[a][3]:
        if ":" in c:
            calls[c] += 1
            continue
        t = int(c, 16)
        t = thunk_target(t) or t
        if not start <= t <= end:
            calls[t] += 1

summary = collections.Counter()
with open(A / "shell_dependencies.tsv", "w", encoding="utf-8") as out:
    out.write("target\tsection\tstatus\tname\trxdk_lib\tcallers\n")
    for t, n in sorted(calls.items(), key=lambda kv: str(kv[0])):
        if isinstance(t, str):
            section, status, name, rxdk = "import", "import", t, ""
        else:
            section = funcs.get(t, (0, "?"))[1]
            status, name, rxdk = symbols.get(t, ("unmatched", "", ""))
            t = f"{t:08x}"
        summary["in RXDK" if rxdk else "named, not exported" if status == "named" else status] += 1
        out.write(f"{t}\t{section}\t{status}\t{name}\t{rxdk}\t{n}\n")

print(f"shell code {start:#x}..{end:#x}: {len(shell)} functions, {sum(bytes_by_kind.values())} bytes")
for k in kinds:
    print(f"  {k:17} {kinds[k]:5} functions {bytes_by_kind[k]:7} bytes")
print("calls out of the shell code:", sum(summary.values()), "distinct targets", dict(summary))
