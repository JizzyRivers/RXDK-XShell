"""Check that the initialisers src/ replaces are run.

Usage: python test_initialisers.py [xbe]
The console's C runtime table lists what runs before main. delink.py makes it
again, and once left out every entry that src/ had replaced, so the launcher
started with its global objects never made. Reads the built XBE and its map
(analysis/xshell_rxdk.xbe by default); no emulator.
"""
import struct
import sys
from pathlib import Path

import delink
import xemu_launch
import xemu_trace

ROOT = Path(__file__).resolve().parent.parent
TABLE = 0x1A4CD0, 0x1A4F1C  # the console's table


def main(xbe=ROOT / "analysis" / "xshell_rxdk.xbe"):
    xbe = Path(xbe).resolve()
    map_file = xbe.with_suffix(".map")
    symbols = xemu_trace.relocated(xemu_trace.symbols(map_file), map_file, xbe)
    data, word, base = xemu_launch.header(xbe)

    def read(va):
        for i in range(word(0x11C)):
            at = word(0x120) - base + 0x38 * i
            start, size, raw = word(at + 4), word(at + 8), word(at + 12)
            if start <= va < start + size:
                return struct.unpack_from("<I", data, raw + va - start)[0]
        raise SystemExit(f"{va:08x} is in no section")

    run = {read(va) for va in range(symbols["___xc_a"], symbols["___xc_z"], 4)}
    replaced, _ = delink.source_addresses()
    listed = [struct.unpack_from("<I", delink.image, va - delink.BASE)[0]
              for va in range(*TABLE, 4)]
    wanted = [va for va in listed if va in replaced]
    missing = [va for va in wanted if symbols[f"_xs_new_{va:08x}"] not in run]
    if not wanted or missing:
        raise SystemExit("FAILED: initialisers not run: "
                         + ", ".join(f"{va:08x}" for va in missing))
    print(f"OK: all {len(wanted)} initialisers from src/ are run")


if __name__ == "__main__":
    main(*sys.argv[1:])
