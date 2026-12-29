"""Check src/live_account.cpp's requests against the console's, byte for byte.

Both programs' routines are run in an emulator on the same input, with what they
call stubbed: there is no account service to send to, and nothing is sent. What
is compared is what each would upload, what it returns, and what it does to the
users with the reply. Run after tools/relink_rxdk.sh.

Usage: python tools/test_live_account.py   (needs unicorn)
"""
import random
import re
import struct
import sys

import unicorn
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_ECX, UC_X86_REG_EIP, UC_X86_REG_ESP

import delink
from console_map import EXE, MAP

STACK, HEAP, DATA, END = 0x02000000, 0x03000000, 0x04000000, 0x05000000
USERS, ARGS = DATA, DATA + 0x10000
RUNNING, SUCCESS = 0, 0x001500F0
MACHINE = 0x1122334455667788
NOW = 0x01DC000012345678
REPLY = bytes((i * 7 + 3) & 0xFF for i in range(0x244))


class Program:
    """One of the two programs in an emulator, its outside calls replaced."""

    def __init__(self, pages):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_X86, unicorn.UC_MODE_32)
        mapped = set()
        for address, data in pages:
            low = address & ~0xFFF
            high = (address + len(data) + 0xFFF) & ~0xFFF
            for page in range(low, high, 0x1000):
                if page not in mapped:
                    self.uc.mem_map(page, 0x1000)
                    mapped.add(page)
            self.uc.mem_write(address, data)
        for base in (STACK, HEAP, DATA, END):
            self.uc.mem_map(base, 0x100000)
        self.hooks = {}
        self.uc.hook_add(unicorn.UC_HOOK_CODE, self.step)
        self.reset()

    def reset(self):
        for base in (HEAP, DATA):
            self.uc.mem_write(base, bytes(0x100000))
        self.heap = HEAP
        self.seen = {}
        self.users = True
        self.credential = 1
        self.machine_result = 0
        self.task_result = SUCCESS

    def stub(self, address, arguments, function):
        """function(*arguments) replaces the callee, which pops them."""
        self.hooks[address] = (arguments, function)

    def step(self, uc, address, size, data):
        if address not in self.hooks:
            return
        count, function = self.hooks[address]
        esp = uc.reg_read(UC_X86_REG_ESP)
        values = struct.unpack(f"<{count + 1}I", uc.mem_read(esp, 4 * count + 4))
        result = function(*values[1:])
        uc.reg_write(UC_X86_REG_EAX, (result or 0) & 0xFFFFFFFF)
        uc.reg_write(UC_X86_REG_ESP, esp + 4 * count + 4)
        uc.reg_write(UC_X86_REG_EIP, values[0])

    def call(self, address, *arguments, this=None):
        esp = STACK + 0xF0000
        frame = struct.pack(f"<{len(arguments) + 1}I", END, *arguments)
        esp -= len(frame)
        self.uc.mem_write(esp, frame)
        self.uc.reg_write(UC_X86_REG_ESP, esp)
        if this is not None:
            self.uc.reg_write(UC_X86_REG_ECX, this)
        self.uc.emu_start(address, END, count=200000)
        return self.uc.reg_read(UC_X86_REG_EAX)

    def read(self, address, size):
        return bytes(self.uc.mem_read(address, size))

    def word(self, address):
        return struct.unpack("<I", self.read(address, 4))[0]

    def write(self, address, data):
        self.uc.mem_write(address, bytes(data))

    def text(self, address):
        return self.read(address, 128).split(b"\0")[0].decode()

    # What both programs call, however each reaches it.
    def machine_id(self, out):
        if self.machine_result >= 0:
            self.write(out, struct.pack("<Q", MACHINE))
        return self.machine_result

    def logon_users(self):
        return USERS if self.users else 0

    def credential_present(self, user):
        return self.credential

    def clear_tickets(self):
        self.seen["cleared"] = True

    def delete_cache_file(self, kind):
        assert kind == 2  # the service tickets
        self.clear_tickets()
        return 0

    def add_user(self, user):
        self.seen["saved"] = self.read(user, 0x70)
        return self.seen.get("save_result", 0)

    def language(self):
        return 6

    def length(self, string):
        n = 0
        while self.read(string + 2 * n, 2) != b"\0\0":
            n += 1
        return n

    def to_utf8(self, page, flags, wide, count, out, room, default, used):
        data = self.read(wide, 2 * count).decode("utf-16-le", "replace").encode()
        assert page == 65001 and len(data) <= room
        self.write(out, data)
        return len(data)

    def time(self, out):
        self.write(out, struct.pack("<Q", NOW))


