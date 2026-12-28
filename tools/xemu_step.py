"""Single-step the relinked build from an address until it leaves and stays gone.

Usage: python xemu_step.py <start hex> <work dir> [max steps]
Kernel calls are stepped over. Prints the last user-mode addresses before the
CPU entered the kernel and did not come back.
"""
import collections
import socket
import subprocess
import sys
from pathlib import Path

from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb

ROOT = Path(__file__).resolve().parent.parent
start, work = int(sys.argv[1], 16), Path(sys.argv[2]).resolve()
limit = int(sys.argv[3]) if len(sys.argv) > 3 else 20000
iso = make_iso(ROOT / "analysis" / "xshell_5849.xbe", work, "step")
process = subprocess.Popen(
    [str(KIT / "xemu.exe"), "-config_path", str(config(work, iso)), "-snapshot",
     "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
    cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
try:
    gdb = Gdb()
    gdb.ask(f"Z0,{start:x},1")
    gdb.send("c")
    gdb.receive(90)
    gdb.ask(f"z0,{start:x},1")
    recent = collections.deque(maxlen=16)
    for step in range(limit):
        gdb.send("s")
        gdb.receive(10)
        r = gdb.registers()
        if r["eip"] < 0x80000000:
            recent.append(r)
            continue
        stack = gdb.words(r["esp"], 4)
        back = stack[0] if stack and 0x10000 < stack[0] < 0x800000 else None
        if back:
            gdb.ask(f"Z0,{back:x},1")
            gdb.send("c")
            try:
                gdb.receive(8)
                gdb.ask(f"z0,{back:x},1")
                continue
            except socket.timeout:
                pass
        print(f"left for the kernel at {r['eip']:x} after {step} steps; stack",
              " ".join(f"{v:08x}" for v in stack))
        break
    else:
        print("step limit reached")
    for r in recent:
        print(f"  eip {r['eip']:08x} eax {r['eax']:08x} ecx {r['ecx']:08x} esi {r['esi']:08x}")
finally:
    process.kill()
