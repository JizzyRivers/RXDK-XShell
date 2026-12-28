"""Group XShell's functions by C++ class, using the RTTI left in the binary.

Writes analysis/classes.tsv (one row per function) and splits
analysis/shell_decomp.c into analysis/classes/<Class>.c.

How a function gets its class:
  virtual   it sits in a virtual table; it belongs to the topmost class in the
            hierarchy whose table holds it (others inherit it)
  builds    it stores a class's table address: a constructor or destructor
            (or a function one was inlined into)
  neighbour it lies between two functions of the same class, so it very likely
            came from the same source file. A guess.
"""
import collections
import re
import shutil
import struct
from pathlib import Path

A = Path(__file__).resolve().parent.parent / "analysis"
BASE = 0x10000
image = (A / "xshell.exe").read_bytes()
END = BASE + len(image)


def u32(va):
    return struct.unpack_from("<I", image, va - BASE)[0] if BASE <= va <= END - 4 else 0


functions = {}
for line in (A / "functions.tsv").read_text(encoding="utf-8").splitlines():
    addr, size, section = line.split("\t")[:3]
    functions[int(addr, 16)] = (int(size), section)
shell = {int(l.split("\t")[0], 16): int(l.split("\t")[1])
         for l in (A / "shell_functions.tsv").read_text(encoding="utf-8").splitlines()[1:]}


def resolve(va):
    """Follow an incremental-link thunk."""
    size, section = functions.get(va, (0, ""))
    # Jump-table slots are not all listed as functions.
    if 0x77A60 <= va < 0x79800 and image[va - BASE] == 0xE9:
        return (va + 5 + struct.unpack_from("<i", image, va + 1 - BASE)[0]) & 0xFFFFFFFF
    return va


# Type descriptors: {vtable, spare, ".?AVName@@"}.
types = {}
for match in re.finditer(rb"\.\?A[UV]([^\x00]+?)@@\x00", image):
    types[match.start() + BASE - 8] = match.group(1).decode("latin1")


def bases_of(locator):
    descriptor = u32(locator + 16)
    count, array = u32(descriptor + 8), u32(descriptor + 12)
    return [types.get(u32(u32(array + 4 * i)), "?") for i in range(1, min(count, 32))]


# A complete object locator points at a type descriptor; a vtable is preceded
# by a pointer to its locator.
locators = {}
for va in range(BASE, END - 20, 4):
    if u32(va) == 0 and u32(va + 12) in types and BASE <= u32(va + 16) < END - 16:
        locators[va] = types[u32(va + 12)]

tables, parents = {}, {}
for va in range(BASE, END - 4, 4):
    locator = u32(va)
    if locator not in locators:
        continue
    name, slot, methods = locators[locator], va + 4, []
    while u32(slot) not in locators and resolve(u32(slot)) in functions:
        methods.append(resolve(u32(slot)))
        slot += 4
    if methods:
        tables[va + 4] = (name, methods)
        parents[name] = bases_of(locator)

# Most classes were built without RTTI. Their tables show up as constants that
# code stores into an object: mov [reg], imm32 (C7 00..07).
stored_tables = set()
for addr, size in shell.items():
    code = image[addr - BASE:addr - BASE + size]
    for i in range(len(code) - 5):
        if code[i] == 0xC7 and code[i + 1] in (0, 1, 2, 3, 6, 7):
            value = struct.unpack_from("<I", code, i + 2)[0]
            if value not in tables and resolve(u32(value)) in shell:
                stored_tables.add(value)
for table in sorted(stored_tables):
    slot, methods = table, []
    while resolve(u32(slot)) in functions and (slot == table or slot not in stored_tables):
        if u32(slot) in locators:
            break
        methods.append(resolve(u32(slot)))
        slot += 4
    tables[table] = (f"Class_{table:08x}", methods)

depth = lambda name: len(parents.get(name, []))
owner = {}
for table, (name, methods) in sorted(tables.items(), key=lambda t: (depth(t[1][0]), len(t[1][1]))):
    for index, method in enumerate(methods):
        if method in shell and method not in owner:
            owner[method] = (name, "virtual", index)

# Constructors and destructors store the table address into the object.
for addr, size in shell.items():
    if addr in owner:
        continue
    code = image[addr - BASE:addr - BASE + size]
    stored = [tables[t][0] for t in (struct.unpack_from("<I", code, i)[0] for i in range(len(code) - 3))
              if t in tables]
    if stored:
        owner[addr] = (max(stored, key=depth), "builds", "")

ordered = sorted(shell)
anchors = [i for i, a in enumerate(ordered) if a in owner]
for left, right in zip(anchors, anchors[1:]):
    name = owner[ordered[left]][0]
    if name == owner[ordered[right]][0]:
        for i in range(left + 1, right):
            owner[ordered[i]] = (name, "neighbour", "")

with open(A / "classes.tsv", "w", encoding="utf-8") as out:
    out.write("address\tclass\thow\tslot\tbases\n")
    for addr in ordered:
        name, how, slot = owner.get(addr, ("", "unassigned", ""))
        out.write(f"{addr:08x}\t{name}\t{how}\t{slot}\t{','.join(parents.get(name, []))}\n")

folder = A / "classes"
shutil.rmtree(folder, ignore_errors=True)
folder.mkdir()
files = collections.defaultdict(list)
for chunk in (A / "shell_decomp.c").read_text(encoding="utf-8", errors="replace").split("//---- ")[1:]:
    addr = int(chunk.split("\n", 1)[0], 16)
    name, how, slot = owner.get(addr, ("", "unassigned", ""))
    files[name or "_unassigned"].append(f"//---- {addr:08x}  {how} {slot}\n" + chunk.split("\n", 1)[1])
for name, chunks in files.items():
    safe = re.sub(r"[^A-Za-z0-9_]", "_", name)[:80]
    header = f"// class {name} : {', '.join(parents.get(name, [])) or '(no bases)'}\n\n"
    (folder / f"{safe}.c").write_text(header + "".join(chunks), encoding="utf-8")

how = collections.Counter(v[1] for v in owner.values())
classes = collections.Counter(v[0] for v in owner.values())
print(f"virtual tables {len(tables)}: {len(parents)} named by RTTI, {len(stored_tables)} unnamed")
print(f"functions {len(shell)}: {dict(how)}, unassigned {len(shell) - len(owner)}")
print(f"classes owning XShell functions: {len(classes)}")
print("largest:", classes.most_common(10))
roots = collections.Counter(p[-1] for p in parents.values() if p)
print("common root classes:", roots.most_common(6))
