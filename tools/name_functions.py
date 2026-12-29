"""Give XShell's functions readable names from evidence in the binary.

Usage: python name_functions.py <xdk xbox lib dir>
Writes analysis/app_names.tsv: address, name, the evidence for it. A function
with no evidence keeps its address. Names are descriptions of what the code
does, not Microsoft's names, and are a starting point for reading it.

Evidence, strongest first: a matched symbol; the text the function refers to;
the named library and kernel functions it calls; then the names of the
application functions it calls.
"""
import collections
import re
import sys
from pathlib import Path

import delink
from gaps import app, thunk

BORING = re.compile(r"^(\?\?[23_]|__EH|__SEH|__chkstk|___security|_memset|_memcpy|_memmove|_strlen|_wcslen|"
                    r"\?\?0|\?\?1|_free|_malloc|_HeapAlloc|_HeapFree|_LocalAlloc|_LocalFree|"
                    r"_XMemAlloc|_XMemFree|_GetLastError|_XapiSetLastNTError|_RtlEnter|_RtlLeave|_RtlInitializeCritical|"
                    r"___RTDynamicCast|__imp__Rtl\w*CriticalSection|_EnterCriticalSection|_LeaveCriticalSection)")


def plain(symbol):
    """CreateFile from _CreateFileA@28, SetState from ?SetState@CFoo@@..."""
    symbol = symbol.removeprefix("__imp_")
    if symbol.startswith("?"):
        parts = symbol.lstrip("?").split("@")
        return "_".join(p for p in reversed(parts[:2]) if p and p[0] not in "?$")
    return symbol.lstrip("_@").split("@")[0]


def text_at(va):
    """The ASCII or UTF-16 string at an address, if there is one."""
    data = delink.image[va - delink.BASE:va - delink.BASE + 200]
    wide = re.match(rb"(?:[\x20-\x7e]\x00){3,}", data)
    if wide:
        return wide.group().decode("utf-16le")
    narrow = re.match(rb"[\x20-\x7e]{4,}(?=\x00)", data)
    return narrow.group().decode() if narrow else None


# Library functions whose names RXDK spells differently, or that byte matching
# could not tell apart (each settled from what the code calls or writes). Left
# on the carried copy they would run old code against RXDK's library state.
RXDK_NAMES = {
    0x8728F: "_CloseHandle@4", 0x872D3: "_ReadFile@20", 0x873C0: "_WriteFile@20",
    0x88356: "_GetTickCount@0", 0x8B0BA: "_XGetAVPack@0", 0x8A4B5: "_SetEvent@4",
    0x8B36D: "_XMemAlloc@8", 0x8B40D: "_XMemFree@8", 0x8CF3F: "_LocalAlloc@8",
    0x881C3: "_XboxTimeZoneNameToWstr", 0x887DB: "_XapipGetTimeZoneBias",
    0x8898B: "_XapiSetLastNTError", 0xAABB0: "_InterlockedExchange@8",
    0x91980: "_memmove", 0xABEB0: "_memmove",
    0x93137: "__wtof",
    0xFCB60: "_D3DDevice_Swap@4", 0xFC0A0: "_D3DResource_AddRef@4",
    0x1063A0: "_D3DDevice_AddRef@0", 0x10A730: "_D3DDevice_SetTransform@8",
    0x101EB0: "_D3DDevice_SetRenderState_OcclusionCullEnable@4",
    0x101F20: "_D3DDevice_SetRenderState_StencilCullEnable@4",
    0x101F90: "_D3DDevice_SetRenderState_RopZCmpAlwaysRead@4",
    0x101FB0: "_D3DDevice_SetRenderState_RopZRead@4",
    0x101FD0: "_D3DDevice_SetRenderState_DoNotCullUncompressed@4",
    0x1044B0: "_Direct3DCreate8@4",
    0x12AF3A: "_D3DDevice_CreateTexture@28", 0x12AFEC: "_D3DTexture_GetSurfaceLevel@12",
    0x199990: "_MU_CloseDeviceObject", 0x1999FD: "_MU_CreateDeviceObject",
    # Too short to match by its bytes. The console's copy asks a network stack
    # that nothing starts, so the launcher never learned the game's address.
    0xDFB0B: "_XNetGetTitleXnAddr@4",
}


