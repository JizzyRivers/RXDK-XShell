"""Check that each of XShell's functions is called the way the console calls it.

A wrong calling convention or argument count still compiles and links, then
unbalances the stack when the call returns (ResetDisplay was once declared
__cdecl while the console's copy ends in `ret 0xc`). For every function in
tools/console_functions.tsv this compares the `ret N` of the compiled one in
analysis/xshell_rxdk.exe with that of the console's in analysis/xshell.exe.

It also checks functions src/ declares `void`: if a call to one in the console's
code reads eax afterwards, the function returns something after all
(ShowProgress was once declared void while a caller tests whether it started).
Run after tools/relink_rxdk.sh.

Usage: python tools/check_conventions.py [source dir]
"""
import bisect
import re
import struct
import sys
from pathlib import Path

import capstone
from capstone import x86_const as x86

import console_map

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x10000


def returns(image, address, starts=()):
    """The byte counts of the `ret` instructions reachable from address.

    With the sorted starts of the functions, a walk does not run on into the
    next one after a call that never returns, or out of one through its
    neighbour's switch table.
    """
    owner = lambda a: bisect.bisect_right(starts, a)
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    found, seen, work = set(), set(), [address]
    while work and len(seen) < 20000:
        at = work.pop()
        while at not in seen and BASE <= at < BASE + len(image):
            seen.add(at)
            insn = next(decoder.disasm(image[at - BASE:at - BASE + 15], at, 1), None)
            if not insn or insn.mnemonic == "int3":
                break
            if insn.group(x86.X86_GRP_RET):
                found.add(insn.operands[0].imm if insn.operands else 0)
                break
            direct = insn.operands and insn.operands[0].type == x86.X86_OP_IMM
            if insn.group(x86.X86_GRP_JUMP):
                if direct:
                    work.append(insn.operands[0].imm)
                elif image[at - BASE:at - BASE + 3][:2] == b"\xff\x24":  # switch
                    table = struct.unpack_from("<I", image, at - BASE + 3)[0]
                    while BASE <= table < BASE + len(image) - 4:
                        target = struct.unpack_from("<I", image, table - BASE)[0]
                        if abs(target - at) >= 0x2000 or (starts and owner(target) != owner(at)):
                            break
                        work.append(target)
                        table += 4
                if insn.mnemonic == "jmp":
                    break
            at += insn.size
            if starts and starts[owner(at) - 1] == at:
                break
    return found


def call_sites(image):
    """{target: [address after each direct call to it]}, jump thunks followed."""
    sites = {}
    at = image.find(b"\xe8")
    while 0 <= at < len(image) - 4:
        target = (BASE + at + 5 + struct.unpack_from("<i", image, at + 1)[0]) & 0xFFFFFFFF
        if BASE <= target < BASE + len(image) - 4:
            if image[target - BASE] == 0xE9:
                onward = target + 5 + struct.unpack_from("<i", image, target - BASE + 1)[0]
                target = onward & 0xFFFFFFFF
            sites.setdefault(target, []).append(BASE + at + 5)
        at = image.find(b"\xe8", at + 1)
    return sites


def reads_result(image, address):
    """Whether the code at address reads eax, ax or al before setting it."""
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    eax = {x86.X86_REG_EAX, x86.X86_REG_AX, x86.X86_REG_AL, x86.X86_REG_AH}
    for insn in decoder.disasm(image[address - BASE:address - BASE + 60], address):
        if insn.mnemonic in ("int3", "nop") or insn.group(x86.X86_GRP_CALL):
            return False
        if insn.group(x86.X86_GRP_RET) or insn.mnemonic == "jmp":
            return False
        read, written = insn.regs_access()
        operands = insn.operands
        # xor eax,eax and the like set it whatever it held.
        same = (len(operands) == 2 and operands[0].type == operands[1].type == x86.X86_OP_REG
                and operands[0].reg == operands[1].reg)
        forced = (len(operands) == 2 and operands[1].type == x86.X86_OP_IMM
                  and (insn.mnemonic, operands[1].imm) in (("and", 0), ("or", -1)))
        cleared = (same and insn.mnemonic in ("xor", "sub", "sbb")) or forced
        if eax & set(read) and not cleared:
            return True
        if eax & set(written):
            return False
    return False


def strip_comments(text):
    """Blank out comments and preprocessor lines, keeping line numbers."""
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    text = re.sub(r"//[^\n]*|/\*.*?\*/", blank, text, flags=re.S)
    return re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", blank, text, flags=re.M)


def enclosing_class(text, end):
    """The class or struct whose body position end is directly inside, or None."""
    stack, start = [], 0
    for m in re.finditer(r"[{};]", text[:end]):
        if m.group(0) == "{":
            head = text[start:m.start()]
            found = re.search(r"\b(?:class|struct)\s+(\w+)", head)
            stack.append(found.group(1) if found and ")" not in head else None)
        elif m.group(0) == "}" and stack:
            stack.pop()
        start = m.end()
    return stack[-1] if stack else None


def declared_void(source):
    """`name` or `Class::name` of every function src/ declares to return nothing."""
    found = set()
    for path in sorted(Path(source).rglob("*")):
        if path.suffix not in (".cpp", ".h"):
            continue
        text = strip_comments(path.read_text(encoding="utf-8"))
        for m in re.finditer(r"\bvoid\s+(?:(?:__\w+|WINAPI|CALLBACK)\s+)?((?:\w+::)?~?\w+)\s*\(", text):
            name = m.group(1)
            owner = None if "::" in name else enclosing_class(text, m.start())
            found.add(f"{owner}::{name}" if owner else name)
    return found


def main(source=ROOT / "src"):
    theirs = (ROOT / "analysis" / "xshell.exe").read_bytes()
    ours = console_map.flat(console_map.EXE.read_bytes(), BASE)
    symbols = console_map.symbols()
    functions = console_map.functions()
    void = declared_void(source)
    sites = call_sites(theirs)
    checked, unknown, wrong = 0, [], []
    starts = sorted(set(symbols.values()))
    for address, symbol in sorted(functions.items()):
        where = f"{address:08x} {symbol}"
        if symbol not in symbols:
            wrong.append(f"{where}: not in the linked program")
            continue
        if console_map.plain(symbol) in void:
            used = [a for a in sites.get(address, []) if reads_result(theirs, a)]
            if used:
                wrong.append(f"{where}: declared void, but the console reads a result "
                             f"after the call at {used[0] - 5:08x}")
        expected, actual = returns(theirs, address), returns(ours, symbols[symbol], starts)
        if not expected or not actual:
            unknown.append(where)
            continue
        checked += 1
        if actual != expected:
            wrong.append(f"{where}: pops {sorted(actual)} bytes, the console's pops {sorted(expected)}")
    for message in wrong:
        print(message)
    for where in unknown:
        print(f"{where}: no return found, not checked")
    print(f"{checked} functions checked, {len(wrong)} wrong, {len(unknown)} without a return to compare")
    return 1 if wrong or not checked else 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
