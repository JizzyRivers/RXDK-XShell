"""Emit XShell's own code and data as a relocatable COFF object (experimental).

Usage: python delink.py <xdk xbox lib dir> <rxdk lib dir>
Reads analysis/{xshell.exe,functions.tsv,symbols.tsv,refs.tsv} and
original/C/xshell.xbe. Writes analysis/xshell_shell.obj, then checks that
applying its relocations at the original addresses gives the original bytes.

Code:  XShell's functions, moved as one block.
Data:  .data and XON_RD carried whole; pointers in them are found by value,
       which is a heuristic.
Names: library targets RXDK exports keep their names; anything else becomes
       _xs_fn_<address> or _xs_data_<address> and stays unresolved.
"""
import collections
import re
import struct
import sys
from pathlib import Path

import capstone
from capstone import x86_const as x86

from match_symbols import LIBS, members, public_symbols, signatures

ROOT = Path(__file__).resolve().parent.parent
A = ROOT / "analysis"
BASE = 0x10000
DIR32, REL32 = 6, 0x14
CODE_START, LAST_FUNC = 0x11000, 0x2CAA3
# The UI and storage code in .text that belongs to the application. Library
# names matched in here are false: short wrappers look alike whatever they call.
APP_CODE = range(0x9C000, 0xAA000)
# Library data that no matched function points at, so matching cannot name it.
# The gamepad descriptor identifies the device type to XInputOpen.
KNOWN_DATA = {0x1963B4: "_XDEVICE_TYPE_GAMEPAD_TABLE"}
# Library arrays the application indexes into (sizes from the 5849 d3d8.lib).
# A copy would hold settings Direct3D never reads.
ARRAYS = {"_D3D__TextureState": 0x200, "_D3D__RenderState": 0x298}
# Library functions whose names RXDK spells differently, or that byte matching
# could not tell apart (each settled from what the code calls or writes). Left
# on the carried copy they would run old code against RXDK's library state.
RXDK_NAMES = {
    0x8728F: "_CloseHandle@4", 0x872D3: "_ReadFile@20", 0x873C0: "_WriteFile@20",
    0x88356: "_GetTickCount@0", 0x8B0BA: "_XGetAVPack@0", 0x8A4B5: "_SetEvent@4",
    0x8B36D: "_XMemAlloc@8", 0x8B40D: "_XMemFree@8", 0x8CF3F: "_LocalAlloc@8",
    0x881C3: "_XboxTimeZoneNameToWstr", 0x887DB: "_XapipGetTimeZoneBias",
    0x8898B: "_XapiSetLastNTError", 0xAABB0: "_InterlockedExchange@8",
    0x91980: "_memmove", 0xABEB0: "_memmove",
    0x93137: "__wtof",
    0xFCB60: "_D3DDevice_Swap@4", 0xFC0A0: "_D3DResource_AddRef@4",
    0x1063A0: "_D3DDevice_AddRef@0", 0x10A730: "_D3DDevice_SetTransform@8",
    0x101EB0: "_D3DDevice_SetRenderState_OcclusionCullEnable@4",
    0x101F20: "_D3DDevice_SetRenderState_StencilCullEnable@4",
    0x101F90: "_D3DDevice_SetRenderState_RopZCmpAlwaysRead@4",
    0x101FB0: "_D3DDevice_SetRenderState_RopZRead@4",
    0x101FD0: "_D3DDevice_SetRenderState_DoNotCullUncompressed@4",
    0x1044B0: "_Direct3DCreate8@4",
    0x12AF3A: "_D3DDevice_CreateTexture@28", 0x12AFEC: "_D3DTexture_GetSurfaceLevel@12",
    0x199990: "_MU_CloseDeviceObject", 0x1999FD: "_MU_CreateDeviceObject",
    # Too short to match by its bytes. The console's copy asks a network stack
    # that nothing starts, so the launcher never learned the game's address.
    0xDFB0B: "_XNetGetTitleXnAddr@4",
}
# RXDK builds these __cdecl where the console's copies are __stdcall, so the
# console's calls go to adapters in rxdk_shims.c instead of the names above.
RXDK_STDCALL = {
    0x887DB: "_XsGetTimeZoneBias@4", 0x8898B: "_XsSetLastNTError@4",
    0x199990: "_XsMuCloseDeviceObject@8", 0x1999FD: "_XsMuCreateDeviceObject@12",
}
# C runtime calls whose standard-C namesakes behave differently: these go to
# the Microsoft-behaviour versions in RXDK's libc.
RXDK_CRT = {
    0x92DD0: "__swprintf", 0x92D60: "__snwprintf", 0x92FD6: "__vsnwprintf",
    0x935D3: "__wcstok", 0x92EAD: "_is_wctype",
}
# XShell's incremental-link jump table at the front of .text.
THUNKS = range(0x77A65, 0x79716, 5)
BLOBS = {".data": (".xsdata", 0xC0300040), "XON_RD": (".xsrdata", 0x40300040),
         ".idata": (".xsidata", 0xC0300040), "DOLBY": (".xsdolby", 0xC0500040)}
