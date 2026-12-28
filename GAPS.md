# Gap analysis: the RXDK build against the console's XDK Launcher

State on 2026-12-23, except where a section says otherwise. The reference is `xshell.xbe` copied from the console.
Everything was checked in xemu only, not on hardware.

## Verified in xemu

| Behaviour | XDK 5849 relink | RXDK relink (`relink_rxdk.sh`) | RXDK project (`rxdk build`) |
|---|---|---|---|
| Boots to the program list | yes | yes | yes |
| Moving the selection, Y collapse/expand, X Tools menu, B back | matches original | matches original | not tested |
| Launching a title | DolphinClassic | DMScript | not tested |

## Compared since, with `src/`

On 2026-12-28 the relink with `src/` and the XDK 5849 relink gave the same
picture on the program list, Settings and Tools, System Settings, Network
Settings, the wipe question, Xbox Live Tools and the Live connection test with no
network. README.md lists what is still untried.

## Not tested in any build

A physical controller, a real console, the screens inside the Tools entries,
Delete, the wipe and restore options, network settings, Xbox Live, memory units.

## Library code still carried over from the console binary

XShell calls 296 library targets. 67 still run the copy carried from the
original instead of RXDK's (`python tools/gaps.py <RXDK lib dir>` lists them):

| Section | Reason | Count | What it means |
|---|---|---|---|
| .text | no byte match | 21 | unidentified helpers |
| .text | several matches | 13 | mostly tiny identical functions |
| .text | name not exported | 12 | C++ exceptions, casts, SEH, compiler helpers, time zone name |
| XONLINE | name not exported | 16 | private Xbox Live calls RXDK does not publish |
| XONLINE | no match | 1 | |
| XNET | several matches | 3 | byte-order and logon helpers |
| D3D | several matches | 1 | |

Carried code that uses a library's internal state is a risk: RXDK's objects are
laid out differently. That is what hung the first RXDK build (old Direct3D
functions on RXDK's device). The Xbox Live calls are the likeliest to fail the
same way, and none of them has been exercised.

## Where RXDK differs from what XShell expects

XShell was compiled against Microsoft's C runtime; RXDK's (picolibc) follows
standard C. These are now handled in RXDK-Libs
(`libs/libc/xbox/ms_crt_compat.c`), and `delink.py` calls them directly:

| XShell calls | RXDK's libc provides |
|---|---|
| `swprintf` without a length | `_swprintf` (new) |
| `wcstok` without a context | `_wcstok` (new; not per-thread, unlike Microsoft's) |
| `iswctype` with Microsoft's class bits | `is_wctype` (new) |
| `_snwprintf` | unchanged, already correct |
| `_vsnwprintf` | fixed: it did not translate Microsoft format strings (`_vswprintf` too) |

The change is in RXDK-Libs `main` and in RXDK-SDK v1.3.21 as republished
(SDK commit 460c740). `prepare.py` asks for a later SDK than that. Other runtime
functions XShell calls have not been audited for differences like these.

## RXDK bugs, with temporary workarounds here

Both are in `libxapi` and should be fixed in RXDK-Libs.

| Bug | Fix in RXDK-Libs | Workaround to delete afterwards |
|---|---|---|
| `_DDrive` is defined in both `dll/xapiinit.c` and `k32/bootutil.c`, so linking fails | define it once and declare it in the other | `fix_libxapi()` in `tools/prepare.py`; `--allow-multiple-definition` in `relink_rxdk.sh` |
| `IoCompleteRequest` is referenced, but the kernel exports only `IofCompleteRequest` | call `IofCompleteRequest` | `tools/rxdk_shims.c` |

### Fixed in SDK v1.3.25: memory units were overwritten

`libxapi/internal/win32_bridge.h` defined `IRP_MJ_READ` as 3, the desktop Windows
value. On the Xbox kernel 3 is a write (`ntos/io.h` has 2), so `XReadMUMetaData`
wrote 4096 bytes of leftover memory over a unit's volume header instead of
reading it. Choosing Memory Unit Tools was enough. **A title built with an
earlier SDK (v1.3.24 has this) that calls it, or `_XOnlineGetUserFromMU`, still
does the same: rebuild it.**

`prepare.py` refuses an SDK older than v1.3.25. `tools/test_memory_unit.py` covers it here, and
`tests/RxdkTests` in RXDK-Libs covers the library.

## Names

`tools/name_functions.py` named 595 of XShell's 1278 functions in
`analysis/app_names.tsv`, each with its evidence; 683 keep their address. They
describe what the code refers to or calls and are not Microsoft's names. Only 57
come from a matched symbol; 237 are second-hand (`Via_…`, named after the one
named function they call) and are the least reliable. The binary has almost no
RTTI class names, and no symbol file for XShell was found in the XDK setup or
the console copy.

## The project itself

- As of 2026-12-28, XShell's own functions are compiled from `src/`, written from
  the console's binary; `relink.sh` still links the console's code. Its data and
  library code still come from the binary. The counts and tables above predate
  `src/` and have not been measured again.
- `tools/prepare.py` must run before `rxdk build`, and needs your own console
  copy, the XDK (for names) and the files in `analysis/`.
- `functions.tsv`, `symbols.tsv` and `refs.tsv` in `analysis/` come from a
  Ghidra pass that no script here reproduces from scratch.
- RXDK's higher-level libraries are described in its README as derived from
  leaked Microsoft source. Keep that in mind before distributing a build.
