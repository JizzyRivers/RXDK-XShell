# RXDK-XShell

<p align="center"><b>The original Xbox XDK Launcher, rebuilt from source against the open RXDK SDK</b></p>

<p align="center">
  <a href="https://github.com/Team-Resurgent/RXDK-VSCode"><img src="https://img.shields.io/badge/built%20with-RXDK-107C10.svg" alt="Built with RXDK"></a>
  <a href="https://discord.gg/VcdSfajQGK"><img src="https://img.shields.io/badge/chat-on%20discord-7289da.svg?logo=discord" alt="Discord"></a>
</p>

<p align="center">
  <a href="https://ko-fi.com/J3J7L5UMN"><img src="https://img.shields.io/badge/ko--fi-Support-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white" alt="ko-fi"></a>
  <a href="https://www.patreon.com/teamresurgent"><img src="https://img.shields.io/badge/Patreon-F96854?style=for-the-badge&logo=patreon&logoColor=white" alt="Patreon"></a>
</p>

The XDK Launcher (XShell) rebuilt against the RXDK libraries. Its data and
library code are delinked from your own console's `xshell.xbe` and linked again,
with XShell's own functions compiled from source written from that binary.

It has been checked in xemu only, not on hardware. [GAPS.md](GAPS.md) lists what
is verified, what is not tested, and which library code is still the console's.

## What is not in this repository

`original/`, `analysis/` and `pilot/` hold console files or things derived from
them, as does `out/`. All are in `.gitignore`. Do not commit or publish any of
them, or a build. `src/`, the source written from the console binary, is
included.

The assets XShell loads are included: `media/xlaunch.strings`, the fonts it
names (`arialuni.ttf`, `xbox.ttf`, `xboxdings.ttf`), the backgrounds and icons
it names in `images/`, the save-game pictures in `data/`, `sounds/` and
`xlaunch.ini`. They are Microsoft's files and third-party fonts, copied from a
console. It also reads `tahoma.ttf` from the console's own
`xodash\media` folder, which is not included.

This means **a fresh clone does not build on its own**. You need your own
console's files, and `analysis/` tables made from them. `functions.tsv`,
`symbols.tsv` and `refs.tsv` come from a Ghidra pass that this repository does
not fully reproduce: `tools/ExportFunctions.java` and `ExportRefs.java` are its
export scripts and `tools/match_symbols.py` writes `symbols.tsv`, but the steps
have not been tried from scratch.

## What you need

| What | Where the scripts look | Override |
|---|---|---|
| RXDK install, SDK v1.3.25 or later | `C:\ProgramData\RXDK` | `RXDK_ROOT` (`prepare.py`), `RXDK_SDK_LIB` (`relink_rxdk.sh`) |
| XDK 5849 `xbox` directory | `D:\Git\RXDK\POC\XDKSetup5849.17\XDK\xbox` | `XBOX_XDK` (`prepare.py` only) |
| Python 3 with `capstone` | on `PATH` | |
| Git Bash, for the `.sh` scripts | | |
| xemu test kit (testing) | `D:\Git\xemu-devkit-xbdmtest` | edit `tools/xemu_test.py` |
| `xdvdfs` (testing) | `D:\Git\xdvdfs\target\release\xdvdfs.exe` | edit `tools/xemu_test.py` |

You also need:

- **Your console's files** in `original/C`. `python pull_xshell.py <console-ip>`
  copies them over FTP. It only reads from the console. Pass your console's address;
  the default is only an example.
- **The files in `analysis/`.** `functions.tsv`, `symbols.tsv` and `refs.tsv`
  come from a Ghidra pass that cannot be repeated from this folder alone. Do not
  delete them. `delink.py` also uses `xshell.exe` and, if present,
  `app_names.tsv`.

`analysis/` is not under version control: keep your own backup.

## Build

There are three builds. Run them from the project root, one at a time: they
share intermediate files in `analysis/`.

### RXDK project (the normal build)

```powershell
python tools/prepare.py
```

```powershell
C:\ProgramData\RXDK\tools\Rxdk.Cli.exe build --project-root D:\Git\RXDK-XShell
```

Output is in `out/Release`: `XShell.xbe` and a disc image.

Run `prepare.py` again after changing `tools/delink.py` or updating RXDK.

### Script relink with the RXDK libraries

```sh
sh tools/relink_rxdk.sh
```

Output: `analysis/xshell_rxdk.xbe` and `.map`.