# Byte tables in the code section that the pointer scan must leave alone: the C
# runtime's printf state table has four bytes that read as a code address, and so
# do pairs of flags in its character-type tables.
BYTE_TABLES = ((0x7D778, 0x7D7D0), (0x7D8EE, 0x7DCF4))
# The XDK libraries on the link line. Names are only taken from these.
XDK_LINK = "libcmt libcpmt xapilib d3d8 d3dx8 dsound xgraphics xonline xboxkrnl".split()

image = (A / "xshell.exe").read_bytes()


def u32(va):
    return struct.unpack_from("<I", image, va - BASE)[0]


def load_sections():
    out = []
    for i in range(struct.unpack_from("<H", image, 0x86)[0]):
        name, size, rva = struct.unpack_from("<8sII", image, 0x80 + 24 + 0xE0 + 40 * i)
        out.append((name.rstrip(b"\0").decode(), rva + BASE, rva + BASE + size))
    return out


FIELD_DECODER = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
FIELD_DECODER.detail = True


def is_wide_text(value, functions):
    """True for two UTF-16 characters that only look like an address.

    " \t" reads as 0x00090020 and "\r\n" as 0x000a000d.
    """
    text = lambda c: 32 <= c < 127 or c in (9, 10, 13)
    return (value & 0xFF00FF00) == 0 and text(value & 0xFF) and text(value >> 16 & 0xFF) \
        and value not in functions


def address_fields(code, addr):
    """Offsets in an instruction where a 32-bit address can be encoded.

    Only the displacement and immediate fields: the ModRM byte and the start of a
    small offset can look like an address too, as in push [ecx+3f0].
    """
    insn = next(FIELD_DECODER.disasm(code, addr, 1), None)
    if not insn:
        return set(range(1, len(code) - 3))
    return {at for at in (insn.disp_offset, insn.imm_offset) if at}


def switch_entries(addr, length):
    """Addresses of the table entries used by a `jmp [index*4+table]` at addr."""
    if not (length == 7 and image[addr - BASE] == 0xFF and image[addr - BASE + 1] == 0x24
            and image[addr - BASE + 2] & 0xC7 == 0x85):
        return
    entry = u32(addr + 3)
    while BASE <= entry < BASE + len(image) - 4 and abs(u32(entry) - addr) < 0x2000:
        yield entry
        entry += 4


def drop_misread(refs, sections):
    """Remove analysis rows that start part way through a real instruction.

    Real instructions are those reached by following the code from the jump
    table, whose entries are known function starts.
    """
    is_code = lambda va: any(lo <= va < hi for name, lo, hi in sections
                             if name not in BLOBS and name != ".XTLID")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    queue = [a + 5 + struct.unpack_from("<i", image, a + 1 - BASE)[0]
             for a in THUNKS if image[a - BASE] == 0xE9]
    owner = {}  # byte address -> start of the instruction holding it
    while queue:
        va = queue.pop()
        while is_code(va) and va not in owner:
            insn = next(md.disasm(image[va - BASE:va - BASE + 15], va, 1), None)
            if not insn or insn.mnemonic == "int3":
                break
            for byte in range(va, va + insn.size):
                owner[byte] = va
            if insn.group(x86.X86_GRP_JUMP) or insn.group(x86.X86_GRP_CALL):
                queue += [op.imm & 0xFFFFFFFF for op in insn.operands if op.type == x86.X86_OP_IMM]
            queue += [u32(entry) for entry in switch_entries(va, insn.size)]
            if insn.group(x86.X86_GRP_RET) or insn.mnemonic == "jmp":
                break
            va += insn.size
    good = [row for row in refs
            if all(owner.get(b, row[0]) == row[0] for b in range(row[0], row[0] + row[1]))]
    print(f"misread analysis rows dropped: {len(refs) - len(good)}")
    return good


