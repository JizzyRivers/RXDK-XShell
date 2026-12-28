"""Repackage an XBE as a flat PE32 (file offset == RVA) so disassemblers load it.

Usage: python xbe2pe.py input.xbe output.exe
"""
import struct
import sys

ENTRY_KEYS = (0xA8FC57AB, 0x94859D4B)  # retail, debug


def main(src, dst):
    x = open(src, "rb").read()
    u = lambda o: struct.unpack_from("<I", x, o)[0]
    assert x[:4] == b"XBEH", "not an XBE"
    base = u(0x104)
    sections = []
    for i in range(u(0x11C)):
        flags, va, vsize, raw, rsize, name = struct.unpack_from("<6I", x, u(0x120) - base + i * 0x38)
        label = x[name - base:].split(b"\0")[0]
        sections.append((label, va - base, vsize, raw, rsize, flags))

    size = (max(rva + vsize for _, rva, vsize, *_ in sections) + 0xFFF) & ~0xFFF
    image = bytearray(size)
    for _, rva, vsize, raw, rsize, _ in sections:
        n = min(rsize, vsize)
        image[rva:rva + n] = x[raw:raw + n]

    entry = next(e for e in (u(0x128) ^ k for k in ENTRY_KEYS)
                 if any(rva <= e - base < rva + vs for _, rva, vs, *_ in sections))

    pe = 0x80
    image[0:2] = b"MZ"
    struct.pack_into("<I", image, 0x3C, pe)
    struct.pack_into("<4sHHIIIHH", image, pe, b"PE\0\0", 0x14C, len(sections), 0, 0, 0, 0xE0, 0x102)
    opt = pe + 24
    struct.pack_into("<HBBIIIIII", image, opt, 0x10B, 7, 10, 0, 0, 0, entry - base, 0x1000, 0)
    struct.pack_into("<III", image, opt + 28, base, 0x20, 0x20)
    struct.pack_into("<HHHHHHIIII", image, opt + 40, 4, 0, 0, 0, 4, 0, 0, size, 0x1000, 0)
    struct.pack_into("<HHIIIIII", image, opt + 68, 2, 0, 0x40000, 0x1000, 0x100000, 0x1000, 0, 16)
    for i, (label, rva, vsize, _, _, flags) in enumerate(sections):
        executable = flags & 4
        chars = 0x40000000 | (0x20000020 if executable else 0x40) | (0x80000000 if flags & 1 else 0)
        struct.pack_into("<8sIIIIIIHHI", image, opt + 0xE0 + i * 40,
                         label[:8], vsize, rva, vsize, rva, 0, 0, 0, 0, chars)
    open(dst, "wb").write(image)
    print(f"entry {entry:#x}, {len(sections)} sections, {size:#x} bytes -> {dst}")


if __name__ == "__main__":
    main(*sys.argv[1:3])