### Script relink with the XDK 5849 tools

```sh
sh tools/relink.sh
```

Output: `analysis/xshell_5849.xbe` and `.map`. This is the control build: it
shows whether a fault comes from the relinking or from the RXDK libraries.

## Copy to a console

`out/Release/Build/XShell` holds `default.xbe` and the assets, laid out as XShell
expects them. XShell reads its assets from the root of `C:`. On the console they
came from they are already there, so only the XBE is needed. Upload it under a
new name and keep your original `xshell.xbe`. This has not been tried on
hardware.

## Test in xemu

The work directory receives the disc image, screenshots and logs. Use one outside
the project. xemu runs with `-snapshot`, so the disk image is not written.

Boot and record:

```powershell
python tools/xemu_test.py analysis/xshell_rxdk.xbe rxdk C:\Temp\xshell-test
```

Drive the controller and take screenshots:

```powershell
python tools/xemu_input.py analysis/xshell_rxdk.xbe rxdk C:\Temp\xshell-test wait:200 down shot:moved
```

The steps are listed at the top of `tools/xemu_input.py`. It finds the
controller function from the map of `xshell_rxdk.xbe` or `xshell_5849.xbe`; any
other file name gets the original XBE's address, so it does not work on
`out/Release/XShell.xbe`.

## XShell's source

XShell has been rewritten in `src/`, class by class. It is compiled and takes the
place of the original code. This
happens in `rxdk build` and `relink_rxdk.sh`. `relink.sh` stays all-original, so
it can be used for comparison.

| Class | File | Functions replaced |
|---|---|---|
| `CCommonControl` | `src/common_control.cpp` | 18 |
| `CCompositeControl` | `src/composite_control.cpp` | 22 |
| `CMenuSystem` | `src/menu_system.cpp` | 18 |
| `CMenuScreen`, `CStdMenuScreen` | `src/menu_screen.cpp` | 21 |
| `CSubMenuItem`, `CMenuItem` | `src/sub_menu_item.cpp` | 9 |
| `CLaunchMenu` | `src/launch_menu.cpp` | 20 |
| `CProgramItem` and its menu entry | `src/program_item.cpp` | 15 |
| `CCertToolsMenuScreen` | `src/cert_tools.cpp` | 17 |
| `CCertTools`, the work behind each certification command | `src/cert_work.cpp` | 20 |
| `CStorage`: files, drive letters, disk filling and fragmenting | `src/storage.cpp` | 23 |
| The list of saved games on a drive | `src/save_list.cpp` | |
| `CMemoryUnit`: mounting, naming and formatting memory units | `src/memory_unit.cpp` | 18 |
| The memory unit tools' screen and pop-ups | `src/memory_screens.cpp` | 33 |
| `CVirtualKeyboard`, the on-screen keyboard | `src/keyboard.cpp` | 23 |
| Reading `XONLINE.INI` | `src/devkit_ini.cpp` | 1 |
| `CValueMenuScreen` | `src/value_menu_screen.cpp` | 12 |
| `CValueMenuItem`, `CToggleValueMenuItem` | `src/value_menu_item.cpp` | 26 |
| `CValueItem`, the base of every setting | `src/value_item.cpp` | 13 |
| System, video and audio settings, date and time | `src/enum_settings.cpp` | 105 |
| Debug and game network settings | `src/network_settings.cpp` | 105 |
| Number, text and passcode entry, EEPROM checksums | `src/entry_settings.cpp` | 43 |
| `CTitleScanner`, the thread that finds titles | `src/title_scanner.cpp` | 6 |
| Deleting a title's files | `src/delete_title.cpp` | 1 |
| `CXboxConfig`: EEPROM settings, clock time zone, factory reset | `src/config.cpp` | 36 |
| `CXboxConfig`: debug and game network settings | `src/config_network.cpp` | 40 |
| The message box, the progress bar and the calls that put them up | `src/popups.cpp` | 40 |
| The list, date and time, and passcode pop-ups | `src/value_popups.cpp` | 39 |
| `CGridControl`, the grid the keyboard and boxes are laid out on | `src/grid.cpp` | 14 |
| `CListControl`, the scrolling list under the menus and list pop-ups | `src/list.cpp` | 29 |
| `CTextControl` | `src/text.cpp` | 10 |
| The bitmap, title picture and texture image controls | `src/images.cpp` | 28 |
| `CFrameControl` | `src/frame.cpp` | 9 |
| Writing the soundtrack database, `T:\MUSIC\ST.DB` | `src/soundtrack_db.cpp` | 10 |
| Xbox Live accounts, signing on and the connection test | `src/accounts.cpp` | 19 |
| The Xbox Live tools' screens: clear configuration, create, manage and delete accounts | `src/live_tools.cpp` | 93 |
| Starting another program | `src/launch.cpp` | 2 |
| The frame everything is drawn in | `src/render_frame.cpp` | 4 |
| Reading a program's title, id and picture | `src/xbe_file.cpp` | 2 |
| Saved settings, and what a network change does | `src/saved_settings.cpp` | |
| The menu sounds | `src/sounds.cpp` | |
| The tables that make controls and screens from descriptions | `src/registry.cpp` | |
| The descriptions themselves: every screen, setting and message | `src/descriptions.cpp` | |
| The wipe and restore screens and their work | `src/wipe.cpp` | |
| The record of which titles own the utility partitions | `src/cache_partitions.cpp` | |
| The Xbox Live network quality test's control | `src/live_qos.cpp` | |
| The strings and small lists the other classes hold | `src/strings.cpp` | |
| The fonts shared between text controls | `src/font_cache.cpp` | |
| Reading `xlaunch.strings` | `src/string_table.cpp` | |
| The button hints along the screen | `src/button_hints.cpp` | |
| The global objects made before `main` | `src/globals.cpp` | |
| Start-up, the main loop, controller polling, dimming and the display mode | `src/startup.cpp` | 26 |

