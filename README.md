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

The XDK Launcher (XShell), written again in C++ from a console's `xshell.xbe` and
built with the RXDK libraries. The build links `src/` and RXDK only: no code or
data is taken from the console's binary. It runs on a real console.

## What's new

Things the console's own XDK Launcher doesn't have:

- **FTP server.** Runs whenever XShell has a network address. Sign in from any FTP
  program (passive mode, port 21) as `xbox`, password `xbox`, or whatever you set
  under **Network Settings > FTP User** and **FTP Password**. The hard disk's
  partitions (`C`, `E`, `X`, `Y`, `Z`, and `F` and `G` where there are any) and the
  disc drive (`D`, read again each time it is listed, so a swapped disc shows) can
  be browsed, and all but the disc written to. Only machines on your own network
  are answered, but anyone on it can sign in.
- **Clock sync.** The clock is set from an internet time server when XShell
  starts. **System Settings > Synchronise Clock** shows how that went and tries
  again. The clock shows local time, so set the time zone to yours.

With no cable in at start-up, both start once it is plugged in. On a console
running the debug monitor this needs an SDK newer than v1.3.26; until then,
restart the console with the cable in.

## Download

`xshell.zip` in the
[latest release](https://github.com/Team-Resurgent/RXDK-XShell/releases/latest)
holds `xshell.xbe` and the assets, as they go in the root of the console's `C:`.

## Build

You need an [RXDK](https://github.com/Team-Resurgent/RXDK-VSCode) install with SDK
v1.3.26 or later.

RXDK runs on Windows, Linux and macOS. Build from the project folder with the
`Rxdk.Cli` it installed:

| System | Command |
|---|---|
| Windows | `C:\ProgramData\RXDK\tools\Rxdk.Cli.exe build --project-root .` |
| Linux | `~/.local/share/rxdk/tools/Rxdk.Cli build --project-root .` |
| macOS | `~/Library/Application\ Support/RXDK/tools/Rxdk.Cli build --project-root .` |

This makes `out/Release/XShell.xbe`, and lays it out with the files in `assets/` as
they go on the console. Every push and pull request is also built by
GitHub Actions, which uploads `xshell.xbe` and the assets as an artifact.

## Test

`python tools/test_ftp.py` boots the build in xemu and tests the FTP server and clock
sync; `--unplugged` does it with the cable put in late, and `--host <console-ip>`
runs it against a console. The emulator paths are at the top of `tools/xemu_test.py`.

## Run on a console

XShell reads its assets from the root of `C:`. If your console's XDK Launcher put
them there already, only the XBE is needed:

```powershell
python push_xshell.py <console-ip>
```

This copies it over FTP to `C:\xshell.xbe`, keeping the console's own as
`xshell_original.xbe`. The settings, restore and format screens change the console for real, so
keep a backup of its EEPROM.

## Working on `src/`

- The original uses Microsoft's C++ layout. Declare a virtual destructor as an
  ordinary first virtual, `Destroy(flags)`, or the table slots shift by one.
- Declare virtual methods only, and never define them, so the compiler does not
  emit a second virtual table. `src/vtables.h` explains the tables.
- Run-time casts go to `DynamicCast` in `src/typeinfo.cpp`.
- An RXDK function whose symbol has no `@N` is `__cdecl`, even where the console's
  copy was `__stdcall`.
- The XBE must not mount the utility drive at start-up.

## Notes

RXDK's README describes its higher-level libraries as derived from leaked Microsoft
source. Keep that in mind before distributing a build.