def discover(refs, functions, sections):
    """Disassemble code the analysis missed because only pointers reach it.

    Returns extra reference rows in the same form as refs.tsv.
    """
    section_of = lambda va: next((s for s in sections if s[1] <= va < s[2]), None)
    is_code = lambda va: any(lo <= va < hi for name, lo, hi in sections
                             if name not in BLOBS and name != ".XTLID")
    covered = bytearray(len(image))
    for addr, length, _ in refs:
        covered[addr - BASE:addr - BASE + length] = b"\1" * length
    for addr, length, _ in refs:
        for entry in switch_entries(addr, length):
            covered[entry - BASE:entry - BASE + 4] = b"\1" * 4

    def starts_function(va):
        if not is_code(va):
            return False
        before = image[va - BASE - 3:va - BASE]
        return va in functions or va in THUNKS or before[2] in (0xCC, 0xC3) or before[0] == 0xC2

    queue = []
    for addr in THUNKS:
        if image[addr - BASE] == 0xE9:
            queue += [addr, addr + 5 + struct.unpack_from("<i", image, addr + 1 - BASE)[0]]
    # Function pointers stored in data, tables and instruction operands.
    for name, lo, hi in sections:
        if name in BLOBS:
            queue += [v for v in (u32(a) for a in range(lo, hi - 3, 4)) if starts_function(v)]
    for gap in range(BASE + 0x1000, BASE + len(image) - 3, 4):
        if is_code(gap) and not any(covered[gap - BASE:gap - BASE + 4]) and starts_function(u32(gap)):
            queue.append(u32(gap))
    for _, _, targets in refs:
        queue += [t for t in (int(x, 16) for x in targets.split(",") if x and ":" not in x)
                  if starts_function(t)]

    # A constant is taken as a pointer only if something vouches for it.
    known = {int(x, 16) for _, _, targets in refs for x in targets.split(",") if x and ":" not in x}

    def is_pointer(va):
        found = section_of(va)
        if not found:
            return False
        if found[0] in BLOBS or va in known or starts_function(va):
            return True
        if not is_code(va) or covered[va - BASE]:
            return False
        head = image[va - BASE:va - BASE + 8]
        narrow = all(32 <= c < 127 for c in head[:4])
        wide = all(32 <= c < 127 for c in head[0:8:2]) and not any(head[1:8:2])
        return starts_function(u32(va)) or narrow or wide  # function table or string

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    # The analysis sometimes stops part way through a function: carry on from
    # wherever known code falls through or branches into bytes it never read.
    for addr, length, targets in refs:
        if not is_code(addr):
            continue
        insn = next(md.disasm(image[addr - BASE:addr - BASE + length], addr, 1), None)
        if not insn:
            continue
        if not (insn.group(x86.X86_GRP_RET) or insn.mnemonic in ("jmp", "int3")):
            queue.append(addr + length)
        if insn.group(x86.X86_GRP_JUMP) or insn.group(x86.X86_GRP_CALL):
            queue += [op.imm & 0xFFFFFFFF for op in insn.operands if op.type == x86.X86_OP_IMM]
    found = []
    while queue:
        va = queue.pop()
        while is_code(va) and not covered[va - BASE]:
            insn = next(md.disasm(image[va - BASE:va - BASE + 15], va, 1), None)
            if not insn or insn.mnemonic == "int3" or any(covered[va - BASE:va - BASE + insn.size]):
                break
            covered[va - BASE:va - BASE + insn.size] = b"\1" * insn.size
            branch = insn.group(x86.X86_GRP_JUMP) or insn.group(x86.X86_GRP_CALL)
            targets = []
            for op in insn.operands:
                if op.type == x86.X86_OP_IMM:
                    value = op.imm & 0xFFFFFFFF
                    if branch:
                        targets.append(value)
                        queue.append(value)
                    # A constant that happens to fall inside code is not a pointer.
                    elif is_pointer(value):
                        targets.append(value)
                        if starts_function(value):
                            queue.append(value)
                elif op.type == x86.X86_OP_MEM:
                    value = op.mem.disp & 0xFFFFFFFF
                    if section_of(value):
                        targets.append(value)
            for entry in switch_entries(va, insn.size):
                covered[entry - BASE:entry - BASE + 4] = b"\1" * 4
                queue.append(u32(entry))
            found.append((va, insn.size, ",".join(f"{t:08x}" for t in targets)))
            if insn.group(x86.X86_GRP_RET) or insn.mnemonic == "jmp":
                break
            va += insn.size
    return found


def kernel_imports(xdk):
    """Map each kernel thunk table slot to its __imp__ symbol."""
    names = {}
    for _, body in members((xdk / "xboxkrnl.lib").read_bytes()):
        if body[:4] == b"\0\0\xff\xff":
            ordinal = struct.unpack_from("<H", body, 16)[0]
            names[ordinal] = "__imp_" + body[20:].split(b"\0")[0].decode()
    xbe = (ROOT / "original" / "C" / "xshell.xbe").read_bytes()
    raw = struct.unpack_from("<I", xbe, 0x158)[0]
    slot = next(v for v in (raw ^ 0x5B6D40B6, raw ^ 0xEFB1F152) if BASE <= v < BASE + len(image))
    slots = {}
    while u32(slot):
        ordinal = u32(slot) & 0x7FFFFFFF
        slots[slot] = names.get(ordinal, f"__imp__xs_ordinal_{ordinal}")
        slot += 4
    slots.update(debug_imports(xdk, xbe))
    return slots


