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

## Where RXDK differs from what XShell expects

XShell was compiled against Microsoft's C runtime; RXDK's (picolibc) follows
standard C. These are now handled in RXDK-Libs
(`libs/libc/xbox/ms_crt_compat.c`), and `src/` calls them:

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

## RXDK bug, with a temporary workaround here

`IoCompleteRequest` is referenced by RXDK's `libxapi`, but the kernel exports
only `IofCompleteRequest`. `tools/rxdk_shims.c` stands in until RXDK-Libs calls
the latter.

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

- As of 2026-12-28, both RXDK builds are `src/` and the RXDK libraries alone: no
  code or data comes from the console's binary. `relink.sh` still links the
  console's own code, as the control.
- `rxdk build` needs nothing from your console; the tests and `relink.sh` need
  your own console copy, the XDK and the files in `analysis/`.
- `functions.tsv`, `symbols.tsv` and `refs.tsv` in `analysis/` come from a
  Ghidra pass that no script here reproduces from scratch.
- RXDK's higher-level libraries are described in its README as derived from
  leaked Microsoft source. Keep that in mind before distributing a build.
