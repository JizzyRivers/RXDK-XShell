"""Check the descriptions in src/descriptions.cpp against the console's binary.

Every description named in descriptions.h is followed to everything it reaches,
in the console's binary and in the linked program together: each number must be
the same, and each pointer must be null in both or lead to matching data. Run
after tools/relink_rxdk.sh.

Usage: python tools/test_descriptions.py
"""
import re
import struct
import sys

import delink
from test_variables import EXE, MAP, ROOT, read

# The kinds a description's first word names.
COMPOSITE, TEXT, LIST, PICTURE, TITLE_PICTURE, TEXTURE, FRAME, GRID = range(8)
BLOCK_SIZE = {COMPOSITE: 8, TEXT: 8, LIST: 12, PICTURE: 8, TEXTURE: 4, FRAME: 28, GRID: 28}
VALUE_SCREEN = 1  # its screen is given a number, not a description


class Differ:
    def __init__(self, exe):
        self.exe = exe
        self.seen = {}
        self.failures = []

    def words(self, theirs, ours, count):
        return (struct.unpack(f"<{count}I", delink.image[theirs - delink.BASE:theirs - delink.BASE + 4 * count]),
                struct.unpack(f"<{count}I", read(self.exe, ours, 4 * count)))

    def same(self, where, a, b, *skip):
        for i, (x, y) in enumerate(zip(a, b)):
            if i not in skip and x != y:
                self.failures.append(f"{where} word {i}: {y:#x}, the console has {x:#x}")

    def pointer(self, where, theirs, ours, follow, *args):
        """Both null, or both leading to data that `follow` finds to match."""
        if not theirs or not ours:
            if theirs or ours:
                self.failures.append(f"{where}: one pointer is null and the other is not")
            return
        key = (follow.__name__, theirs, args)
        if key in self.seen:
            if self.seen[key] != ours and follow.__name__ == "description":
                self.failures.append(f"{where}: {theirs:08x} is defined twice")
            return
        self.seen[key] = ours
        follow(theirs, ours, *args)

    def description(self, theirs, ours):
        a, b = self.words(theirs, ours, 12)
        where = f"description {theirs:08x}"
        self.same(where, a, b, 8, 10)
        kind = a[0]
        if a[9]:
            if a[9] != BLOCK_SIZE.get(kind):
                self.failures.append(f"{where}: kind {kind} with a block of {a[9]} bytes is not known")
                return
            self.pointer(where, a[8], b[8], self.block, kind)
        elif a[8] or b[8]:
            self.failures.append(f"{where}: a block with no size")
        if a[11]:
            self.pointer(where, a[10], b[10], self.data, a[11])
        elif a[10] or b[10]:
            self.failures.append(f"{where}: data with no size")

    def block(self, theirs, ours, kind):
        a, b = self.words(theirs, ours, BLOCK_SIZE[kind] // 4)
        where = f"block {theirs:08x}"
        pointers = {COMPOSITE: (1,), TEXT: (1,), LIST: (1, 2), GRID: (1, 4, 5)}.get(kind, ())
        self.same(where, a, b, *pointers)
        if kind in (COMPOSITE, LIST, GRID) and a[0]:
            self.pointer(where, a[1], b[1], self.children, a[0])
        if kind == TEXT:
            self.pointer(where, a[1], b[1], self.font)
        if kind == LIST:
            self.pointer(where, a[2], b[2], self.description)
        if kind == GRID:
            self.pointer(where, a[4], b[4], self.cell_lists, a[0])
            self.pointer(where, a[5], b[5], self.description)

    def children(self, theirs, ours, count):
        a, b = self.words(theirs, ours, count)
        for x, y in zip(a, b):
            self.pointer(f"list {theirs:08x}", x, y, self.description)

    def font(self, theirs, ours):
        self.same(f"font {theirs:08x}", *self.words(theirs, ours, 9))

    def cell_lists(self, theirs, ours, count):
        a, b = self.words(theirs, ours, count)
        for x, y in zip(a, b):
            self.pointer(f"cell lists {theirs:08x}", x, y, self.covers)

    def covers(self, theirs, ours):
        a, b = self.words(theirs, ours, 2)
        self.same(f"covers {theirs:08x}", a, b, 1)
        self.pointer(f"covers {theirs:08x}", a[1], b[1], self.cells, a[0])

    def cells(self, theirs, ours, count):
        self.same(f"cells {theirs:08x}", *self.words(theirs, ours, 2 * count))

    def data(self, theirs, ours, size):
        """A sub-menu entry's data, or a setting value entry's."""
        where = f"data {theirs:08x}"
        if size not in (16, 32):
            self.failures.append(f"{where}: {size} bytes of data is not a known kind")
            return
        a, b = self.words(theirs, ours, size // 4)
        screen = 0 if size == 16 else 6  # the type, then what it is given
        if a[screen] != VALUE_SCREEN and a[screen + 1] >= delink.BASE:
            self.same(where, a, b, screen + 1)
            self.pointer(where, a[screen + 1], b[screen + 1], self.description)
        else:
            self.same(where, a, b)


def looks_like_description(address):
    w = [delink.u32(address + 4 * i) for i in range(12)]
    return (w[0] < 8 and w[9] in (0, 4, 8, 12, 28) and w[11] in (0, 16, 32)
            and 0 < w[5] <= 2000 and 0 < w[6] <= 2000 and bool(w[9]) == bool(w[8]))


def left_behind():
    """Descriptions src/ still takes from the console's data."""
    data = next(range(low, high) for name, low, high in delink.load_sections() if name == ".data")
    out = []
    for path in sorted((ROOT / "src").glob("*.[ch]*")):
        for name, address in re.findall(r"(\w+)(?:\[\w*\])?\s+XS_ORIGINAL\(([0-9a-f]{8})\)",
                                        path.read_text(encoding="utf-8")):
            if int(address, 16) in data and looks_like_description(int(address, 16)):
                out.append(f"{path.name}: {name} is a description still in the console's binary")
    return out


def built_in_kinds():
    """How registry.cpp makes each kind, against the console's table at 1c2608."""
    source = (ROOT / "src" / "registry.cpp").read_text(encoding="utf-8")
    ours = [(int(kind), int(address, 16))
            for kind, address in re.findall(r"^    BUILT_IN\((\d), ([0-9a-f]{8})\),", source, re.M)]
    theirs = [(delink.u32(0x1C2608 + 8 * i), delink.u32(0x1C260C + 8 * i)) for i in range(8)]
    return [] if ours == theirs else [f"registry.cpp: the built-in kinds are {ours}, the console has {theirs}"]


def overloads():
    """CreateControl must stay one function. An overload taking a typed
    description once turned "make what this names" into "make a bare control"."""
    declarations = []
    for path in sorted((ROOT / "src").glob("*.[ch]*")):
        for line in re.findall(r"^(?:extern \"C\" |static |inline )*HRESULT[^\n=]*?\bCreateControl\(([^;{]*)",
                               path.read_text(encoding="utf-8"), re.M):
            declarations.append((path.name, "const void* description" in line))
    return [f"{name}: an overload of CreateControl" for name, plain in declarations if not plain]


def main():
    roots = re.findall(r'^extern "C" ControlDescription (\w+)\[1\];  // ([0-9a-f]{8})$',
                       (ROOT / "src" / "descriptions.h").read_text(encoding="utf-8"), re.M)
    linked = MAP.read_text(encoding="utf-8", errors="replace")
    symbols = {name: 0x10000 + int(at, 16)
               for at, name in re.findall(r"^([0-9a-f]+)\s.*\s(_\w+)$", linked, re.M)}
    differ = Differ(EXE.read_bytes())
    for name, address in roots:
        if "_" + name not in symbols:
            differ.failures.append(f"{name}: not in the linked program")
        else:
            differ.pointer(name, int(address, 16), symbols["_" + name], differ.description)
    failures = differ.failures + left_behind() + built_in_kinds() + overloads()
    for line in failures[:40]:
        print("FAIL:", line)
    count = sum(1 for key in differ.seen if key[0] == "description")
    bad = failures or not roots
    print(f"{'FAIL' if bad else 'OK'}: {len(roots)} named descriptions, {count} followed, "
          f"{len(failures)} failures")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
