"""Call the storage methods the launcher never does, on both builds, and compare.

They are reached only through the drives' virtual tables, so no button press
runs them. Each is called through the table, in xemu, on the relink with src/
(xshell_rxdk) and on the one without (xshell_5849), and what they return, the
files they write and the list of saved games they read must be the same, apart
from two of the console's bugs that src/ fixes and this checks. xemu's disk is a
snapshot, so nothing is really changed.

Usage: python tools/test_storage.py <work dir>
"""
import re
import struct
import sys
from pathlib import Path

import xemu_input
import xemu_launch
import xemu_state
import xemu_trace

ROOT = Path(__file__).resolve().parent.parent
HARD_DISK, MEMORY_UNITS = 0x1C5D28, 0x1C5DA0  # in the console's binary
UNMAPPED = 0x10000  # the XBE header: a return address that is never run
USER = b"\\Device\\Harddisk0\\partition1\\udata"
FOLDERS = ("deadbee0", "deadbee1", "deadbee2")
# Their slots in a drive's virtual table.
SLOT = dict(destroy=0, copy_images=2, write_meta=3, create_title=4, create_save=5,
            copy_tree=8, clear_start=9, delete_tree=10, delete_drive=11, file_size=12,
            drive=15, set_drive=16, map=23, unmap=24, copy_name=25, name=26,
            read_saves=27, mount_id=29, mount_wide=30)


class Console:
    """Calls into a console stopped at a controller poll."""

    def __init__(self, gdb, xbe):
        self.gdb, self.xbe = gdb, xbe
        map_file = xbe.with_suffix(".map")
        self.symbols = xemu_trace.relocated(xemu_trace.symbols(map_file), map_file, xbe)
        self.saved = gdb.ask("g")
        self.stack = gdb.registers()["esp"]
        self.free = self.stack - 0x3000  # scratch for arguments
        self.texts = {}
        self.buffer, self.length = self.put(bytes(0x600)), self.put(bytes(4))
        gdb.ask(f"Z0,{UNMAPPED:x},1")

    def write(self, address, data):
        for at in range(0, len(data), 0x400):
            part = data[at:at + 0x400]
            assert self.gdb.ask(f"M{address + at:x},{len(part):x}:{part.hex()}") == "OK"

    def read(self, address, size):
        out = b""
        for at in range(0, size, 0x400):
            out += bytes.fromhex(self.gdb.ask(f"m{address + at:x},{min(0x400, size - at):x}"))
        return out

    def word(self, address):
        return struct.unpack("<I", self.read(address, 4))[0]

    def put(self, data):
        """Copy `data` into scratch memory and give its address."""
        at = self.free
        self.write(at, data)
        self.free += (len(data) + 15) & ~15
        assert self.free < self.stack - 0x100
        return at

    def text(self, value):
        data = value + b"\0" if isinstance(value, bytes) else (value + "\0").encode("utf-16-le")
        if data not in self.texts:
            self.texts[data] = self.put(data)
        return self.texts[data]

    def string(self, address, wide=False):
        if not address:
            return None
        # A step at a time and never over a page's end: the next page may not
        # be there.
        width, data = 2 if wide else 1, b""
        while True:
            data += self.read(address + len(data), min(0x40, 0x1000 - (address + len(data)) % 0x1000))
            for end in range(0, len(data) - width + 1, width):
                if data[end:end + width] == bytes(width):
                    return data[:end].decode("utf-16-le" if wide else "latin-1", "replace")
            assert len(data) < 0x1000, f"no end to the string at {address:08x}"

    def call(self, function, args=(), this=0):
        """stdcall or thiscall: the function pops its arguments."""
        esp = self.stack - 0x3400
        self.write(esp, struct.pack(f"<{len(args) + 1}I", UNMAPPED, *[a & 0xFFFFFFFF for a in args]))
        registers = bytearray.fromhex(self.saved)
        struct.pack_into("<I", registers, 4, this)    # ecx
        struct.pack_into("<I", registers, 16, esp)    # esp
        struct.pack_into("<I", registers, 32, function)  # eip
        assert self.gdb.ask("G" + registers.hex()) == "OK"
        self.gdb.send("c")
        self.gdb.receive(120)
        after = self.gdb.registers()
        if after["eip"] != UNMAPPED:
            raise SystemExit(f"{self.xbe.name}: stopped at {after['eip']:08x} calling {function:08x}")
        assert self.gdb.ask("G" + self.saved) == "OK"
        return after["eax"]

    def method(self, drive, name, *args):
        return self.call(self.word(self.word(drive) + 4 * SLOT[name]), args, drive)

    def contents(self, path):
        """The file at `path`, or None."""
        handle = self.call(self.symbols["_CreateFileA@28"],
                           (self.text(path.encode()), 0x80000000, 1, 0, 3, 0x80, 0))
        if handle == 0xFFFFFFFF:
            return None
        data = b""
        while True:
            self.call(self.symbols["_ReadFile@20"], (handle, self.buffer, 0x600, self.length, 0))
            length = self.word(self.length)
            if not length:
                break
            data += self.read(self.buffer, length)
        self.call(self.symbols["_CloseHandle@4"], (handle,))
        return data