class Console(Program):
    def __init__(self):
        pages = []
        for _, low, high in delink.load_sections():
            start = low - delink.BASE
            pages.append((low, bytes(delink.image[start:start + high - low]).ljust(high - low, b"\0")))
        super().__init__(pages)
        self.xo = DATA + 0x20000
        self.stub(0x4E43D, 2, self.allocate)       # CXo::SysAllocZ
        self.stub(0x2E11D, 1, self.machine_id)
        self.stub(0x32991, 0, self.logon_users)
        self.stub(0x32104, 1, self.credential_present)
        self.stub(0x3526F, 0, self.clear_tickets)
        self.stub(0x5741C, 3, self.task_start)     # XrlTaskInit
        self.stub(0x573AC, 1, lambda task: 0)      # XrlTaskClose
        self.stub(0x32240, 1, self.add_user)
        self.stub(0xAA431, 0, self.language)
        self.stub(0x8B333, 1, self.length)
        self.stub(0xAA315, 8, self.to_utf8)
        self.stub(0x8A182, 1, self.time)

    def allocate(self, size, tag):
        at, self.heap = self.heap, self.heap + ((size + 15) & ~15)
        return at

    def task_start(self, task, info, event):
        self.seen["info"] = info

    def request(self, result, out):
        task = self.word(out)
        if not task:
            return result, None
        info = self.seen["info"]
        data, size, response, room = struct.unpack("<4I", self.read(task + 0x16C, 16))
        self.task, self.response = task, response
        return result, (self.word(info), self.text(self.word(info + 8)), self.read(data, size), room)

    def finish(self, reply):
        self.write(self.response, reply)
        self.write(self.task + 0x168, struct.pack("<I", self.task_result & 0xFFFFFFFF))


class Ours(Program):
    def __init__(self):
        exe = EXE.read_bytes()
        header = struct.unpack_from("<I", exe, 0x3C)[0]
        count = struct.unpack_from("<H", exe, header + 6)[0]
        optional = struct.unpack_from("<H", exe, header + 20)[0]
        base = struct.unpack_from("<I", exe, header + 24 + 28)[0]
        pages = []
        for i in range(count):
            virtual, rva, stored, raw = struct.unpack_from(
                "<IIII", exe, header + 24 + optional + 40 * i + 8)
            data = exe[raw:raw + min(virtual, stored)].ljust(virtual, b"\0")
            if virtual:
                pages.append((base + rva, data))
        super().__init__(pages)
        text = MAP.read_text(encoding="utf-8", errors="replace")
        self.symbols = {name: 0x10000 + int(at, 16) for at, name in
                        re.findall(r"^([0-9a-f]+)\s.*\s(_[\w@]+)$", text, re.M)}
        for name, count, function in (
                ("_XOnlineUploadFromMemory@44", 11, self.upload),
                ("__XOnlineGetMachineID@4", 1, self.machine_id),
                ("__XOnlineAddUserToHD@4", 1, self.add_user),
                ("__XOnlineIsUserCredentialPresent@4", 1, self.credential_present),
                ("_XOnlineGetLogonUsers@0", 0, self.logon_users),
                ("_XOnlineTaskContinue@4", 1, lambda task: self.task_result),
                ("_XGetLanguage@0", 0, self.language),
                ("_lstrlenW@4", 1, self.length),
                ("_WideCharToMultiByte@32", 8, self.to_utf8),
                ("_GetSystemTimeAsFileTime@4", 1, self.time)):
            self.stub(self.symbols[name], count, function)
        # Linked only if something in src/ deletes a cache.
        if "__XOnlineDeleteCacheFile@4" in self.symbols:
            self.stub(self.symbols["__XOnlineDeleteCacheFile@4"], 1, self.delete_cache_file)

    def upload(self, service, url, response, size, headers, header_size, data, data_size,
               timeout, event, task):
        assert headers == 0 and header_size == 0 and timeout == 180000
        self.response = response
        self.seen["sent"] = (service, self.text(url), self.read(data, data_size), self.word(size))
        self.write(task, struct.pack("<I", 0x1234))
        return 0

    def request(self, result, out):
        assert (self.word(out) != 0) == ("sent" in self.seen)
        self.task = self.word(out)
        return result, self.seen.pop("sent", None)

    def finish(self, reply):
        self.write(self.response, reply)


ADDRESSES = {  # console address, our symbol
    "create": (0x46761, "_CreateOwnerAccount@16"),
    "drop": (0x458D3, "_DropSubscriptions@8"),
    "troubleshoot": (0x45A50, "_TroubleshootAccount@12"),
    "status": (0x457E1, "_SetUserAccountStatus@20"),
    "settings": (0x4547E, "_SetUserSettings@16"),
}


def start(program, name, *arguments):
    """One request: (what it returned, what it would upload)."""
    out = ARGS + 0xF000
    program.write(out, struct.pack("<I", 0xBAD))
    address, symbol = ADDRESSES[name]
    if isinstance(program, Console):
        result = program.call(address, *arguments, out, this=program.xo)
    else:
        result = program.call(program.symbols[symbol], *arguments, out)
    return program.request(result, out)


def results(program, name, out):
    console, symbol = {"create": (0x44CEF, "_CreateOwnerAccountResults@8"),
                       "troubleshoot": (0x45B3F, "_TroubleshootAccountResults@8")}[name]
    if isinstance(program, Console):
        return program.call(console, program.task, out, this=program.xo)
    return program.call(program.symbols[symbol], program.task, out)


