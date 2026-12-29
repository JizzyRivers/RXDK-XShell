"""Check that the relink with src/ leaves the same settings and sounds in memory,
and makes the same setting objects.

Usage: python tools/xemu_state.py <work dir> <step>...
Steps are xemu_input.py's. After the last one, the saved settings block and the
five sounds are read from the relink with src/ (xshell_rxdk.xbe) and from the
one without (xshell_5849.xbe), and compared. Screenshots cannot show either.

  python tools/xemu_state.py out/state wait:300 y wait:100
"""
import struct
import sys
from pathlib import Path

import delink
import xemu_input
import xemu_launch
import xemu_trace

ROOT = Path(__file__).resolve().parent.parent
SETTINGS, SOUNDS = 0x1C5050, 0x1C5D20  # in the console's binary
# The setting objects made at start-up: network, then system, video and audio.
REGISTERED = ((0x1C5338, 20), (0x1C543C, 17))
# What those, and what test_storage.py reads, are called in src/.
NAMES = {SETTINGS: "_g_settings", SOUNDS: "_g_sounds", 0x1C5338: "_g_networkSettings",
         0x1C543C: "g_systemSettings", 0x1C5D28: "_g_hardDisk", 0x1C5DA0: "_g_memoryUnitData"}


def address(xbe, va):
    """Where the console's data address `va` is in this build."""
    if xbe.name == "xshell_rxdk.xbe":
        map_file = xbe.with_suffix(".map")
        table = xemu_trace.relocated(xemu_trace.symbols(map_file), map_file, xbe)
        return table[NAMES[va]]
    data, word, base = xemu_launch.header(xbe)
    low = next(lo for name, lo, _ in delink.load_sections() if name == ".data")
    for i in range(word(0x11C)):
        at = word(0x120) - base + 0x38 * i
        if data[word(at + 20) - base:].split(b"\0")[0] == b".xsdata":
            return word(at + 4) + va - low
    raise SystemExit(f"{xbe.name} has no .xsdata section")


def read(gdb, at, size):
    words = []
    for i in range(0, (size + 3) // 4, 64):
        words += gdb.words(at + 4 * i, 64)
    return struct.pack(f"<{len(words)}I", *words)[:size]


def state(gdb, xbe):
    block = read(gdb, address(xbe, SETTINGS), 0x26C)
    text = lambda lo, size: block[lo:lo + size].decode("utf-16-le", "replace").split("\0")[0]
    found = {
        "language": text(0, 0x30), "selected program": text(0x30, 0x208),
        "last gamertag": text(0x238, 0x20),
        "memory unit, action, account": struct.unpack_from("<III", block, 0x25C),
        "safe area, HDTV, restart, expanded, no icons":
            tuple(block[i] for i in (0x258, 0x259, 0x268, 0x269, 0x26A)),
    }
    bank = gdb.words(address(xbe, SOUNDS), 1)[0]
    for i in range(5):
        sound = read(gdb, bank + 0x30 * i, 0x30)
        word = lambda o: struct.unpack_from("<I", sound, o)[0]
        path = read(gdb, word(0x24), 0x40).split(b"\0")[0].decode("latin-1") if word(0x24) else ""
        found[f"sound {i}"] = (path, word(0x2C), struct.unpack_from("<i", sound, 0x28)[0],
                               word(0x10), bool(word(4)), bool(word(0x0C)))
    for table, count in REGISTERED:
        for i, setting in enumerate(gdb.words(address(xbe, table), count)):
            # Its number, title, caption and help strings.
            found[f"setting {table:x}[{i}]"] = tuple(gdb.words(setting + 0x14, 4)) if setting else None
    return found


def run(xbe, work, steps):
    seen = {}

    class Pad(xemu_input.Pad):
        def finish(self):
            seen.update(state(self.gdb, xbe))

    original = xemu_input.Pad
    xemu_input.Pad = Pad
    try:
        xemu_input.main(str(xbe), xbe.stem, work, *steps)
    finally:
        xemu_input.Pad = original
    return seen


def main(work, *steps):
    new, old = (run(ROOT / "analysis" / f"{build}.xbe", work, steps)
                for build in xemu_launch.BUILDS)
    if not new or not old:
        raise SystemExit("FAIL: a build did not reach the last step")
    differ = [key for key in old if new[key] != old[key]]
    for key in old:
        print(f"{key}: {new[key]}" + (f"  console: {old[key]}" if key in differ else ""))
    print("FAIL" if differ else "OK: the same settings and sounds")
    return 1 if differ else 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
