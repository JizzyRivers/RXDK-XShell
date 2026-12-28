"""Make what `rxdk build` needs from your own copy of the launcher.

Usage: python tools/prepare.py
Run once before building, and again after changing delink.py. Reads original/C
(copied from your console) and analysis/, and writes:
  analysis/xshell_original.lib   XShell's code and data, as a static library
  analysis/libxapi_fixed.lib     RXDK's libxapi with its duplicate _DDrive renamed
  analysis/libc_ms.lib           RXDK's libc
  media/, images/, data/, sounds/, xlaunch.ini
                                 its assets, where deployPaths expects them
The analysis/ files do not belong in version control.

Set XBOX_XDK to the XDK's xbox directory and RXDK_ROOT to the RXDK install if
they are not in the default places. The installed SDK must be v1.3.25 or later.
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
XDK = Path(os.environ.get("XBOX_XDK", r"D:\Git\RXDK\POC\XDKSetup5849.17\XDK\xbox"))
RXDK = Path(os.environ.get("RXDK_ROOT", r"C:\ProgramData\RXDK"))
# The first SDK whose libxapi does not write over a memory unit it is reading.
OLDEST_SDK = (1, 3, 25)


def run(*command):
    subprocess.run([str(part) for part in command], check=True, cwd=ROOT)


def check_sdk():
    version = (RXDK / "sdk" / "VERSION").read_text().strip()
    if tuple(int(part) for part in version.lstrip("v").split(".")) < OLDEST_SDK:
        sys.exit(f"The RXDK SDK is {version}; XShell needs "
                 f"v{'.'.join(map(str, OLDEST_SDK))} or later. Update it.")


def fix_libxapi():
    """Two members of RXDK's libxapi both define _DDrive, the same constant.

    The linker rejects that and `rxdk build` cannot be told to allow it, so
    build a copy in which one of them uses a name of its own.
    """
    tools = RXDK / "llvm" / "xbox-windows-x64" / "bin"
    member = "libs_libxapi_k32_bootutil_c.o"
    fixed = ROOT / "analysis" / "libxapi_fixed.lib"
    shutil.copy(RXDK / "sdk" / "lib" / "libxapi.lib", fixed)
    with tempfile.TemporaryDirectory() as scratch:
        subprocess.run([tools / "llvm-ar.exe", "x", fixed, member], check=True, cwd=scratch)
        subprocess.run([tools / "llvm-objcopy.exe", "--redefine-sym", "_DDrive=_DDrive_bootutil",
                        member], check=True, cwd=scratch)
        subprocess.run([tools / "llvm-ar.exe", "rs", fixed, member], check=True, cwd=scratch)


def main():
    check_sdk()
    run(sys.executable, ROOT / "tools" / "delink.py", XDK / "lib", RXDK / "sdk" / "lib",
        "xshell_rxdk.obj")
    library = ROOT / "analysis" / "xshell_original.lib"
    library.unlink(missing_ok=True)
    run(RXDK / "llvm" / "xbox-windows-x64" / "bin" / "llvm-lib.exe", f"/out:{library}",
        ROOT / "analysis" / "xshell_rxdk.obj")
    fix_libxapi()
    shutil.copy(RXDK / "sdk" / "lib" / "libc.lib", ROOT / "analysis" / "libc_ms.lib")
    source = ROOT / "original" / "C"
    for name in ("media", "images", "data", "sounds"):
        shutil.rmtree(ROOT / name, ignore_errors=True)
        shutil.copytree(source / name, ROOT / name)
    shutil.copy(source / "xlaunch.ini", ROOT)
    print("ready: now run rxdk build")


if __name__ == "__main__":
    main()