def wide(text, size):
    return text.encode("utf-16-le")[:size - 2].ljust(size, b"\0")


def account_and_form(rng):
    """The owner account and the payment form, with random text in every field."""
    def words(limit):
        alphabet = "abcXYZ 019.-é€Ж漢"
        length = rng.choice((0, 1, rng.randrange(limit)))
        return "".join(rng.choice(alphabet) for _ in range(length))

    account = bytearray(rng.randbytes(0x40))
    account[:0x20] = wide(words(15), 0x20)
    account[0x20] = rng.choice((0, 1))
    form = bytearray(rng.randbytes(0xA00))
    fields = (0x000, 0x080, 0x100, 0x200, 0x300, 0x400, 0x480, 0x502, 0x522, 0x53A, 0x552,
              0x56A, 0x5EC, 0x624, 0x726, 0x7A6, 0x826, 0x8A6)
    for offset in fields:
        form[offset:offset + 24] = wide(words(11), 24)
    return bytes(account), bytes(form)


def users(rng, empty=()):
    out = bytearray(rng.randbytes(4 * 0x70))
    for index in empty:
        out[index * 0x70:index * 0x70 + 8] = bytes(8)
    return bytes(out)


def main():
    programs = (Console(), Ours())
    failures = []
    cases = 0

    def compare(label, run):
        nonlocal cases
        cases += 1
        got = []
        for program in programs:
            program.reset()
            got.append(run(program))
        if got[0] != got[1]:
            failures.append(f"{label}: console {got[0]!r:.300} / ours {got[1]!r:.300}")
        return got[0]

    rng = random.Random(1)
    for i in range(25):
        account, form = account_and_form(rng)
        # A failed save is the task's failure on the console, the results' here.
        save = 0x80004005 if i == 24 else 0

        def create(program):
            program.write(ARGS, account)
            program.write(ARGS + 0x100, form)
            program.seen["save_result"] = save - (1 << 32) if save else 0
            first = start(program, "create", ARGS, ARGS + 0x100, 0x77)
            program.finish(REPLY)
            out = ARGS + 0x2000
            if isinstance(program, Console):
                finished = program.call(0x46217, program.task, this=program.xo)
                if save:
                    return first, finished, program.seen["saved"], None
                got = results(program, "create", out)
            else:
                got = results(program, "create", out)
                finished = got
            return first, finished, program.seen["saved"], None if save else (got, program.read(out, 0x70))

        sent = compare(f"create {i}", create)[0][1]
        assert sent and sent[1] == "/xuacs/createowneracct.ashx" and len(sent[2]) >= 0x22 + 38

    for failure in (-0x7FEAFFF0,):
        def no_machine(program):
            program.machine_result = failure
            program.write(ARGS, bytes(0x40))
            program.write(ARGS + 0x100, bytes(0xA00))
            return start(program, "create", ARGS, ARGS + 0x100, 0x77)

        compare("create without a machine id", no_machine)

    def drop(program):
        return start(program, "drop", 0x77)

    assert compare("drop", drop)[1][1] == "/xuacs/clearsubscriptions.ashx"

    status = rng.randbytes(0x20)
    for situation in ("fine", "no users", "empty user", "no key"):
        people = users(rng, empty=(2,) if situation == "empty user" else ())

        def prepare(program):
            program.write(USERS, people)
            program.users = situation != "no users"
            program.credential = 0 if situation == "no key" else 1

        def troubleshoot(program):
            prepare(program)
            first = start(program, "troubleshoot", 2, 0x77)
            if first[1] is None:
                return first
            program.finish(REPLY[:0x220])
            out = ARGS + 0x2000
            return first, results(program, "troubleshoot", out), program.read(out, 0x40)

        def set_status(program):
            prepare(program)
            program.write(ARGS, status)
            return start(program, "status", 2, ARGS, 1, 0x77)

        def set_settings(program):
            prepare(program)
            program.seen.pop("cleared", None)
            sent = start(program, "settings", 2, 0xA5C3F00F, 0x77)
            return sent, program.read(USERS, 0x1C0), program.seen.pop("cleared", False)

        compare(f"troubleshoot, {situation}", troubleshoot)
        compare(f"account status, {situation}", set_status)
        compare(f"settings, {situation}", set_settings)

    def failed_troubleshoot(program):
        program.write(USERS, users(random.Random(2)))
        program.task_result = 0x80004005
        first = start(program, "troubleshoot", 0, 0x77)
        program.finish(REPLY[:0x220])
        out = ARGS + 0x2000
        return first, results(program, "troubleshoot", out), program.read(out, 0x40)

    compare("troubleshoot that failed", failed_troubleshoot)

    for line in failures:
        print("FAIL:", line)
    print(f"{'FAIL' if failures else 'OK'}: {cases} requests compared, {len(failures)} differ")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
