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

The XDK Launcher (XShell), written again in C++ from your own console's
`xshell.xbe` and built with the RXDK libraries. The build links `src/` and RXDK
only: no code or data is taken from the console's binary.

It has been checked in xemu only, not on hardware. [GAPS.md](GAPS.md) lists what
is verified and what is not tested.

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

The build needs none of `original/`, `analysis/` or `pilot/`. The tests and the
control build need the first two: they compare `src/` with your console's binary,
using `analysis/` tables made from it.
`functions.tsv`, `symbols.tsv` and `refs.tsv` come from a Ghidra pass that this
repository does not fully reproduce: `tools/ExportFunctions.java` and
`ExportRefs.java` are its export scripts and `tools/match_symbols.py` writes
`symbols.tsv`, but the steps have not been tried from scratch.

## What you need

| What | Where the scripts look | Override |
|---|---|---|
| RXDK install, SDK v1.3.25 or later | `C:\ProgramData\RXDK` | `RXDK_ROOT` (`prepare.py`), `RXDK_SDK_LIB` (`relink_rxdk.sh`) |
| Python 3 | on `PATH` | |
| Git Bash, for the `.sh` scripts | | |
| Testing: Python's `capstone` and `unicorn` | | |
| Testing: xemu test kit | `D:\Git\xemu-devkit-xbdmtest` | edit `tools/xemu_test.py` |
| Testing: `xdvdfs` | `D:\Git\xdvdfs\target\release\xdvdfs.exe` | edit `tools/xemu_test.py` |
| Control build: XDK 5849 `xbox` directory | `D:\Git\RXDK\POC\XDKSetup5849.17\XDK\xbox` | edit `tools/relink.sh` |

