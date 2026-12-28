"""Name XShell's functions by matching code bytes against XDK 5849 libraries,
then check which of those names the RXDK libraries export.

Usage: python match_symbols.py <xdk xbox lib dir> <rxdk lib dir>
Reads analysis/xshell.exe and analysis/functions.tsv; writes analysis/symbols.tsv.
Relocated bytes are ignored when comparing.
"""
import collections
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x10000
LIBS = ("libcmt libcpmt xapilib d3d8 d3dx8 dsound xgraphics xonline xonlinen "
        "xnet xnetn xnets xboxkrnl xkbd xmv dmusic uix").split()
MIN_FIXED = 12  # fewer fixed bytes than this is too weak to trust on its own


def members(data):
    """Yield (name, body) for each member of a COFF archive."""
    pos = 8
    longnames = b""
    while pos + 60 <= len(data):
        name = data[pos:pos + 16].rstrip()
        size = int(data[pos + 48:pos + 58])
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == b"//":
            longnames = body
        elif name.startswith(b"/") and name[1:].isdigit():
            start = int(name[1:])
            yield longnames[start:].split(b"\0")[0], body
        else:
            yield name, body


def public_symbols(path):
    """Names listed in the archive's first linker member."""
    for name, body in members(path.read_bytes()):
        if name == b"/":
            count = struct.unpack_from(">I", body)[0]
            names = body[4 + 4 * count:].split(b"\0")[:count]
            return {n.decode("latin1") for n in names}
    return set()


