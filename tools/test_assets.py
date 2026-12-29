"""Check that every asset XShell opens is where it opens it.

Usage: python tools/test_assets.py

Needs no emulator. B: is the skin's folder, XShell/Default, so every path on it
that src/ or the skin's xlaunch.strings names must be a file in that folder. No
asset may be named on another drive. Every picture is a PNG: none is shipped or
named in another format. If there is a build, its layout is checked too.
"""
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKINS = ROOT / "assets" / "XShell"
BUILT = ROOT / "out" / "Release" / "Build" / "XShell"
ASSET = re.compile(r"\.(strings|ttf|xtf|bmp|dds|tga|png|jpg|wav|wma|xbx|xpr|xbg)$", re.I)
NOT_PNG = re.compile(r"\.(bmp|dib|dds|tga|jpg|jpeg|gif|ppm)$", re.I)
PATH = re.compile(r"^[a-z]:\\", re.I)
# Named by the code, but never been among the assets: the image copied into a
# new saved game by CopyImagesBody.
NEVER_SHIPPED = {r"data\defsave.xbx"}
FAILED = []


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def source_paths():
    """Every drive path in a string literal in src/, and the file it is in."""
    for source in sorted((ROOT / "src").glob("*.[ch]*")):
        for literal in re.findall(r'"((?:[^"\\\n]|\\.)*)"', source.read_text("utf-8")):
            path = literal.replace("\\\\", "\\")
            if PATH.match(path):
                yield path, source.name


def string_paths(strings):
    """Every drive path in any language of xlaunch.strings."""
    data = strings.read_bytes()
    found = set()
    for i in range(struct.unpack_from("<I", data, 4)[0]):
        offset, size = struct.unpack_from("<II", data, 8 + 88 * i + 80)
        table = data[offset:offset + size]
        for n in range(struct.unpack_from("<I", table)[0]):
            start = end = struct.unpack_from("<I", table, 8 + 8 * n)[0]
            while table[end:end + 2] != b"\0\0":
                end += 2
            text = table[start:end].decode("utf-16-le")
            if PATH.match(text):
                found.add(text)
    return found


def has(folder, relative):
    return folder.joinpath(*relative.split("\\")).is_file()


def check_skin(skin):
    name = skin.name
    strings = skin / "media" / "xlaunch.strings"
    check(f"{name}: media\\xlaunch.strings", strings.is_file())
    if not strings.is_file():
        return
    named = [(path, "xlaunch.strings") for path in sorted(string_paths(strings))]
    named += list(source_paths())
    unwanted = [p.name for p in skin.rglob("*") if NOT_PNG.search(p.name)]
    check(f"{name}: no picture is shipped in another format than PNG", not unwanted,
          ", ".join(unwanted))
    unwanted = [f"{path} in {where}" for path, where in named if NOT_PNG.search(path)]
    check(f"{name}: no picture is named in another format than PNG", not unwanted,
          "; ".join(unwanted))
    broken = [p.name for p in skin.rglob("*.png")
              if p.read_bytes()[:8] != b"\x89PNG\r\n\x1a\n"]
    check(f"{name}: every .png is a PNG", not broken, ", ".join(broken))
    missing, elsewhere, count = [], [], 0
    for path, where in named:
        if not ASSET.search(path):
            continue
        if path[0].lower() != "b":
            elsewhere.append(f"{path} in {where}")
            continue
        count += 1
        if path[3:].lower() not in NEVER_SHIPPED and not has(skin, path[3:]):
            missing.append(f"{path} in {where}")
    check(f"{name}: all {count} asset paths are in the skin", count and not missing,
          "; ".join(missing))
    check(f"{name}: no asset is opened from another drive", not elsewhere, "; ".join(elsewhere))


def main():
    check("there is a Default skin", (SKINS / "Default").is_dir())
    for skin in sorted(p for p in SKINS.glob("*") if p.is_dir()):
        check_skin(skin)

    project = json.loads((ROOT / "rxdk.project.json").read_text("utf-8"))
    check("the build lays out the skins", "XShell=assets/XShell" in project["deployPaths"])
    if BUILT.is_dir():
        files = [p.relative_to(SKINS) for p in SKINS.rglob("*") if p.is_file()]
        absent = [str(p) for p in files
                  if not (BUILT / "XShell" / p).is_file()
                  or (BUILT / "XShell" / p).stat().st_size != (SKINS / p).stat().st_size]
        check("the build has every skin file under XShell\\", not absent, ", ".join(absent))
        stale = [p.name for p in BUILT.rglob("*") if NOT_PNG.search(p.name)]
        check("the build holds no picture in another format", not stale, ", ".join(stale))
    print(f"{len(FAILED)} failed" if FAILED else "all passed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main())