XShell needs `xsystem.h`, which SDK v1.3.25 does not have. Until a later release,
build the libraries from [RXDK-Libs](https://github.com/Team-Resurgent/RXDK-Libs)
`main` (`build.ps1`) and put them in your SDK.

For the tests and the control build you also need:

- **Your console's files** in `original/C`. `python pull_xshell.py <console-ip>`
  copies them over FTP. It only reads from the console. Pass your console's address;
  the default is only an example.
- **The files in `analysis/`.** `functions.tsv`, `symbols.tsv` and `refs.tsv`
  come from a Ghidra pass that cannot be repeated from this folder alone. Do not
  delete them. `delink.py` also uses `xshell.exe` and, if present,
  `app_names.tsv`.

`analysis/` is not under version control: keep your own backup.

## Build

There are three builds. Run them from the project root, one at a time: the two
scripts share intermediate files in `analysis/`.

### RXDK project (the normal build)

```powershell
C:\ProgramData\RXDK\tools\Rxdk.Cli.exe build --project-root D:\Git\RXDK-XShell
```

Output is in `out/Release`: `XShell.xbe` and a disc image.

The assets it deploys are in the repository. `python tools/prepare.py` replaces
them with the ones in your own `original/C`.

### Script build with the RXDK libraries

```sh
sh tools/relink_rxdk.sh
```

Output: `analysis/xshell_rxdk.xbe`, `.exe` and `.map`. The tests read these.

### Control build: the console's own code

```sh
sh tools/relink.sh
```

Output: `analysis/xshell_5849.xbe` and `.map`. This is the console's binary taken
apart by `delink.py` and linked again with the XDK 5849 libraries, with nothing
from `src/`. The tests compare the other builds with it.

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

Class by class, each written from the console's binary. The count is of the
console functions the file was written from. `tools/console_functions.tsv` and
`console_variables.tsv` record which is which by console address, so the tests can
compare the two programs: a function renamed or added in place of one of the
console's needs its row updated.

Each class's virtual table is written out in its own file, slot for slot as the
console has it (`src/vtables.h` explains the macros).

| Class | File | Console functions |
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
| The Xbox Live account requests RXDK does not offer | `src/live_account.cpp` | |
| Microsoft-style type information and `dynamic_cast` | `src/typeinfo.cpp` | |
| The memory of the global objects | `src/objects.cpp` | |

Tests that compare `src/` with the console's binary, without the emulator:

| Test | Checks |
|---|---|
| `test_vtables.py` | every virtual table slot and `this`-adjusting jump |
| `test_typeinfo.py` | every type descriptor and object locator |
| `test_variables.py`, `test_objects.py` | the initial values of variables and global objects |
| `test_allocations.py` | that every allocation is a no-throw `new`, so the null checks work |
| `test_tables.py` | constant tables and strings |
| `test_descriptions.py` | every screen and setting description, followed through both programs |
| `test_live_account.py` | what each account request would upload, running both routines in an emulated CPU |
| `test_formats.py` | the SDK's wide printf functions format every string XShell uses as the console's do |
| `check_conventions.py` | the bytes each function pops on return, and results read from functions declared `void` |

Several storage methods are reached only through the virtual tables, and no
button press runs them: `python tools/test_storage.py <work dir>` calls them in
xemu on both builds and compares the results.

The account requests (making an account, dropping subscriptions, testing an
account, setting its status and settings) are not in RXDK's XOnline, so
`src/live_account.cpp` sends them itself. Unlike the console's library, it does
not clear cached service tickets after changing a user's settings: RXDK offers no
call for that.

Restoring to factory state needs a `libxnet` whose `socket` fails after the
network is shut down, as the console's does: clearing the console's name then
sends a UDP query. With an SDK that lacks the fix, the restore crashes.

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

A function with the wrong calling convention or argument count compiles and
links, then unbalances the stack; one declared `void` that the console reads a
result from hands its caller garbage. After changing declarations, rebuild with
`sh tools/relink_rxdk.sh` and check them all against the console's binary:

```powershell
python tools/check_conventions.py
```

After changing how programs are started or the console is restarted, compare
what the build and the control hand the kernel (the steps must end in a restart):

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

checks, without the emulator, that the built XBE runs the initialisers of the
global objects, in the console's order.

```powershell
python tools/test_memory_unit.py out/memory_unit
```

checks in xemu that opening Memory Unit Tools leaves a unit's volume header
alone (see the memory unit bug in `GAPS.md`).

```powershell
python tools/test_account_name.py
```

checks that the default gamertag's random letters can be any from A to Z. The
console's own never picks Z, so this is a deliberate difference from it.

`tools/xemu_state.py` compares the saved settings and sounds the build and the
control hold in memory. `xemu_input.py`'s `shot` step reads the console's frame
buffer, so screenshots of the two can be compared pixel for pixel even
with the PC's display off.

Rules learned so far:

- The original uses Microsoft's C++ layout. Declare a virtual destructor as an
  ordinary first virtual, `Destroy(flags)`, or the table slots shift by one.
- An RXDK function whose symbol has no `@N` is `__cdecl`, even where the
  console's copy was `__stdcall`. Calling it as `__stdcall` hangs or crashes.
- Declare virtual methods only, and never define them: that stops the compiler
  emitting a second virtual table. Bodies are non-virtual methods.
- The compiler crashes on `__builtin_function_start` of a member function it has
  only seen declared. `SEEN(&Class::Method)` earlier in the file works round it.
- The objects carry Microsoft's type information, so run-time casts go to
  `DynamicCast` in `src/typeinfo.cpp`, not to C++'s `dynamic_cast`.

## Layout

| Path | Contents |
|---|---|
| `original/` | files copied from the console |
| `analysis/` | input tables, plus objects and script-build output |
| `src/` | XShell source |
| `tools/` | scripts, listed below |
| `rxdk.project.json` | the `rxdk build` project |
| `images/`, `data/`, `media/`, `sounds/`, `xlaunch.ini` | the assets XShell loads; `prepare.py` refreshes them from `original/C` |
| `out/` | generated by `rxdk build` |
| `pilot/` | an experiment in reconstructing one class; not part of any build |

### Scripts in `tools/`

| Purpose | Scripts |
|---|---|
| Build | `prepare.py`, `relink_rxdk.sh`, `rxdk_shims.c`, `imagebuild.json` |
| What the tests compare | `console_map.py`, `console_functions.tsv`, `console_variables.tsv` |
| Control build | `delink.py`, `match_symbols.py`, `relink.sh` |
| Test | `check_conventions.py`, `xemu_test.py`, `xemu_input.py`, `xemu_trace.py` (also used by `xemu_input.py`), `capture_window.ps1`, `xemu_launch.py`, `xemu_state.py`, `test_restore.py`, `test_cache_search.py`, `test_initialisers.py`, `test_memory_unit.py`, `test_variables.py`, `test_tables.py`, `test_vtables.py`, `test_descriptions.py`, `test_storage.py`, `test_typeinfo.py`, `test_objects.py`, `test_live_account.py`, `test_formats.py`, `test_allocations.py`, `test_account_name.py` |
| Debug a hang or fault | `xemu_sample.py`, `xemu_fault.py`, `xemu_step.py`, `drill.py`, `calls_of.py` |
| Study the binary | `xbe2pe.py`, `ExportFunctions.java`, `ExportRefs.java`, `ExportDecomp.java`, `make_names.py`, `split_shell.py`, `classes.py`, `vtables.py`, `measure.py`, `summarize.py`, `name_functions.py`, `gaps.py` |

The `.java` files are Ghidra headless post-scripts.