def debug_imports(xdk, xbe):
    """Slots of the XBE's non-kernel (xbdm.dll) import table."""
    path = xdk / "xbdm.lib"
    if not path.exists():
        return {}
    names = {}
    for _, body in members(path.read_bytes()):
        if body[:4] == b"\0\0\xff\xff":
            names[struct.unpack_from("<H", body, 16)[0]] = "__imp_" + body[20:].split(b"\0")[0].decode()
    directory = struct.unpack_from("<I", xbe, 0x15C)[0]
    if not directory:
        return {}
    base = struct.unpack_from("<I", xbe, 0x104)[0]
    slot = struct.unpack_from("<I", xbe, directory - base)[0]
    slots = {}
    while u32(slot):
        slots[slot] = names[u32(slot) & 0xFFFF]
        slot += 4
    return slots


def source_addresses():
    """Addresses src/ replaces with compiled code, and ones it refers to."""
    replaced, referred = set(), set()
    for path in sorted((ROOT / "src").rglob("*")):
        if path.suffix in (".cpp", ".h"):
            text = path.read_text(encoding="utf-8")
            replaced |= {int(a, 16) for a in re.findall(r"XS_REPLACE\(([0-9a-f]{8})\)", text)}
            referred |= {int(a, 16) for a in re.findall(r"XS_ORIGINAL\(([0-9a-f]{8})\)", text)}
    # A replaced function is filled with int3, so calling it as an original traps.
    both = sorted(replaced & referred)
    if both:
        raise SystemExit("XS_ORIGINAL names a function that src/ replaces: "
                         + ", ".join(f"{a:08x}" for a in both))
    return replaced, referred


def moved_variables():
    """(address, size, initial value, name) of each variable src/ now defines."""
    out = []
    for path in sorted((ROOT / "src").rglob("*.cpp")):
        text = path.read_text(encoding="utf-8")
        for name, addr, size in re.findall(r"^XS_MOVED\((\w+), ([0-9a-f]{8}), (\d+)\);", text, re.M):
            given = re.search(rf"\b{name}(?:\[\w]*\])? = (\d+);", text)
            out.append((int(addr, 16), int(size),
                        int(given.group(1)) if given else 0, name))
    return out