def title_files(console, directory):
    meta = console.contents(directory + "\\titlemeta.xbx")
    if meta is not None:
        # Made-up names end in two random characters.
        meta = re.sub(r"(Test Game )..", r"\1??", meta.decode("utf-16-le"))
    images = [console.contents(f"{directory}\\{name}.xbx") for name in ("titleimage", "saveimage")]
    return meta, [None if image is None else (len(image), hash(image)) for image in images]


def saved_games(console, drive):
    """The list ReadSaves leaves in the drive, as values."""
    def items(list_at):
        count, node = console.word(list_at), console.word(list_at + 4)
        out = []
        while node:
            item, node = console.word(node), console.word(node + 4)
            out.append(item)
        assert len(out) == count
        return out

    out = []
    for title in items(drive + 0x0C):
        saves = [(console.string(console.word(save), wide=True),
                  console.string(console.word(save + 8)),
                  console.string(console.word(save + 12)),
                  struct.unpack("<8H", console.read(save + 16, 16))) for save in items(title)]
        out.append((console.string(console.word(title + 0x1C), wide=True),
                    console.string(console.word(title + 0x24)),
                    console.string(console.word(title + 0x28)), saves))
    return sorted(out, key=repr)


def scenario(console, disk, unit, seen):
    def note(key, value):
        seen[key] = value

    call = lambda name, *args: console.method(disk, name, *args)
    signed = lambda value: value - (1 << 32) if value >> 31 else value
    text = console.text

    note("name", console.string(call("name"), wide=True))
    buffer = console.put(b"\xee" * 0x80)
    note("copy name", (signed(call("copy_name", buffer, 0x40)), console.read(buffer, 0x80)))
    note("drive", call("drive") & 0xFF)
    call("set_drive", ord("T"))
    note("drive after set", call("drive") & 0xFF)
    call("set_drive", ord("V"))

    # A title with a given name, one with made-up names, one in one language.
    note("create title", signed(call("create_title", ord("V"), text(FOLDERS[0].encode()),
                                     text("Port Test"), 1)))
    note("title files", title_files(console, "V:\\" + FOLDERS[0]))
    note("create title again", signed(call("create_title", ord("V"), text(FOLDERS[0].encode()),
                                           text("Port Test"), 1)))
    folder = text(b"V:\\" + FOLDERS[0].encode())
    for label, args in {"untagged": (text("Plain"), 0, 0, 0),
                        "made up, tagged": (0, 0, text("[JA]"), 1),
                        "made up": (0, 0, 0, 0),
                        "one language": (text("Solo"), text("[DE]"), 0, 1),
                        "one, made up": (0, text("[FR]"), 0, 0)}.items():
        note("meta " + label, (signed(call("write_meta", folder, *args)),
                               title_files(console, "V:\\" + FOLDERS[0])[0]))
    call("write_meta", folder, text("Port Test"), 0, 0, 0)

    note("mount wide", signed(call("mount_wide", text(FOLDERS[0]))))
    path = console.put(bytes(0x110))
    when = console.put(struct.pack("<8H", 2003, 4, 1, 5, 6, 7, 8, 0))
    empty, image = text(b""), text(b"d:\\data\\titleimage.xbx")
    for label, args in {"slot one": (text("Slot One"), path, 0x104, when, empty, 0),
                        "given image": (text("Slot Two"), path, 0x104, 0, image, 1),
                        "no path": (text("Slot Three"), 0, 0, when, 0, 0)}.items():
        console.write(path, bytes(0x110))
        note("save " + label, (signed(call("create_save", *args)), console.string(path)))
        note("drive after " + label, call("drive") & 0xFF)
        written = console.string(path)
        if written:
            note("save files " + label, [console.contents(written.rstrip("\\") + "\\" + name) is not None
                                         for name in ("saveimage.xbx", "savemeta.xbx")])
    note("save with no name", signed(call("create_save", 0, 0, 0, 0, 0, 0)))

    call("copy_images", folder, 0, 1)
    note("copy images", title_files(console, "V:\\" + FOLDERS[0])[1])
    call("copy_tree", folder, text(b"V:\\" + FOLDERS[1].encode()))
    note("copied tree", title_files(console, "V:\\" + FOLDERS[1]))

    note("mount id", signed(call("mount_id", int(FOLDERS[2], 16))))
    note("mount null", signed(call("mount_wide", 0)))

    # The console looks for a title's saves in the drive's root even after
    # mounting the title, so on the hard disk it lists only a save made there,
    # and none of the three made above. CStorage's own create_save, which a
    # memory unit uses, makes one in the root.
    plain = console.word(console.word(unit) + 4 * SLOT["create_save"])
    console.write(path, bytes(0x110))
    note("save in root", (signed(console.call(plain, (text("Root Save"), path, 0x104, when,
                                                      empty, 0), disk)), console.string(path)))
    for attempt in ("saves", "saves again"):
        call("read_saves")
        note(attempt, saved_games(console, disk))
    note("saves listed", sum(len(saves) for *_, saves in seen["saves"]))

    # Empty a copy through a letter of its own.
    note("map", call("map", ord("Q"), text(USER + b"\\" + FOLDERS[1].encode())))
    note("delete drive", call("delete_drive", ord("Q")) != 0)
    note("after delete drive", title_files(console, "V:\\" + FOLDERS[1]))
    call("unmap", ord("Q"))

    def device(name):
        return console.put(struct.pack("<HHI", len(name), len(name) + 1, text(name)))

    note("clear start", call("clear_start", device(b"\\Device\\Harddisk0\\Partition5")) != 0)
    note("clear nothing", call("clear_start", device(b"\\Device\\Nothing")) != 0)

    # Last, as they take the drives apart.
    for label, drive in (("memory unit", unit), ("hard disk", disk)):
        console.method(drive, "destroy", 0)
        note("destroyed " + label, (console.word(drive + 4), console.word(drive + 0x0C),
                                    console.word(drive + 0x10)))
    note("volume name", console.word(unit + 0x50))


