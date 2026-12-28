"""Sample where a build is after it reaches main, to find hangs.

Usage: python xemu_sample.py <xbe> <map file> <work dir> [samples] [seconds]
Each sample interrupts the console and prints the instruction pointer and the
ebp chain, named from the map.
"""
import bisect
import subprocess
import sys
import time
from pathlib import Path

from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb, relocated, symbols


def main(xbe, map_file, work, samples="6", seconds="5"):
    work, xbe = Path(work).resolve(), Path(xbe).resolve()
    table = relocated(symbols(map_file), map_file, xbe)
    # Section names in an lld map would hide the functions inside them.
    ordered = sorted((a, n) for n, a in table.items() if ":(" not in n and not n.startswith("."))
    starts = [a for a, _ in ordered]

    def name(address):
        i = bisect.bisect_right(starts, address) - 1
        if i < 0 or address - starts[i] > 0x4000:
            return f"{address:08x}"
        return f"{address:08x} {ordered[i][1]}+{address - starts[i]:x}"

    iso = make_iso(xbe, work, "sample")
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(config(work, iso)), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        gdb = Gdb()
        gdb.ask(f"Z0,{table['_main']:x},1")
        gdb.send("c")
        gdb.receive(90)
        gdb.ask(f"z0,{table['_main']:x},1")
        for n in range(int(samples)):
            gdb.send("c")
            time.sleep(float(seconds))
            gdb.sock.sendall(b"\x03")
            gdb.receive(20)
            r = gdb.registers()
            print(f"sample {n}: eip {name(r['eip'])} esp {r['esp']:08x} eax {r['eax']:08x} ecx {r['ecx']:08x}")
            if n == 0:
                print(f"    esi {r['esi']:08x} ebx {r['ebx']:08x} edi {r['edi']:08x}")
                for k, word in enumerate(gdb.words(r["esp"], 200)):
                    if 0x12000 <= word < 0x71000 + 0 or 0x92000 <= word < 0x330000:
                        print(f"    stack[{k}] {name(word)}")
            frame = r["ebp"]
            for _ in range(14):
                link = gdb.words(frame, 2) if frame else []
                if len(link) < 2:
                    break
                frame, back = link
                print("    from", name(back))
    finally:
        process.kill()


if __name__ == "__main__":
    main(*sys.argv[1:])
