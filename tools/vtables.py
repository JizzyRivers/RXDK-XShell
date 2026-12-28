"""List the virtual tables of the control classes, slot by slot."""
import contextlib, io, runpy
from pathlib import Path

with contextlib.redirect_stdout(io.StringIO()):
    g = runpy.run_path(str(Path(__file__).with_name("classes.py")))
tables, parents, functions, shell = g["tables"], g["parents"], g["functions"], g["shell"]
wanted = [n for n, p in parents.items() if "CInteractiveControl" in p or n == "CInteractiveControl"]
for table, (name, methods) in sorted(tables.items(), key=lambda t: (len(parents.get(t[1][0], [])), t[1][0])):
    if name in wanted:
        slots = " ".join(f"{m:x}{'*' if m in shell else ''}/{functions.get(m, (0, ''))[0]}" for m in methods)
        print(f"{table:x} {name} [{len(methods)}] <- {','.join(parents[name])}\n   {slots}")
