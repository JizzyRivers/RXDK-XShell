"""The C runtime calls XShell makes behave as the console's do.

XShell was written against Microsoft's runtime; RXDK's follows standard C. Each
function is run in an emulator, the console's own from analysis/xshell.exe and
the SDK's linked into a small program, on the same input. The wide printf
functions have their own test, test_formats.py.

Usage: python tools/test_runtime.py   (needs unicorn; RXDK_SDK to test another SDK)
"""
import itertools
import re
import struct
import sys
import tempfile
from pathlib import Path

import delink
import test_formats
from test_formats import DATA, OUT, Cpu

ROOT = Path(__file__).resolve().parent.parent

HARNESS = r"""
#include <xtl.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <wchar.h>
#include <wctype.h>
#include "LETTERS"
#define ARGS a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]
extern "C" int ours_snprintf(char* to, size_t count, const char* format, const unsigned* a)
{ return _snprintf(to, count, format, ARGS); }
extern "C" int ours_sprintf(char* to, const char* format, const unsigned* a)
{ return sprintf(to, format, ARGS); }
extern "C" int ours_sscanf(const char* text, int* a)
{ return sscanf(text, "%d.%d.%d.%d", a, a + 1, a + 2, a + 3); }
extern "C" int ours_stricmp(const char* a, const char* b) { return _stricmp(a, b); }
extern "C" int ours_strnicmp(const char* a, const char* b, size_t n) { return _strnicmp(a, b, n); }
extern "C" int ours_wcsicmp(const wchar_t* a, const wchar_t* b) { return _wcsicmp(a, b); }
extern "C" int ours_tolower(int c) { return tolower(c); }
extern "C" int ours_towlower(int c) { return towlower(static_cast<wint_t>(c)); }
extern "C" int ours_towupper(int c) { return towupper(static_cast<wint_t>(c)); }
// src/letters.h, where the console asked iswctype for its letter bits.
extern "C" int ours_isletter(int c) { return IsLetter(static_cast<wchar_t>(c)); }
extern "C" wchar_t* ours_wcstok(wchar_t* text, const wchar_t* by, wchar_t** rest)
{ return wcstok(text, by, rest); }
"""
CONSOLE = {"snprintf": 0x916E6, "sprintf": 0x91CBD, "stricmp": 0x91747,
           "strnicmp": 0x93BC2, "wcsicmp": 0x932FB, "tolower": 0x92F39, "towlower": 0x93944,
           "towupper": 0x9398B, "isletter": 0x92EAD}

SPEC = test_formats.SPEC
A, B = DATA + 0x2000, DATA + 0x4000  # two strings, or a string and a result
failures, compared = [], 0


def narrow_formats():
    found = set()
    for path in sorted((ROOT / "src").glob("*.cpp")):
        source = path.read_text(encoding="utf-8")
        for literal in re.findall(r'(?<![L\w])"((?:[^"\\\n]|\\.)*%(?:[^"\\\n]|\\.)*)"', source):
            text = literal.replace("\\\\", "\\").replace('\\"', '"')
            if "%%fs" not in literal and SPEC.search(text):
                found.add(text)
    return sorted(found)


def arguments(text):
    """The argument words for a narrow format: %s is narrow, %S and %ls wide."""
    words, strings, numbers = [], bytearray(), itertools.cycle([7, 1234, 2025, 3, 45, 250])

    def pointer(value, wide):
        at = DATA + 0x1000 + len(strings)
        strings.extend((value + "\0").encode("utf-16-le" if wide else "latin-1"))
        strings.extend(bytes(-len(strings) % 4))
        return at

    for _, _, size, kind in SPEC.findall(text):
        if kind in "diuxX":
            words.append(next(numbers))
        elif kind == "c":
            words.append(ord("Q"))
        elif kind == "S" or kind == "s" and size in ("l", "w"):
            words.append(pointer("wide text", True))
        elif kind == "s":
            words.append(pointer("narrow text", False))
        elif kind != "%":
            raise SystemExit(f"no argument made for %{size}{kind} in {text!r}")
    return words + [0] * (12 - len(words)), bytes(strings)


def narrow(cpu, function, ours, name, text, count):
    words, strings = arguments(text)
    cpu.u.mem_write(A, text.encode("latin-1") + b"\0")
    cpu.u.mem_write(DATA + 0x1000, strings or b"\0")
    cpu.u.mem_write(DATA + 0x8000, struct.pack("<12I", *words))
    cpu.u.mem_write(OUT, b"\xaa" * 0x1000)
    head = [OUT, count, A] if name == "snprintf" else [OUT, A]
    result = cpu.call(function, head + ([DATA + 0x8000] if ours else words))
    return result, bytes(cpu.u.mem_read(OUT, 0x400))