def slug(text):
    text = re.sub(r"^XSHELL_", "", text)  # localised string keys: keep the key
    words = re.findall(r"[A-Za-z]{2,}", re.sub(r"%[-0-9.]*(?:I64)?[lhw]?[a-zA-Z]", " ", text))
    return "".join(w[:1].upper() + w[1:] for w in
                   (w.capitalize() if w.isupper() else w for w in words[:6]))[:44]


def main(xdk_dir):
    analysis = delink.A
    imports = delink.kernel_imports(Path(xdk_dir))
    symbols = {}
    for line in (analysis / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        addr, _, _, status, name, _, _ = line.split("\t")
        if status == "named":
            symbols[int(addr, 16)] = name
    overrides = dict(RXDK_NAMES)
    functions = sorted(int(line.split("\t")[0], 16) for line in
                       (analysis / "functions.tsv").read_text(encoding="utf-8").splitlines())
    ours = [f for f in functions if app(f) and not delink.THUNKS.start <= f < delink.THUNKS.stop]

    strings = collections.defaultdict(list)
    library = collections.defaultdict(list)
    internal = collections.defaultdict(list)
    bounds = dict(zip(functions, functions[1:]))
    owner = None
    index = 0
    for line in sorted((analysis / "refs.tsv").read_text(encoding="utf-8").splitlines()):
        addr, _, targets = line.split("\t")
        addr = int(addr, 16)
        while index < len(functions) and functions[index] <= addr:
            owner, index = functions[index], index + 1
        if owner is None or not app(owner) or addr >= bounds.get(owner, 1 << 32):
            continue
        for target in (int(t, 16) for t in targets.split(",") if t and ":" not in t):
            target = thunk(target)
            if not delink.BASE <= target < delink.BASE + len(delink.image):
                continue
            callee = imports.get(target) or overrides.get(target) or symbols.get(target)
            if callee and (target in imports or not app(target)):
                if not BORING.match(callee):
                    library[owner].append(plain(callee))
            elif target in bounds and app(target):
                internal[owner].append(target)
            elif text := text_at(target):
                if slug(text):
                    strings[owner].append(text)

    # How many functions use each string or call: rarer says more.
    spread = collections.Counter(t for f in ours for t in set(strings[f]))
    calls = collections.Counter(c for f in ours for c in set(library[f]))

    names = {}
    for f in ours:
        if f in symbols:
            names[f] = (plain(symbols[f]), "matched symbol")
        elif strings[f]:
            best = min(strings[f], key=lambda t: (spread[t], -len(slug(t))))
            names[f] = ("Text_" + slug(best), f"refers to {best[:60]!r}")
        elif library[f]:
            found = sorted(dict.fromkeys(library[f]), key=lambda c: calls[c])[:2]
            names[f] = ("Calls_" + "_".join(found)[:48], "calls " + ", ".join(sorted(set(library[f]))[:6]))
    # Wrappers: a function whose only named callee is one application function.
    for _ in range(2):
        for f in ours:
            targets = [t for t in dict.fromkeys(internal[f]) if t in names and t != f]
            if f not in names and len(targets) == 1:
                base = names[targets[0]][0].removeprefix("Via_")
                names[f] = ("Via_" + base, f"its one named callee is at {targets[0]:08x}")

    lines = []
    for f in ours:
        name, why = names.get(f, ("", ""))
        if name:
            # The address keeps names unique and traceable to the binary.
            lines.append(f"{f:08x}\t{re.sub(r'[^A-Za-z0-9_]', '', name)}_{f:05x}\t{why}")
    (analysis / "app_names.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    kinds = collections.Counter(line.split("\t")[1].split("_")[0] for line in lines)
    summary = {k if k in ("Text", "Calls", "Via") else "matched": 0 for k in kinds}
    for kind, count in kinds.items():
        summary[kind if kind in ("Text", "Calls", "Via") else "matched"] += count
    print(f"application functions: {len(ours)}, named: {len(lines)}, unnamed: {len(ours) - len(lines)}")
    print("by evidence:", summary)


if __name__ == "__main__":
    main(sys.argv[1])
