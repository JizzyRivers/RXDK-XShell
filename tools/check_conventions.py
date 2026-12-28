"""Check that src/ declares each console function the way the console calls it.

A wrong calling convention or argument count still compiles and links, then
unbalances the stack when the call returns (ResetDisplay was once declared
__cdecl while the console's copy ends in `ret 0xc`). For every function declared
with XS_ORIGINAL or XS_REPLACE this compares the bytes its declaration makes the
callee pop with the `ret N` of the function at that address in analysis/xshell.exe.

It also checks functions src/ replaces and declares `void`: if a call to one in
the console's code reads eax afterwards, the function returns something after all
(ShowProgress was once declared void while a caller tests whether it started).

Usage: python tools/check_conventions.py [source dir]
"""
import re
import struct
import sys
from pathlib import Path

import capstone
from capstone import x86_const as x86

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x10000
# Types that take more than one stack slot when passed by value.
WIDE = {"double": 8, "__int64": 8, "LONGLONG": 8, "ULONGLONG": 8, "DWORD64": 8,
        "LARGE_INTEGER": 8, "ULARGE_INTEGER": 8, "FILETIME": 8}
MARK = re.compile(r"\bXS_(ORIGINAL|REPLACE)\(([0-9a-fA-F]{8})\)")
STDCALL = re.compile(r"\b(XS_STDCALL|__stdcall|WINAPI|CALLBACK|NTAPI|STDMETHODCALLTYPE)\b")


def returns(image, address):
    """The byte counts of the `ret` instructions reachable from address."""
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
                        if abs(target - at) >= 0x2000:
                            break
                        work.append(target)
                        table += 4
                if insn.mnemonic == "jmp":
                    break
            at += insn.size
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


def returns_nothing(statement):
    statement = re.sub(r'^(extern "C"|static|virtual|inline)\s+', "", statement)
    return bool(re.match(r"void\b(?!\s*\*)", statement))


def strip_comments(text):
    """Blank out comments and preprocessor lines, keeping line numbers."""
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    text = re.sub(r"//[^\n]*|/\*.*?\*/", blank, text, flags=re.S)
    return re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", blank, text, flags=re.M)


def in_class(text, end):
    """Whether position end is directly inside a class or struct body."""
    stack, start = [], 0
    for m in re.finditer(r"[{};]", text[:end]):
        if m.group(0) == "{":
            head = text[start:m.start()]
            stack.append(bool(re.search(r"\b(class|struct)\b", head)) and ")" not in head)
        elif m.group(0) == "}" and stack:
            stack.pop()
        start = m.end()
    return bool(stack) and stack[-1]


def split_parameters(text):
    parts, depth, last = [], 0, 0
    for i, c in enumerate(text):
        if c in "(<[":
            depth += 1
        elif c in ")>]":
            depth -= 1
        elif c == "," and not depth:
            parts.append(text[last:i])
            last = i + 1
    parts.append(text[last:])
    return [p.strip() for p in parts if p.strip() not in ("", "void")]


def size_of(parameter):
    if re.search(r"[*&\[(]", parameter):
        return 4
    return next((size for name, size in WIDE.items()
                 if re.search(rf"\b{name}\b", parameter)), 4)


def declarations(path):
    """Yield (line, address, declaration, bytes the callee pops) for functions."""
    text = strip_comments(path.read_text(encoding="utf-8"))
    for mark in MARK.finditer(text):
        head = text[:mark.start()]
        start = max(head.rfind(c) for c in ";{}") + 1
        statement = re.sub(r"\b(public|private|protected)\s*:", " ", head[start:])
        statement = " ".join(statement.split())
        body = re.sub(r"\)\s*(const|override|final)$", ")", statement)
        if not body.endswith(")"):
            continue  # data
        depth, open_at = 0, len(body) - 1
        while open_at >= 0:
            depth += {")": 1, "(": -1}.get(body[open_at], 0)
            if not depth:
                break
            open_at -= 1
        if body[:open_at].rstrip().endswith(")"):
            continue  # a pointer to a function, so data
        parameters = split_parameters(body[open_at + 1:-1])
        member = (not statement.startswith('extern "C"') and in_class(text, start)
                  and not re.search(r"\bstatic\b", statement))
        if "..." in parameters:
            pops = 0
        elif "XS_THISCALL" in statement:
            pops = sum(map(size_of, parameters if member else parameters[1:]))
        elif STDCALL.search(statement) or member:
            pops = sum(map(size_of, parameters))
        elif re.search(r"\b(__fastcall|XS_FASTCALL)\b", statement):
            pops = sum(map(size_of, parameters[2:]))
        else:
            pops = 0
        line = text.count("\n", 0, mark.start()) + 1
        yield line, int(mark.group(2), 16), statement, pops, mark.group(1) == "REPLACE"


def main(source=ROOT / "src"):
    image = (ROOT / "analysis" / "xshell.exe").read_bytes()
    checked, unknown, wrong = 0, [], []
    sites = call_sites(image)
    for path in sorted(Path(source).rglob("*")):
        if path.suffix not in (".cpp", ".h"):
            continue
        for line, address, statement, pops, replaced in declarations(path):
            where = f"{path.name}:{line}: {address:08x}"
            if replaced and returns_nothing(statement):
                used = [a for a in sites.get(address, []) if reads_result(image, a)]
                if used:
                    wrong.append(f"{where}: declared void, but the console reads a result "
                                 f"after the call at {used[0] - 5:08x}: {statement}")
            actual = returns(image, address)
            if not actual:
                unknown.append(where)
                continue
            checked += 1
            if actual != {pops}:
                wrong.append(f"{where}: declared to pop {pops} bytes, the console's "
                             f"pops {sorted(actual)}: {statement}")
    for message in wrong:
        print(message)
    for where in unknown:
        print(f"{where}: no return found, not checked")
    print(f"{checked} function declarations checked, {len(wrong)} wrong")
    return 1 if wrong or not checked else 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