def main():
    with tempfile.TemporaryDirectory() as folder:
        image, symbols = test_formats.build(
            Path(folder), HARNESS.replace("LETTERS", (ROOT / "src" / "letters.h").as_posix()), "_ours_snprintf", [f"_ours_{n}" for n in (*CONSOLE, "sscanf", "wcstok")])
    cpu = Cpu([(delink.BASE, delink.image), (0x400000, image)])
    cpu.call(test_formats.FLOAT_INIT, [])
    cpu.use_our_heap(symbols)
    ours = {name: symbols[f"_ours_{name}"] for name in (*CONSOLE, "sscanf", "wcstok")}
    counted = {}

    def differ(name, what, a, b):
        global compared
        compared += 1
        if a != b:
            counted[name] = counted.get(name, 0) + 1
            if counted[name] <= 3:  # enough to see what is wrong
                failures.append(f"{name} {what}: console {a!r}, ours {b!r}")

    def both(name, arguments_, result=lambda r: r):
        return (result(cpu.call(CONSOLE[name], arguments_)),
                result(cpu.call(ours[name], arguments_)))

    for text in narrow_formats():
        for name in ("sprintf", "snprintf"):
            if name == "sprintf":
                counts = [0]
            else:
                length = narrow(cpu, CONSOLE[name], False, name, text, 0x300)[0]
                counts = [0x300, length + 1, length, max(1, length // 2)]
            for count in counts:
                a = narrow(cpu, CONSOLE[name], False, name, text, count)
                b = narrow(cpu, ours[name], True, name, text, count)
                if name == "snprintf" and a[0] < 0:
                    # Too long: both fail, having kept the same count - 1 characters.
                    a, b = (a[0] < 0, a[1][:count - 1]), (b[0] < 0, b[1][:count - 1])
                else:
                    a, b = (a[0], a[1][:a[0] + 1]), (b[0], b[1][:a[0] + 1])
                differ(name, f"{text!r} in {count}", a, b)

    sign = lambda r: (r > 0) - (r < 0)
    pairs = [("default.xbe", "DEFAULT.XBE"), ("a_b", "aab"), ("Zed", "_zed"), ("abc", "abd"),
             ("", "a"), ("Caf\xe9", "CAF\xc9"), ("\xc9t\xe9", "zoo"), ("same", "same")]
    for first, second in pairs:
        for wide, names in ((False, ("stricmp", "strnicmp")), (True, ("wcsicmp",))):
            encoding = "utf-16-le" if wide else "latin-1"
            cpu.u.mem_write(A, (first + "\0").encode(encoding))
            cpu.u.mem_write(B, (second + "\0").encode(encoding))
            for name in names:
                extra = [3] if name == "strnicmp" else []
                differ(name, f"{first!r} {second!r}", *both(name, [A, B] + extra, sign))

    # Latin, Greek, Cyrillic, kana, the full-width forms, and a CJK character.
    characters = [*range(0, 0x530), *range(0x3040, 0x3100), *range(0xFF00, 0xFF60), 0x4E00]
    for c in characters:
        differ("towlower", hex(c), *both("towlower", [c], lambda r: r & 0xFFFF))
        differ("towupper", hex(c), *both("towupper", [c], lambda r: r & 0xFFFF))
        # The console's is iswctype(c, bits): 0x103 is upper, lower and letter.
        a = bool(cpu.call(CONSOLE["isletter"], [c, 0x103]) & 0xFFFF)
        differ("isletter", hex(c), a, bool(cpu.call(ours["isletter"], [c]) & 0xFF))
    for c in range(0, 128):
        differ("tolower", hex(c), *both("tolower", [c]))

    # The console's sscanf needs its thread data, which there is none of here, so
    # ours is held to what Microsoft's returns: the fields read, and their values.
    for text, wanted in (("10.0.0.1", (10, 0, 0, 1)), ("255.255.255.0", (255, 255, 255, 0)),
                         (" 1. 2. 3. 4", (1, 2, 3, 4)), ("1.2.3", (1, 2, 3)), ("a.b.c.d", ()),
                         ("-1.2.3.4", (-1, 2, 3, 4)), ("1.2.3.4.5", (1, 2, 3, 4)),
                         ("010.08.09.1", (10, 8, 9, 1))):
        cpu.u.mem_write(A, text.encode() + b"\0")
        cpu.u.mem_write(B, bytes(16))
        r = cpu.call(ours["sscanf"], [A, B])
        got = struct.unpack("<4i", bytes(cpu.u.mem_read(B, 16)))[:len(wanted)]
        differ("sscanf", repr(text), (len(wanted), wanted), (r, got))

    # src/ passes wcstok a place to keep its progress; the console's keeps that in
    # thread data. The tokens are the runs between the separators either way.
    for text in ("Language 1", "  SafeArea\t\tYes\r\n", "", "   ", "one", "a  b   c"):
        cpu.u.mem_write(A, (text + "\0").encode("utf-16-le") + bytes(8))
        cpu.u.mem_write(B, (" \t\r\n\0").encode("utf-16-le"))
        cpu.u.mem_write(B + 0x100, bytes(4))
        tokens, at = [], A
        for _ in range(6):
            r = cpu.call(ours["wcstok"], [at, B, B + 0x100]) & 0xFFFFFFFF
            if not r:
                break
            tokens.append(r - A)
            at = 0
        differ("wcstok", repr(text), [m.start() for m in re.finditer(r"[^ \t\r\n]+", text)],
               [(t // 2) for t in tokens])

    for line in failures:
        print("FAIL:", line)
    for name, count in counted.items():
        if count > 3:
            print(f"FAIL: {name}: {count} differ in all")
    print(f"{'FAIL' if counted else 'OK'}: {compared} comparisons, {sum(counted.values())} differ")
    sys.exit(1 if counted else 0)


if __name__ == "__main__":
    main()