What comes from the console's binary is data (type
information, the memory of the global objects), library code, and sixteen
`this`-adjusting jumps and the pure-call handler that `src/vtables.cpp` marks
`XS_ORIGINAL`.
The virtual tables are in `src/vtables.cpp`, and `python tools/test_vtables.py`
checks every slot against the console's. Several storage methods are reached only
through those tables, and no button press runs them: `python tools/test_storage.py
<work dir>` calls them in xemu on both builds and compares the results.
The plain variables are defined in `src/variables.cpp`: `delink.py` stops if
anything left in the console's code or data still reads one, and
`python tools/test_variables.py` checks them after a relink. The plain constant
tables and strings are in `src/tables.cpp`, and `python tools/test_tables.py`
compares each with the console's.
The descriptions of screens and settings are in `src/descriptions.cpp`, and
`python tools/test_descriptions.py` follows every one through both programs.
Making an account, dropping subscriptions, testing an account and
setting its status still call the console's library code: RXDK's library does
not have them. Signing on is RXDK's.

Restoring to factory state is broken in the relinked build: after the network
is shut down it clears the console's name, which sends a UDP query, and RXDK's
`libxnet` crashes in `socket` where the console's returns an error. The fix
belongs in RXDK-Libs.

Not yet tried in the emulator: clearing the passcode pad with the left stick and
its trigger buttons, saving a typed value, the keyboard's Shift and Hex keys and
its limits on an address, changing the game or AV region (it restarts the
console), finding titles after a disc is swapped or the tray opened, cancelling
a deletion, and deleting a title that has sub-folders, writing the
EEPROM game region, setting the debug name, pulling a memory unit out while its
tools are open, and the certification commands with a memory unit fitted or an
Xbox Live account stored. Also untried: shortening a path too long for its line, and reading
a title picture from an executable. Only empty soundtracks have been
deleted, so clearing song lists and deleting song files is untried. No Live
service or stored account was available, so a successful sign-on, connection test
or new account, and copying or removing an account, are untried.

The game IP address, subnet, gateway and DNS need an RXDK `libxnet` that has
`XNetGetConfigStatus`. With an older one they show 0.0.0.0 when set to Automatic.

`CXboxConfig` writes the EEPROM. That code has only run in xemu: keep a backup
of your console's EEPROM before trying it on hardware.

The XBE must not mount the utility drive at start-up, as the original does not:
otherwise "Fragment title and user folders" fails with 0x80004005. All three
builds set this (`rxdk.project.json`, `tools/imagebuild.json`, `relink.sh`).

To replace a function, declare its new body with `XS_REPLACE(address)`. To call
or point at something still original, declare it with `XS_ORIGINAL(address)`
(both in `src/xshell_original.h`). `delink.py` reads these, redirects every
reference to the new code and fills the old body with `int3`, so a missed
reference traps. `delink.py` refuses an `XS_ORIGINAL` that names a replaced
function, and stops if `_main` would be left on a removed body (it gives a
replaced `main` a jump of its own). Then run `prepare.py` before `rxdk build`.

