"""Report CPU exceptions raised once the relinked build reaches main.

Usage: python xemu_fault.py <work dir> [xbe] [map file]
Finds the kernel's exception handlers through the IDT and breaks on them, so the
faulting instruction is reported even if the kernel swallows the exception.
"""
import re
import socket
import subprocess
import sys
import time
from pathlib import Path

from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb, relocated, symbols

ROOT = Path(__file__).resolve().parent.parent
# vector -> (name, has an error code on the stack)
VECTORS = {0: ("divide", False), 3: ("breakpoint", False), 6: ("invalid opcode", False),
           13: ("protection", True), 14: ("page fault", True)}


def monitor(gdb, command):
    """Run a QEMU monitor command through the debugger connection."""
    gdb.send("qRcmd," + command.encode().hex())
    gdb.sock.settimeout(10)
    data, text = b"", ""
    while not re.search(rb"\$OK#..", data):
        data += gdb.sock.recv(4096)
    for chunk in re.findall(rb"\$O([0-9a-f]+)#..", data):
        text += bytes.fromhex(chunk.decode()).decode(errors="replace")
    gdb.sock.sendall(b"+")
    return text


def main(work, xbe=None, map_file=None):
    work = Path(work).resolve()
    xbe = Path(xbe or ROOT / "analysis" / "xshell_5849.xbe").resolve()
    map_file = map_file or ROOT / "analysis" / "xshell_5849.map"
    main_at = relocated(symbols(map_file), map_file, xbe)["_main"]
    iso = make_iso(xbe, work, "fault")
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(config(work, iso)), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        gdb = Gdb()
        gdb.ask(f"Z0,{main_at:x},1")
        gdb.send("c")
        gdb.receive(90)
        gdb.ask(f"z0,{main_at:x},1")
        idt = int(re.search(r"IDT=\s*([0-9a-f]+)", monitor(gdb, "info registers")).group(1), 16)
        handlers = {}
        for vector in VECTORS:
            low, high = gdb.words(idt + 8 * vector, 2)
            handlers[(high & 0xFFFF0000) | (low & 0xFFFF)] = vector
        for address in handlers:
            gdb.ask(f"Z0,{address:x},1")
        deadline, seen = time.time() + 45, 0
        gdb.send("c")
        while seen < 6 and time.time() < deadline:
            try:
                gdb.receive(max(1, deadline - time.time()))
            except socket.timeout:
                print("no further exceptions")
                break
            r = gdb.registers()
            if r["eip"] not in handlers:
                gdb.send("c")
                continue
            name, coded = VECTORS[handlers[r["eip"]]]
            frame = gdb.words(r["esp"], 16)
            eip = frame[1 if coded else 0]
            cr2 = re.search(r"CR2=([0-9a-f]+)", monitor(gdb, "info registers")).group(1)
            print(f"{name} at {eip:08x} cr2 {cr2} eax {r['eax']:08x} ecx {r['ecx']:08x} "
                  f"edx {r['edx']:08x} esi {r['esi']:08x} edi {r['edi']:08x} ebp {r['ebp']:08x}")
            frame_pointer, chain = r["ebp"], []
            for _ in range(12):
                link = gdb.words(frame_pointer, 2) if frame_pointer else []
                if len(link) < 2:
                    break
                frame_pointer, back = link
                chain.append(back)
            print("  stack:", " ".join(f"{v:08x}" for v in frame[4 if coded else 3:]))
            print("  callers:", " ".join(f"{v:08x}" for v in chain))
            seen += 1
            # Step off the breakpoint before arming it again.
            here = r["eip"]
            gdb.ask(f"z0,{here:x},1")
            gdb.send("s")
            gdb.receive(10)
            gdb.ask(f"Z0,{here:x},1")
            gdb.send("c")
    finally:
        process.kill()


if __name__ == "__main__":
    main(*sys.argv[1:])