def signatures(obj):
    """Yield (name, code, mask_offsets, refs) for each function in a COFF object."""
    if len(obj) < 20 or struct.unpack_from("<H", obj)[0] != 0x14C:
        return
    _, nsec, _, symptr, nsym, optsize, _ = struct.unpack_from("<HHIIIHH", obj)
    strtab = symptr + 18 * nsym

    def symname(off):
        raw = obj[off:off + 8]
        if raw[:4] == b"\0\0\0\0":
            start = strtab + struct.unpack_from("<I", raw, 4)[0]
            return obj[start:obj.index(b"\0", start)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")

    names, funcs = {}, collections.defaultdict(list)
    i = 0
    while i < nsym:
        off = symptr + 18 * i
        value, section, kind, cls, naux = struct.unpack_from("<IhHBB", obj, off + 8)
        names[i] = symname(off)
        if section > 0 and kind == 0x20 and cls in (2, 3):
            funcs[section].append((value, names[i]))
        i += 1 + naux

    for number, entries in funcs.items():
        head = 20 + optsize + 40 * (number - 1)
        rawsize, rawptr, relptr, _, nrel, _, chars = struct.unpack_from("<IIIIHHI", obj, head + 16)
        if not chars & 0x20 or not rawptr:
            continue
        relocs = [struct.unpack_from("<IIH", obj, relptr + 10 * r) for r in range(nrel)]
        entries.sort()
        for n, (start, name) in enumerate(entries):
            end = entries[n + 1][0] if n + 1 < len(entries) else rawsize
            code = obj[rawptr + start:rawptr + end].rstrip(b"\xcc\x90")
            mask, refs, data = set(), [], []
            for where, index, kind in relocs:
                at = where - start
                if 0 <= at < len(code):
                    mask.update(range(at, at + (2 if kind == 0xA else 4)))
                    if kind == 0x14:
                        refs.append((at, names.get(index, "")))
                    elif kind == 6:
                        data.append((at, names.get(index, "")))
            if code:
                yield name, code, frozenset(mask), tuple(refs), tuple(data)


def main(xdk_dir, rxdk_dir):
    image = (ROOT / "analysis" / "xshell.exe").read_bytes()
    funcs = {}
    for line in (ROOT / "analysis" / "functions.tsv").read_text(encoding="utf-8").splitlines():
        addr, size, section, _, callees = line.split("\t")
        funcs[int(addr, 16)] = (int(size), section, [int(c, 16) for c in callees.split(",") if c and ":" not in c])

    by_prefix, by_first = collections.defaultdict(list), collections.defaultdict(list)
    seen = set()
    for lib in LIBS:
        path = Path(xdk_dir) / f"{lib}.lib"
        if not path.exists():
            continue
        for _, body in members(path.read_bytes()):
            for name, code, mask, refs, _ in signatures(body):
                key = (name, code, mask)
                if key in seen or 0 in mask:
                    continue
                seen.add(key)
                sig = (name, code, mask, refs, lib)
                if len(code) >= 4 and not mask & {0, 1, 2, 3}:
                    by_prefix[code[:4]].append(sig)
                else:
                    by_first[code[0]].append(sig)

    candidates = {}
    for addr in funcs:
        at = addr - BASE
        if not 0 <= at < len(image):
            continue
        found = {}
        for name, code, mask, refs, lib in by_prefix.get(image[at:at + 4], []) + by_first.get(image[at], []):
            there = image[at:at + len(code)]
            if len(there) == len(code) and all(a == b for i, (a, b) in enumerate(zip(code, there)) if i not in mask):
                fixed = len(code) - len(mask)
                if name not in found or fixed > found[name][0]:
                    found[name] = (fixed, refs, lib)
        if found:
            candidates[addr] = found

    # Narrow ties: drop candidates whose relative calls point at a differently named function.
    known = {}
    for _ in range(4):
        for addr, found in candidates.items():
            agreeing = {}
            for name, (fixed, refs, lib) in found.items():
                score = 0
                for off, ref in refs:
                    rel = struct.unpack_from("<i", image, addr - BASE + off)[0]
                    target = addr + off + 4 + rel
                    if target in known:
                        if known[target] != ref:
                            break
                        score += 1
                else:
                    agreeing[name] = (score, fixed, lib)
            if not agreeing:
                continue
            best = max(v[:2] for v in agreeing.values())
            winners = [n for n, v in agreeing.items() if v[:2] == best]
            if len(winners) == 1 and (best[1] >= MIN_FIXED or best[0]):
                known[addr] = winners[0]

    boundary = sorted({c for _, section, callees in funcs.values() if section == ".text"
                       for c in callees if c in funcs and funcs[c][1] != ".text"})

    rxdk = {}
    libs = {p.name: p for p in Path(rxdk_dir).glob("*.lib")}
    for file_name, path in sorted(libs.items()):
        # Skip debug builds: "libfood.lib" where "libfoo.lib" also exists.
        if file_name.endswith("d.lib") and file_name[:-5] + ".lib" in libs:
            continue
        for name in public_symbols(path):
            rxdk.setdefault(name, path.name)

    with open(ROOT / "analysis" / "symbols.tsv", "w", encoding="utf-8") as out:
        out.write("address\tsection\tsize\tstatus\tname\trxdk_lib\tcalled_by_text\n")
        for addr, (size, section, _) in sorted(funcs.items()):
            if addr in known:
                status, name = "named", known[addr]
            elif addr in candidates:
                status, name = "ambiguous", "|".join(sorted(candidates[addr])[:6])
            else:
                status, name = "unmatched", ""
            out.write(f"{addr:08x}\t{section}\t{size}\t{status}\t{name}\t{rxdk.get(name, '')}\t{int(addr in boundary)}\n")

    def report(title, addrs):
        named = [a for a in addrs if a in known]
        have = [a for a in named if known[a] in rxdk]
        ambiguous = sum(a in candidates and a not in known for a in addrs)
        print(f"{title}: {len(addrs)} functions, {len(named)} named, {ambiguous} ambiguous, "
              f"{len(addrs) - len(named) - ambiguous} unmatched; RXDK exports {len(have)} of the named")

    report("Library functions called from .text", boundary)
    text = [a for a, v in funcs.items() if v[1] == ".text"]
    report(".text", text)
    report("Library sections", [a for a, v in funcs.items() if v[1] != ".text"])
    missing = [known[a] for a in boundary if a in known and known[a] not in rxdk]
    print("\nNamed boundary functions RXDK does not export:", len(missing))
    for name in missing:
        print("  ", name)


if __name__ == "__main__":
    main(*sys.argv[1:3])