def run(xbe, work):
    seen = {}

    class Pad(xemu_input.Pad):
        def finish(self):
            self.gdb.ask(f"z0,{self.poll:x},1")
            # Stop on the way into a poll, on the launcher's own thread.
            self.gdb.ask(f"Z0,{self.poll:x},1")
            self.gdb.send("c")
            self.gdb.receive(60)
            self.gdb.ask(f"z0,{self.poll:x},1")
            console = Console(self.gdb, xbe)
            scenario(console, xemu_state.address(xbe, HARD_DISK),
                     xemu_state.address(xbe, MEMORY_UNITS), seen)

    original = xemu_input.Pad
    xemu_input.Pad = Pad
    try:
        xemu_input.main(str(xbe), "storage_" + xbe.stem, work, "wait:200")
    finally:
        xemu_input.Pad = original
    return seen


MADE = ("Slot One", "Slot Two", "Slot Three")  # saved in a title's folder
STAMPED = ("save slot one", "save in root")    # return a path, and set its time
FIXED = STAMPED + ("saves", "saves again", "saves listed")


def check_fixes(new, old):
    """What src/ does differently from the console, and only that."""
    wrong = []
    for key in STAMPED:
        result, path = old[key]
        if path.endswith("\\") or new[key] != (result, path + "\\"):
            wrong.append(f"{key}: the path does not just gain its backslash")
    for key in ("saves", "saves again"):
        ours = {save[0]: (title[2], save) for title in new[key] for save in title[3]}
        theirs = {save[0] for title in old[key] for save in title[3]}
        for name in MADE:
            if name in theirs:
                wrong.append(f"{key}: the console lists {name}, so there was no bug")
            if name not in ours:
                wrong.append(f"{key}: {name} is not listed")
                continue
            folder, (_, leaf, directory, _) = ours[name]
            if directory != folder + "\\" + leaf or not folder.startswith("V:\\"):
                wrong.append(f"{key}: {name} is at {directory}, not in {folder}")
    return wrong


def main(work):
    new, old = (run(ROOT / "analysis" / f"{build}.xbe", work) for build in xemu_launch.BUILDS)
    if not new or new.keys() != old.keys():
        raise SystemExit("FAIL: a build did not finish")
    if not old["saves listed"]:
        raise SystemExit("FAIL: no saved game was listed, so reading one was not checked")
    wrong = check_fixes(new, old)
    for line in wrong:
        print("WRONG", line)
    differ = [key for key in old if key not in FIXED and new[key] != old[key]]
    for key in old:
        print(f"{'DIFFERS ' if key in differ else ''}{key}: {str(new[key])[:150]}")
        if key in differ:
            print(f"   console: {str(old[key])[:150]}")
    failed = differ or wrong
    print(f"{'FAIL' if failed else 'OK'}: {len(old)} results compared, {len(differ)} differ, "
          f"{len(wrong)} fixes not seen")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
