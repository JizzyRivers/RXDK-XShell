"""Check the SDK's wide printf functions format as the console's do.

XShell was written for Microsoft's conventions (in a wide format %s is a wide
string and %hs or %S a narrow one). This runs the console's _snwprintf,
_vsnwprintf and two-argument swprintf, from analysis/xshell.exe, beside the
SDK's, built as src/ is built, in an emulated CPU. The formats are every one
src/ spells out and every one in media/xlaunch.strings, in all languages.
Text that fits exactly is compared too: the console stores every character,
unterminated, and returns the length. Longer text returns -1 from both; the SDK
also terminates it, which the console does not. Set RXDK_SDK to test another
SDK's include and lib folders.

Usage: python tools/test_formats.py
"""
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import unicorn
from unicorn import x86_const as x86

import console_map
import delink

ROOT = console_map.ROOT
LLVM = Path("C:/ProgramData/RXDK/llvm/xbox-windows-x64")
SDK = Path(os.environ.get("RXDK_SDK", "C:/ProgramData/RXDK/sdk"))
FLOAT_INIT = 0x93384  # _cfltcvt_init, which the console runs at start-up for %f
CONSOLE = {"snwprintf": 0x92D60, "swprintf": 0x92DD0, "vsnwprintf": 0x92FD6}
HARNESS = """
#include <xtl.h>
#include <stdarg.h>
#include <stdio.h>
extern "C" int _swprintf(wchar_t* to, const wchar_t* format, ...);
#define ARGS a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]
extern "C" int ours_snwprintf(wchar_t* to, size_t count, const wchar_t* format, const unsigned* a)
{ return _snwprintf(to, count, format, ARGS); }
extern "C" int ours_swprintf(wchar_t* to, const wchar_t* format, const unsigned* a)
{ return _swprintf(to, format, ARGS); }
extern "C" int ours_vsnwprintf(wchar_t* to, size_t count, const wchar_t* format, va_list a)
{ return _vsnwprintf(to, count, format, a); }
"""
SPEC = re.compile(r"%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(I64|hh|h|ll|l|L|w)?([a-zA-Z%])")
STACK, DATA, OUT, END = 0x3000000, 0x3100000, 0x3200000, 0x3300000
HEAP = 0x3400000


def build(folder, harness=HARNESS, entry="_ours_snwprintf",
          keep=("_ours_swprintf", "_ours_vsnwprintf")):
    """Link the harness with the SDK; return its image and symbols."""
    (folder / "h.cpp").write_text(harness)
    target = ["-target", "i686-pc-windows-gnu", "-march=pentium3"]
    clang = str(LLVM / "bin" / "clang.exe")
    subprocess.run([clang, "-c", "h.cpp", *target, "-mlong-double-64", "-O2", "-ffreestanding",
                    "-fms-extensions", "-fno-exceptions", "-fno-rtti", "-nostdinc",
                    "-isystem", str(LLVM / "lib/clang/24/include"), "-isystem", str(SDK / "include"),
                    "-include", "picolibc.h", "-D_XBOX", "-DXBOX", "-o", "h.obj"], cwd=folder, check=True)
    subprocess.run([clang, "h.obj", *target, "-nostdlib", "-nostartfiles", "-fuse-ld=lld",
                    "-Wl,--image-base=0x400000", "-Wl,--gc-sections", "-e", entry,
                    *[f"-Wl,-u,{name}" for name in keep], "-Wl,--start-group",
                    *[str(SDK / "lib" / f"lib{n}.lib") for n in ("c", "xapi", "kernel")],
                    str(LLVM / "lib/clang/24/lib/windows/libclang_rt.builtins-i386.a"),
                    "-Wl,--end-group", "-Wl,-Map=h.map", "-o", "h.exe"], cwd=folder, check=True)
    exe = (folder / "h.exe").read_bytes()
    # console_map.symbols() places the map at XShell's image base.
    symbols = {n: at - 0x10000 + 0x400000 for n, at in console_map.symbols(folder / "h.map").items()}
    return console_map.flat(exe, 0x400000), symbols


class Cpu:
    def __init__(self, images):
        self.u = unicorn.Uc(unicorn.UC_ARCH_X86, unicorn.UC_MODE_32)
        for base, image in images:
            self.u.mem_map(base, (len(image) + 0x1FFFF) & ~0xFFFF)
            self.u.mem_write(base, image)
        for at in (STACK, DATA, OUT, END, HEAP):
            self.u.mem_map(at, 0x10000)

    def use_our_heap(self, symbols):
        """There is no kernel here for malloc; long formats are copied to one, and
        text that exactly fills its buffer is formatted in another."""
        def allocate(u, address, size, data):
            esp = u.reg_read(x86.UC_X86_REG_ESP)
            back, wanted = struct.unpack("<II", u.mem_read(esp, 8))
            if address == symbols["_malloc"]:
                # Both can be live at once, so each gets its own.
                assert self.heap + wanted <= HEAP + 0x10000
                u.reg_write(x86.UC_X86_REG_EAX, self.heap)
                self.heap += (wanted + 15) & ~15
            u.reg_write(x86.UC_X86_REG_ESP, esp + 4)
            u.reg_write(x86.UC_X86_REG_EIP, back)
        for name in ("_malloc", "_free"):
            at = symbols[name]
            self.u.hook_add(unicorn.UC_HOOK_CODE, allocate, begin=at, end=at)

    def call(self, function, arguments):
        self.heap = HEAP
        esp = STACK + 0xF000
        self.u.mem_write(esp, struct.pack(f"<{len(arguments) + 1}I", END, *arguments))
        self.u.reg_write(x86.UC_X86_REG_ESP, esp)
        self.u.emu_start(function, END, count=2_000_000)
        if self.u.reg_read(x86.UC_X86_REG_EIP) != END:
            raise RuntimeError("did not return")
        result = self.u.reg_read(x86.UC_X86_REG_EAX)
        return result - (1 << 32) if result >> 31 else result


