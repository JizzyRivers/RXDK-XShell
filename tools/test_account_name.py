"""The default gamertag: eight hex digits of the console's network address,
then seven random capitals from the whole alphabet.

The console's own code never picks Z. This checks src/accounts.cpp, which does.
It runs MakeAccountName from the linked program in an emulator, with what it
calls outside itself stubbed. Run after tools/relink_rxdk.sh.

Usage: python tools/test_account_name.py   (needs unicorn)
"""
import string
import subprocess
import sys

from console_map import EXE
from test_live_account import DATA, Ours

ADDRESS = bytes((0x00, 0x50, 0xF2, 0xAE, 0x3A, 0x4D))  # its last four are shown
NAME = DATA + 0x30000
NM = "C:/ProgramData/RXDK/llvm/xbox-windows-x64/bin/llvm-nm.exe"


def address_of(symbol):
    """The kernel's import stubs are in the symbol table but not the map."""
    for line in subprocess.check_output([NM, str(EXE)], text=True).splitlines():
        fields = line.split()
        if fields[-1] == symbol:
            return int(fields[0], 16)
    sys.exit(f"no {symbol}")


def main():
    program = Ours()
    draws = []

    def setting(index, type_out, value, size, size_out):
        assert index == 0x101 and size == len(ADDRESS)
        program.write(value, ADDRESS)
        return 0

    program.stub(address_of("_ExQueryNonVolatileSetting@20"), 5, setting)
    program.stub(program.symbols["_rand"], 0, lambda: draws.pop(0))
    program.stub(program.symbols["_srand"], 0, lambda: 0)
    program.stub(program.symbols["_time"], 0, lambda: 0)

    seen = set()
    for first in range(0, 260, 7):
        values = [(first + i) % 256 for i in range(7)]
        draws[:] = values
        program.write(NAME, b"\xCC" * 32)
        program.call(program.symbols["_MakeAccountName@4"], NAME)
        name = program.read(NAME, 16)
        # The console fills the letters from the last to the first.
        wanted = "f2ae3a4d" + "".join(string.ascii_uppercase[v % 26] for v in reversed(values))
        if name != wanted.encode() + b"\0":
            sys.exit(f"draws {values}: {name!r}, expected {wanted!r}")
        seen.update(wanted[8:])

    missing = sorted(set(string.ascii_uppercase) - seen)
    if missing:
        sys.exit(f"never tried: {''.join(missing)}")
    print("OK: every name is the address and seven letters, A to Z all used")


if __name__ == "__main__":
    main()
