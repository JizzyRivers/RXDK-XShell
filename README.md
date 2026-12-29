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
- **Themes.** Everything XShell loads is in `C:\XShell\Default` instead of loose
  in the root of `C:`, and its pictures are PNG files. A folder beside `Default`
  is a theme, picked in **System Settings > Theme**; see [Themes](#themes).
  When updating, copy the `XShell` folder over too: this build does not read the
  old folders.
- **Clock sync.** The clock is set from an internet time server when XShell
  starts. **System Settings > Synchronise Clock** shows how that went and tries
  again. The clock shows local time, so set the time zone to yours.

With no cable in at start-up, both start once it is plugged in. On a console
running the debug monitor this needs an SDK newer than v1.3.26; until then,
restart the console with the cable in.

## Download

`xshell.zip` in the
[latest release](https://github.com/Team-Resurgent/RXDK-XShell/releases/latest)
holds `xshell.xbe` and the assets, as they go in the root of the console's `C:`:

```
C:\
  xshell.xbe
  xlaunch.ini            settings, shared by every theme
  XShell\
    Default\
      data\  images\  media\  sounds\
```

Copying the zip over an earlier install replaces `xlaunch.ini`, and so your
settings, unless you leave that file out.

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

This makes `out/Release/XShell.xbe`, and lays it out in `out/Release/Build/XShell/`
with the files in `assets/` as they go on the console. Every push and pull request is also built by
GitHub Actions, which uploads `xshell.xbe` and the assets as an artifact.

## Test

`python tools/test_assets.py` checks that every file XShell opens is in
`Default`, and that themes only replace files of it; the build on GitHub runs it too.

`python tools/test_ftp.py` boots the build in xemu and tests the FTP server and clock
sync; `--unplugged` does it with the cable put in late, and `--host <console-ip>`
runs it against a console. The emulator paths are at the top of `tools/xemu_test.py`.

## Run on a console

XShell reads its assets from `C:\XShell`, or from `XShell` on the disc when it is
started from one. To copy the build and the assets over FTP:

```powershell
python push_xshell.py <console-ip>
```

This writes `C:\XShell` and `C:\xshell.xbe`, keeping the console's own XBE as
`xshell_original.xbe`. The settings, restore and format screens change the console for real, so
keep a backup of its EEPROM.

## Themes

A theme is a folder in `XShell`, beside `Default`, holding only the files it
changes. They keep the names and subfolders they have in `Default`, so
`XShell\Team Resurgent\images\logo.png` replaces the logo. Any file a theme does
not have, XShell takes from `Default`: images, sounds, fonts and
`media\xlaunch.strings` alike.

Pick one in **System Settings > Theme**, which lists the folders. XShell restarts
to load it, as it does for a change of language, and remembers it as
`Theme="..."` in `xlaunch.ini`. If that folder is gone, it shows `Default`.
Beside the list is the highlighted theme's `preview.png` (256 by 192 works well);
a theme without one shows nothing there.

The `Team Resurgent` theme, which replaces the backgrounds, buttons, colours and
sounds, and has music:

<p>
  <img src="docs/theme-team-resurgent-programs.png" width="49%" alt="The program list in the Team Resurgent theme: neon panels over a sunset grid">
  <img src="docs/theme-team-resurgent-keyboard.png" width="49%" alt="The on-screen keyboard in the Team Resurgent theme">
</p>

The `Xbox Homebrew Store` theme, in the colours of xboxhomebrew.store, which replaces
the backgrounds, buttons, colours, launch screens and heading font
([Orbitron](https://github.com/theleagueof/orbitron), SIL Open Font License):

<p>
  <img src="docs/theme-xbox-homebrew-store-programs.png" width="49%" alt="The program list in the Xbox Homebrew Store theme: neon panels, a dim striped sun and the store's logo">
  <img src="docs/theme-xbox-homebrew-store-keyboard.png" width="49%" alt="The on-screen keyboard in the Xbox Homebrew Store theme">
</p>

### Colours

A theme's `theme.json` sets the colours of what XShell draws itself: text, the
lines round rows and keys, and the highlight. Panels and backgrounds are the
pictures. List only what you change; the rest comes from `Default`'s
`theme.json`, which holds every name with the console's colour.

```json
{
  "heading": "#66F0FF",
  "keyboard": { "outline": "#A020C0", "highlightStart": "#FF00D0" },
  "highlight": { "start": "#FF00D0", "end": "#40300050" }
}
```

A colour is `#RRGGBB`, or `#AARRGGBB` to set how see-through it is. If
`theme.json` has a mistake, the line of help says what it is for a few seconds
when XShell starts.

**Both triggers and Back** start XShell again, to see a theme you have just
changed (upload the files over FTP first).

| Name | Colours |
|---|---|
| `heading`, `subtitle` | the title at the top and the line under it |
| `freeSpace`, `status` | the free space; the address and version |
| `buttonHint` | what each button does |
| `help.text`, `help.error` | the line of help, and when it refuses something |
| `programList.name`, `.size` | the programs |
| `menu.item` | menu entries and the names of settings |
| `menu.value`, `.valueWarning`, `.valueLocked` | a setting's value |
| `dialog.text`, `.choice`, `.button` | pop-ups |
| `keyboard.label`, `.key`, `.button` | the on-screen keyboard's text |
| `keyboard.input`, `.inputFull` | what is typed, and when no more fits |
| `keyboard.outline`, `.highlightStart`, `.highlightEnd` | its keys and highlight |
| `outline`, `highlight.start`, `highlight.end` | every other line and highlight |
| `passcode.button`, `.x`, `.y` | the digits of a passcode |
| `safeArea.hdtv`, `.standard` | the safe area guides |

### Positions, sizes and animation

`theme.json` also takes whole numbers, so a theme's artwork need not fit the
console's layout. Positions are on a 640 by 480 screen.

```json
{
  "layout": { "heading": { "x": 120 }, "content": { "y": 6 } },
  "size": { "menu": 24 },
  "animation": { "frameTime": 100 }
}
```

| Name | Sets |
|---|---|
| `layout.heading`, `.subtitle`, `.freeSpace`, `.help`, `.address`, `.version` (`.x`, `.y`) | where each line of text is |
| `layout.content` (`.x`, `.y`) | moves every list and pop-up by this much |
| `layout.buttons` (`.x`, `.y`) | moves the button hints and scroll arrows by this much |
| `size.heading`, `.subtitle`, `.freeSpace`, `.help`, `.status`, `.buttonHint`, `.programName`, `.programSize`, `.menu`, `.dialog`, `.choice`, `.dialogButton`, `.key`, `.keyButton` | text height, 8 to 64; 0 keeps the language's |
| `animation.frameTime` | milliseconds each background frame shows |

To animate a background, put up to three more frames beside it:
`images\background1_2.png` to `background1_4.png`, and the same for
`background2`. `Team Resurgent` does this for its moving floor. Each frame takes
2 MB of the console's memory.

### Music

A theme with `sounds\music.ogg` plays it over and over. It is OGG Vorbis, mono or
stereo, up to 48000 Hz, and is decoded from the disk as it plays, so it can be
any length. **System Settings > Theme Music** sets it to Off, Low, Medium or
High. `Default` has none. To replace a track over FTP, pick another theme first:
XShell holds the one it is playing open.

### The selected game's picture

`size.gameIcon` draws the selected game's icon large behind the program list, at
`layout.gameIcon` (`.x`, `.y`). It is 0, off, in `Default`; `Team Resurgent`
uses 112.

### Pictures

Pictures are all PNG. Those in `data` are the icons of saved games, which the
console reads as `.xbx` files: XShell makes those as it writes them, so keep
their sides powers of two (128 by 128 for `titleimage`, 64 by 64 for
`saveimage`).

In the code, every asset is named on drive `B:`, which `Initialise`
(`src/startup.cpp`) maps to the `XShell` folder. Open one through `AssetPath`
(`src/theme.h`), which turns `b:\x` into the theme's `x` or `Default`'s. Name
every colour in `src/theme_colours.h`; the asset test fails on one written
anywhere else.

## Programs folder

XShell lists the programs in `E:\devkit`. **System Settings > Programs Folder**
picks `F:\devkit` or `G:\devkit` instead, on a console whose disk has those
partitions; XShell restarts to read it, and remembers it as `ProgramsDrive="F"`
in `xlaunch.ini`. If the drive is gone, it reads `E:`. No other drive is offered.
Only the list moves: settings and tools that keep files in `E:\devkit`, Clear
Config among them, still use `E:`.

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