def arguments_for(text):
    """The 32-bit argument words a format takes, and the strings they point at."""
    words, strings, numbers = [], bytearray(), iter([7, 1234, 2025, 3, 45, 250, 9, 1])

    def pointer(value, wide):
        at = DATA + 0x1000 + len(strings)
        strings.extend((value + "\0").encode("utf-16-le" if wide else "latin-1"))
        strings.extend(bytes(-len(strings) % 4))
        return at

    for width, precision, size, kind in SPEC.findall(text):
        if kind == "%":
            continue
        words += [12] if width == "*" else []
        words += [5] if precision == "*" else []
        if kind in "diuxX":
            words.append(next(numbers))
        elif kind == "f":
            words += struct.unpack("<II", struct.pack("<d", next(numbers) * 1.37))
        elif kind == "c":
            words.append(ord("Q"))
        elif kind == "s" and size == "h" or kind == "S":
            words.append(pointer("narrow text", False))
        elif kind == "s":
            words.append(pointer("wide t\u00e9xt \u30c6", True))
        else:
            raise SystemExit(f"no argument made for %{size}{kind} in {text!r}")
    if len(words) > 12:
        raise SystemExit(f"more than twelve argument words: {text!r}")
    return words + [0] * (12 - len(words)), bytes(strings)


def formats():
    found = set()
    data = (ROOT / "media" / "xlaunch.strings").read_bytes()
    for offset in (0, 1):
        text = data[offset:].decode("utf-16-le", "ignore")
        found |= {s for s in re.findall(r"[^\x00]*%[^\x00]*", text) if len(s) < 400 and SPEC.search(s)}
    for path in sorted((ROOT / "src").glob("*.[ch]*")):
        for literal in re.findall(r'L"((?:[^"\\\n]|\\.)*%(?:[^"\\\n]|\\.)*)"', path.read_text(encoding="utf-8")):
            found.add(literal.replace("\\r", "\r").replace("\\n", "\n").replace('\\"', '"').replace("\\\\", "\\"))
    return sorted(found)


def run(cpu, function, name, text, count):
    words, strings = arguments_for(text)
    cpu.u.mem_write(DATA, (text + "\0").encode("utf-16-le"))
    cpu.u.mem_write(DATA + 0x1000, strings or b"\0")
    cpu.u.mem_write(DATA + 0x8000, struct.pack("<12I", *words))
    cpu.u.mem_write(OUT, b"\xaa" * 0x2000)
    if name == "swprintf":
        ours = [OUT, DATA, DATA + 0x8000]
        theirs = [OUT, DATA, *words]
    elif name == "snwprintf":
        ours = [OUT, count, DATA, DATA + 0x8000]
        theirs = [OUT, count, DATA, *words]
    else:
        ours = theirs = [OUT, count, DATA, DATA + 0x8000]
    result = cpu.call(function, ours if function >= 0x400000 else theirs)
    return result, bytes(cpu.u.mem_read(OUT, 0x2000))


def terminated(buffer):
    return next((buffer[:i] for i in range(0, len(buffer), 2) if buffer[i:i + 2] == b"\0\0"), None)


def main():
    with tempfile.TemporaryDirectory() as folder:
        image, symbols = build(Path(folder))
    cpu = Cpu([(delink.BASE, delink.image), (0x400000, image)])
    cpu.call(FLOAT_INIT, [])
    cpu.use_our_heap(symbols)
    cases, failures = 0, []
    for text in formats():
        for name, theirs in CONSOLE.items():
            ours = symbols[f"_ours_{name}"]
            a, b = run(cpu, theirs, name, text, 0x800), run(cpu, ours, name, text, 0x800)
            cases += 1
            if a[0] != b[0] or terminated(a[1]) != terminated(b[1]) or terminated(a[1]) is None:
                failures.append(f"{name} {text!r}: console {a[0]} {terminated(a[1])!r}, ours {b[0]} {terminated(b[1])!r}")
                continue
            length = a[0]
            # Exactly full, one short, and much too small.
            for count in {length + 1, length, max(1, length // 2)} if name != "swprintf" else ():
                a, b = run(cpu, theirs, name, text, count), run(cpu, ours, name, text, count)
                cases += 1
                if count >= length:  # it fits: all the same, unterminated when exactly full
                    same = a[0] == b[0] == length and a[1][:2 * count] == b[1][:2 * count]
                else:
                    kept = 2 * (count - 1)
                    same = a[0] < 0 and b[0] < 0 and a[1][:kept] == b[1][:kept] \
                        and b[1][kept:kept + 2] == b"\0\0"
                if not same or b[1][2 * count:2 * count + 2] != b"\xaa\xaa":
                    failures.append(f"{name} {text!r} in {count}: console {a[0]} {a[1][:2 * count]!r}, "
                                    f"ours {b[0]} {b[1][:2 * count + 2]!r}")
    for line in failures[:25]:
        print("FAIL:", line.encode("unicode_escape").decode())
    print(f"{'FAIL' if failures else 'OK'}: {len(formats())} formats, {cases} comparisons, {len(failures)} differ")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