A declaration with the wrong calling convention or argument count compiles and
links, then unbalances the stack; a replaced function declared `void` that the
console reads a result from hands its caller garbage. After changing
declarations, check them all against the console's binary:

```powershell
python tools/check_conventions.py
```

After changing how programs are started or the console is restarted, compare
what the two relinks hand the kernel (the steps must end in a restart):

```powershell
python tools/xemu_launch.py out/launch wait:300 down wait:60 a wait:900
```

Tests for bugs found so far:

```powershell
python tools/test_restore.py out/restore
```

```powershell
python tools/test_cache_search.py "C:\Program Files\LLVM\bin\clang++.exe"
```

The first checks in xemu that a restore removes the development folders; the
second checks on the PC, while compiling, that a title's utility partition is
found.

```powershell
python tools/test_initialisers.py
```

checks, without the emulator, that the built XBE still runs every start-up
initialiser that `src/` replaces.

```powershell
python tools/test_memory_unit.py out/memory_unit
```

checks in xemu that opening Memory Unit Tools leaves a unit's volume header
alone (see the memory unit bug in `GAPS.md`).

`tools/xemu_state.py` compares the saved settings and sounds the two
relinks hold in memory. `xemu_input.py`'s `shot` step reads the console's frame
buffer, so screenshots of the two relinks can be compared pixel for pixel even
with the PC's display off.

`XS_ORIGINAL` on a library function that the build takes from RXDK reaches the
RXDK copy, as the original code's own calls do, not the console's unused one.
`delink.py` prints how many such calls it redirected.

Rules learned so far:

- The original uses Microsoft's C++ layout. Declare a virtual destructor as an
  ordinary first virtual, `Destroy(flags)`, or the table slots shift by one.
- RXDK's C library does not turn CR LF into LF in text files, as the console's
  does. Code still original that reads lines with `fgets` keeps the CR.
- An RXDK function whose symbol has no `@N` is `__cdecl`, even where the
  console's copy was `__stdcall`. Calling it as `__stdcall` hangs or crashes.
  Where the console's code makes such a call, `delink.py` sends it to an adapter
  in `tools/rxdk_shims.c` (`RXDK_STDCALL`), so `XS_ORIGINAL` declarations of
  these keep the console's convention.
- Declare virtual methods only, and never define them: that stops the compiler
  emitting a second virtual table. Bodies are non-virtual methods.
- Run-time casts go to the original's `__RTDynamicCast` with its type
  descriptors, because the objects carry Microsoft's type information.

## Layout

| Path | Contents |
|---|---|
| `original/` | files copied from the console |
| `analysis/` | input tables, plus generated libraries, objects and script-relink output |
| `src/` | XShell source |
| `tools/` | scripts, listed below |
| `rxdk.project.json` | the `rxdk build` project |
| `images/`, `data/`, `media/`, `sounds/`, `xlaunch.ini` | the assets XShell loads; `prepare.py` refreshes them from `original/C` |
| `out/` | generated by `rxdk build` |
| `pilot/` | an experiment in reconstructing one class; not part of any build |

### Scripts in `tools/`

| Purpose | Scripts |
|---|---|
| Build | `prepare.py`, `delink.py`, `match_symbols.py`, `relink.sh`, `relink_rxdk.sh`, `rxdk_shims.c`, `imagebuild.json` |
| Test | `check_conventions.py`, `xemu_test.py`, `xemu_input.py`, `xemu_trace.py` (also used by `xemu_input.py`), `capture_window.ps1`, `xemu_launch.py`, `xemu_state.py`, `test_restore.py`, `test_cache_search.py`, `test_initialisers.py`, `test_memory_unit.py`, `test_variables.py`, `test_tables.py`, `test_vtables.py`, `test_descriptions.py`, `test_storage.py` |
| Debug a hang or fault | `xemu_sample.py`, `xemu_fault.py`, `xemu_step.py`, `drill.py`, `calls_of.py` |
| Study the binary | `xbe2pe.py`, `ExportFunctions.java`, `ExportRefs.java`, `ExportDecomp.java`, `make_names.py`, `split_shell.py`, `classes.py`, `vtables.py`, `measure.py`, `summarize.py`, `name_functions.py`, `gaps.py` |

The `.java` files are Ghidra headless post-scripts.