def main(xdk_dir, rxdk_dir, carry=()):
    """Build the object; return code sections that placeholders still point into."""
    xdk = Path(xdk_dir)
    sections = load_sections()
    section_of = lambda va: next((s for s in sections if s[1] <= va < s[2]), None)

    functions = {}
    for line in (A / "functions.tsv").read_text(encoding="utf-8").splitlines():
        addr, size, section = line.split("\t")[:3]
        functions[int(addr, 16)] = (int(size), section)
    named = {}
    for line in (A / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        addr, _, _, status, name, _, _ = line.split("\t")
        if status == "named":
            named[int(addr, 16)] = name
    end = min(a for a in functions if a >= LAST_FUNC + functions[LAST_FUNC][0])

    rxdk = set()
    libs = {p.name.lower(): p for p in Path(rxdk_dir).glob("*.[lL]ib")}
    for file_name, path in libs.items():
        if "xboxkrnl.lib" in libs and file_name[:-4].lower() not in XDK_LINK:
            continue
        if not (file_name.endswith("d.lib") and file_name[:-5] + ".lib" in libs):
            rxdk |= public_symbols(path)

    # String literals are constants: copy them rather than depend on a library
    # happening to define the same compiler-generated name.
    rxdk = {n for n in rxdk if not n.startswith("??_C@")}

    imports = kernel_imports(xdk)

    # Only the RXDK library set needs the overrides.
    renamed = {} if "xboxkrnl.lib" in libs else {a: n for a, n in RXDK_NAMES.items() if n in rxdk}
    if "xboxkrnl.lib" not in libs:
        renamed.update(RXDK_CRT)
        renamed.update(RXDK_STDCALL)
    if renamed or "xboxkrnl.lib" not in libs:
        print("RXDK names not exported:", [n for n in RXDK_NAMES.values() if n not in rxdk])

    # Learn the addresses of library globals from the matched library functions.
    wanted = collections.defaultdict(list)
    for addr, name in named.items():
        # The application's own code only resembles library code; what it
        # points at is its own.
        if not (CODE_START <= addr <= LAST_FUNC or addr in APP_CODE):
            wanted[name].append(addr)
    globals_at = {}
    for lib in LIBS:
        path = xdk / f"{lib}.lib"
        if not path.exists():
            continue
        for _, body in members(path.read_bytes()):
            for name, code, mask, _, data in signatures(body):
                for addr in wanted.get(name, []):
                    there = image[addr - BASE:addr - BASE + len(code)]
                    if len(there) != len(code) or any(
                            a != b for i, (a, b) in enumerate(zip(code, there)) if i not in mask):
                        continue
                    for at, symbol in data:
                        if symbol in rxdk and at + 4 <= len(code):
                            target = u32(addr + at) - struct.unpack_from("<I", code, at)[0]
                            globals_at.setdefault(target & 0xFFFFFFFF, symbol)

    globals_at.update(KNOWN_DATA)

    def resolve_thunk(va):
        size, section = functions.get(va, (0, ""))
        if section == ".text" and size == 5 and image[va - BASE] == 0xE9:
            return (va + 5 + struct.unpack_from("<i", image, va + 1 - BASE)[0]) & 0xFFFFFFFF
        return va

    # Sections of the object: name -> [bytes, flags, original address, relocations].
    parts = {".xstext": [bytearray(image[CODE_START - BASE:end - BASE]), 0x60500020, CODE_START, []]}
    # Code blocks: XShell itself, plus whole sections carried because something
    # in them could not be named.
    blocks = {".xstext": (CODE_START, end)}
    for original in carry:
        _, lo, hi = next(s for s in sections if s[0] == original)
        lo = end if original == "XONLINE" else lo
        new = (".x" + original.lstrip("."))[:8]
        blocks[new] = (lo, hi)
        parts[new] = [bytearray(image[lo - BASE:hi - BASE]), 0xE0500020, lo, []]
    block_of = lambda va: next((n for n, (lo, hi) in blocks.items() if lo <= va < hi), None)
    for original, (new, flags) in BLOBS.items():
        _, lo, hi = next(s for s in sections if s[0] == original)
        parts[new] = [bytearray(image[lo - BASE:hi - BASE]), flags, lo, []]
    expected = {name: bytearray(p[0]) for name, p in parts.items()}

    # src/ is compiled for the RXDK build only; the XDK relink stays the control.
    replaced, referred = (set(), set()) if "xboxkrnl.lib" in libs else source_addresses()

    def destination(va):
        """(symbol name or section name, addend) that stands for this address."""
        if va in replaced:
            return f"_xs_new_{va:08x}", 0
        if CODE_START <= va < end:
            return ".xstext", va - CODE_START
        if va in imports:
            return imports[va], 0
        if va in renamed:
            return renamed[va], 0
        if va in named and named[va] in rxdk and va not in APP_CODE:
            return named[va], 0
        if va in globals_at:
            return globals_at[va], 0
        for base, name in globals_at.items():
            if base <= va < base + ARRAYS.get(name, 0):
                return name, va - base
        block = block_of(va)
        if block:
            return block, va - blocks[block][0]
        section = section_of(va)
        if section and section[0] in BLOBS:
            return BLOBS[section[0]][0], va - section[1]
        kind = "fn" if va in functions else "data"
        return f"_xs_{kind}_{va:08x}", 0

    done_at = set()

    def relocate(part, offset, target, kind):
        data, _, origin, relocs = parts[part]
        if (part, offset) in done_at:  # a second relocation would add the base twice
            return
        done_at.add((part, offset))
        symbol, addend = destination(target)
        if kind == REL32 and symbol == part:  # stays inside the block: no relocation
            value = (target - (origin + offset + 4)) & 0xFFFFFFFF
            struct.pack_into("<I", data, offset, value)
            struct.pack_into("<I", expected[part], offset, value)
            return
        struct.pack_into("<I", data, offset, addend)
        value = target if kind == DIR32 else (target - (origin + offset + 4)) & 0xFFFFFFFF
        struct.pack_into("<I", expected[part], offset, value)
        relocs.append((offset, symbol, kind))

    unlocated, suspicious, recovered = [], [], []
    refs = [(int(a, 16), int(n), t) for a, n, t in
            (l.split("\t") for l in (A / "refs.tsv").read_text(encoding="utf-8").splitlines())]
    refs = drop_misread(refs, sections)
    missed_code = discover(refs, functions, sections)
    print(f"instructions recovered that the analysis missed: {len(missed_code)}")
    refs += missed_code
    for part, (lo, hi) in blocks.items():
        covered = bytearray(hi - lo)
        for addr, length, targets in refs:
            if not lo <= addr < hi:
                continue
            covered[addr - lo:addr - lo + length] = b"\1" * length
            code = image[addr - BASE:addr - BASE + length]
            done = set()
            for target in (int(t, 16) for t in targets.split(",") if t and ":" not in t):
                if not section_of(target):
                    continue
                branch = code[0] in (0xE8, 0xE9) or (code[0] == 0x0F and code[1] & 0xF0 == 0x80)
                if branch and (addr + length + struct.unpack_from("<i", code, length - 4)[0]) & 0xFFFFFFFF == target:
                    relocate(part, addr - lo + length - 4, resolve_thunk(target), REL32)
                    done.update(range(length - 4, length))
                    continue
                at = code.find(struct.pack("<I", target), 1)
                if at >= 0:
                    relocate(part, addr - lo + at, resolve_thunk(target), DIR32)
                    done.update(range(at, at + 4))
                elif not (length == 2 and (code[0] == 0xEB or code[0] & 0xF0 == 0x70)):
                    unlocated.append((addr, target))
            # Indexed and offset accesses: the encoded base differs from the address
            # Ghidra reports, so take the encoded value itself.
            missed = any(a == addr for a, _ in unlocated[-4:])
            fields = address_fields(code, addr)
            for at in range(1, length - 3):
                if at not in fields or done & set(range(at, at + 4)):
                    continue
                value = struct.unpack_from("<I", code, at)[0]
                section = section_of(value)
                data_like = bool(section and section[0] in BLOBS)
                if missed and (data_like or block_of(value)):
                    relocate(part, addr - lo + at, value, DIR32)
                    done.update(range(at, at + 4))
                    recovered.append(addr)
                elif data_like:
                    suspicious.append((addr, value))

        # Entries of the incremental-link jump table that are only reached
        # through pointers were never disassembled; their jumps still move.
        for addr in THUNKS:
            if lo <= addr < hi and image[addr - BASE] == 0xE9 and not covered[addr - lo]:
                target = (addr + 5 + struct.unpack_from("<i", image, addr + 1 - BASE)[0]) & 0xFFFFFFFF
                relocate(part, addr - lo + 1, resolve_thunk(target), REL32)
                covered[addr - lo:addr - lo + 5] = b"\1" * 5

        # Switch tables, found through the jmp that indexes them: in the
        # unoptimised code they are not aligned.
        for addr, length, _ in refs:
            if lo <= addr < hi:
                for entry in switch_entries(addr, length):
                    if lo <= entry <= hi - 4 and lo <= u32(entry) < hi:
                        relocate(part, entry - lo, u32(entry), DIR32)
                        covered[entry - lo:entry - lo + 4] = b"\1" * 4

        # Bytes between instructions: switch tables and the like. The compiler
        # aligns these; reading at other offsets turns small integers into
        # pointers and corrupts them.
        for offset in range(-lo % 4, len(covered) - 3, 4):
            value = u32(lo + offset)
            section = section_of(value)
            if any(a <= lo + offset < b for a, b in BYTE_TABLES):
                continue
            if not any(covered[offset:offset + 4]) and not is_wide_text(value, functions) and (
                    block_of(value) or (section and section[0] in BLOBS)):
                relocate(part, offset, value, DIR32)

    for original, (new, _) in BLOBS.items():
        lo, size = parts[new][2], len(parts[new][0])
        for off in range(0, size - 3, 4):
            value = u32(lo + off)
            target = resolve_thunk(value)
            section = section_of(value)
            if not is_wide_text(value, functions) and (
                    target in functions or block_of(value) or (section and section[0] in BLOBS)):
                relocate(new, off, target, DIR32)

    # main() is what XAPI's startup calls after running the initializers.
    MAIN = 0x2C7FF
    # C++ static initializers: the linker only runs entries in .CRT$XC* sections,
    # so XShell's own entries are listed again in one.
    XC_A, XC_Z = 0x1A4CD0, 0x1A4F1C
    inits = [resolve_thunk(u32(a)) for a in range(XC_A, XC_Z, 4)]
    # Entries for carried code must run too, and ones src/ replaces; ones bound to
    # a linked library by name are run by that library.
    inits = [t for t in inits if t and (t in replaced or destination(t)[0] in blocks)]
    # Read/write like the runtime's own table, or the linker keeps them apart.
    parts[".CRT$XCU"] = [bytearray(4 * len(inits)), 0xC0300040, 0, []]
    expected[".CRT$XCU"] = bytearray(4 * len(inits))
    for n, target in enumerate(inits):
        relocate(".CRT$XCU", 4 * n, target, DIR32)
    print(f"static initializers: {len(inits)}")

    # Round trip: applying every relocation at the original addresses must give
    # the original bytes (apart from calls now aimed past the jump table).
    address = collections.defaultdict(list)
    for name, (_, _, origin, _) in parts.items():
        address[name] = [origin]
    for va in sorted(set(imports) | set(named) | set(globals_at) | set(renamed) | replaced):
        symbol_name = destination(va)[0]
        if symbol_name not in parts:
            address[symbol_name].append(va)
    mismatches = 0
    for name, (data, _, origin, relocs) in parts.items():
        built = bytearray(data)
        for off, target, kind in relocs:
            for va in address.get(target) or [int(target.rsplit("_", 1)[1], 16)]:
                value = va + struct.unpack_from("<I", data, off)[0]
                if kind == REL32:
                    value -= origin + off + 4
                struct.pack_into("<I", built, off, value & 0xFFFFFFFF)
                if built[off:off + 4] == expected[name][off:off + 4]:
                    break
        mismatches += sum(x != y for x, y in zip(built, expected[name]))

    # Fill each replaced function with int3, so that a missed reference traps
    # instead of quietly running the old code.
    starts = sorted(functions)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    removed = []
    for va in sorted(replaced):
        part = block_of(va)
        if not part:  # not carried on this pass, so there is nothing to remove
            continue
        if va in functions:
            size = functions[va][0]
        else:  # the analysis missed it: it runs to its first return
            size = 0
            for insn in md.disasm(image[va - BASE:va - BASE + 64], va):
                size += insn.size
                if insn.mnemonic == "ret":
                    break
        following = next((a for a in starts if a > va), va + size)
        lo = va - blocks[part][0]
        hi = lo + min(size, following - va)
        parts[part][0][lo:hi] = b"\xcc" * (hi - lo)
        removed.append((list(parts).index(part) + 1, lo, hi))
        parts[part][3][:] = [r for r in parts[part][3] if not lo <= r[0] < hi]
    print(f"functions replaced by src/: {len(replaced)}")

    # What still reaches the console's data: a global nothing here points into
    # can be defined in src/ instead.
    reaching = []
    for name, (_, _, origin, relocs) in parts.items():
        for off, _, kind in relocs:
            value = struct.unpack_from("<I", expected[name], off)[0]
            if kind == REL32:
                value = (value + origin + off + 4) & 0xFFFFFFFF
            found = section_of(value)
            if found and found[0] in BLOBS:
                reaching.append((value, origin + off if origin else 0, name))
    (A / "data_refs.tsv").write_text(
        "".join(f"{value:08x}\t{at:08x}\t{name}\n" for value, at, name in sorted(reaching)),
        encoding="utf-8")

    # A variable src/ defines must have no other reader of the console's copy.
    moved = [] if "xboxkrnl.lib" in libs else moved_variables()
    for start, size, initial, name in moved:
        stale = [f"{at:08x} in {part}" for value, at, part in reaching if start <= value < start + size]
        stale += [f"XS_ORIGINAL({va:08x})" for va in sorted(referred) if start <= va < start + size]
        if stale:
            raise SystemExit(f"{name} is defined in src/, but the console's copy is still used: "
                             + ", ".join(stale[:5]))
        _, lo, _ = section_of(start)
        data = parts[BLOBS[section_of(start)[0]][0]][0]
        if data[start - lo:start - lo + size] != initial.to_bytes(size, "little"):
            raise SystemExit(f"{name} does not start with the same value in src/ as in the console's binary")
        data[start - lo:start - lo + size] = b"\xcc" * size
    print(f"variables moved to src/: {len(moved)}")

    # A library function that src/ names by address has to be the one the original
    # code calls. Where that is RXDK's rather than the carried copy (which has its
    # own, unused, globals), the name leads to a jump to it.
    aliases = {}
    stubs, jumps = bytearray(), []
    for va in sorted(referred):
        name = destination(resolve_thunk(va))[0]
        if va in functions and name not in parts and not name.startswith("_xs_"):
            aliases[va] = len(stubs)
            jumps.append((len(stubs) + 1, name, REL32))
            stubs += b"\xe9\0\0\0\0"
    # XAPI's startup calls main() by name, so a replaced one needs a jump too.
    main_alias = None
    if MAIN in replaced:
        main_alias = len(stubs)
        jumps.append((len(stubs) + 1, f"_xs_new_{MAIN:08x}", REL32))
        stubs += b"\xe9\0\0\0\0"
    if stubs:
        parts[".xsalias"] = [stubs, 0x60500020, 0, jumps]
    print(f"src/ calls sent to a library: {len(aliases)}")

    # Write the COFF object.
    symbols, index = [], {}

    def symbol(name, value=0, section=0, cls=2):
        if name not in index:
            index[name] = len(symbols)
            symbols.append((name, value, section, cls))
        return index[name]

    # Readable names from name_functions.py; they only label the map.
    labels = {}
    if (A / "app_names.tsv").exists():
        labels = {int(a, 16): n for a, n, _ in
                  (l.split("\t") for l in (A / "app_names.tsv").read_text(encoding="utf-8").splitlines())}
    for number, name in enumerate(parts, 1):
        symbol(name, 0, number, 3)
    if main_alias is None:
        symbol("_main", MAIN - CODE_START, 1)
    else:
        symbol("_main", main_alias, list(parts).index(".xsalias") + 1)
    for addr in sorted(a for a in functions if CODE_START <= a < end):
        symbol(f"_xs_{labels.get(addr, f'{addr:08x}')}", addr - CODE_START, 1)

    for va in sorted(referred):
        if va in aliases:
            symbol(f"_xs_at_{va:08x}", aliases[va], list(parts).index(".xsalias") + 1)
            continue
        found = next((n for n, p in parts.items()
                      if p[2] and p[2] <= va < p[2] + len(p[0])), None)
        if not found:  # carried on the next pass
            continue
        symbol(f"_xs_at_{va:08x}", va - parts[found][2], list(parts).index(found) + 1)

    if "xboxkrnl.lib" in libs:
        symbol("__wcmdln", 4, 0, 2)

    # A name that code calls must not be left on a removed function. The others
    # defined there, _xs_<label>, only name it in the map.
    for name, value, section, _ in symbols:
        if (name == "_main" or name.startswith("_xs_at_")) and any(
                section == number and lo <= value < hi for number, lo, hi in removed):
            raise SystemExit(f"{name} is defined on a function that src/ replaces")

    body, headers = bytearray(), bytearray()
    start = 20 + 40 * len(parts)
    for name, (data, flags, _, relocs) in parts.items():
        raw = start + len(body)
        body += data
        table = start + len(body)
        count = len(relocs)
        if count >= 0xFFFF:  # extended relocation count in the first entry
            body += struct.pack("<IIH", count + 1, 0, 0)
            count, flags = 0xFFFF, flags | 0x01000000
        for off, target, kind in relocs:
            body += struct.pack("<IIH", off, symbol(target), kind)
        headers += struct.pack("<8sIIIIIIHHI", name.encode(), 0, 0, len(data), raw, table, 0,
                               count, 0, flags)
    strings, table = bytearray(), bytearray()
    for name, value, section, cls in symbols:
        encoded = name.encode("latin1")
        if len(encoded) > 8:
            field = struct.pack("<II", 0, 4 + len(strings))
            strings += encoded + b"\0"
        else:
            field = encoded.ljust(8, b"\0")
        table += field + struct.pack("<IhHBB", value, section, 0, cls, 0)
    header = struct.pack("<HHIIIHH", 0x14C, len(parts), 0, start + len(body), len(symbols), 0, 0)
    (A / OUT).write_bytes(
        header + headers + body + table + struct.pack("<I", 4 + len(strings)) + strings)

    external = {t for p in parts.values() for _, t, _ in p[3] if t not in parts}
    print(f"code block {CODE_START:#x}..{end:#x}")
    for name, (data, _, _, relocs) in parts.items():
        print(f"  {name:9} {len(data):7} bytes {len(relocs):5} relocations")
    print(f"external symbols: {len(external)}, of which placeholders: "
          f"{sum(t.startswith(('_xs_', '__imp__xs_')) and not t.startswith('_xs_new_')
              for t in external)}")
    print(f"round-trip mismatched bytes: {mismatches}")
    short = sum(1 for a, _ in unlocated if a not in set(recovered))
    print(f"addresses recovered from indexed accesses: {len(recovered)}")
    print(f"references with no address encoded in the instruction: {short}")
    print(f"unflagged values that look like data addresses: {len(suspicious)}")
    wanted_sections = set()
    for name in external:
        if name.startswith("_xs_") and not name.startswith("_xs_new_"):
            found = section_of(int(name.rsplit("_", 1)[1], 16))
            if found and found[0] not in BLOBS and found[0] != ".XTLID":
                wanted_sections.add(found[0])
    # What src/ replaces or uses must be carried too.
    for va in replaced | referred:
        found = section_of(va)
        if found and found[0] not in BLOBS and not block_of(va):
            wanted_sections.add(found[0])
    return wanted_sections


if __name__ == "__main__":
    OUT = sys.argv[3] if len(sys.argv) > 3 else "xshell_shell.obj"
    carried = []
    while True:
        more = sorted(main(*sys.argv[1:3], carry=carried) - set(carried))
        if not more:
            break
        carried += more
        print("--- carrying:", " ".join(more))
