"""Copy the assets `rxdk build` deploys from your own copy of the launcher.

Usage: python tools/prepare.py
Run once before building. Reads original/C (copied from your console) and writes
media/, images/, data/, sounds/ and xlaunch.ini, where deployPaths expects them.

Set RXDK_ROOT to the RXDK install if it is not in the default place. The
installed SDK must be v1.3.25 or later.
"""
import os
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RXDK = Path(os.environ.get("RXDK_ROOT", r"C:\ProgramData\RXDK"))
# The first SDK whose libxapi does not write over a memory unit it is reading.
OLDEST_SDK = (1, 3, 25)


def check_sdk():
    version = (RXDK / "sdk" / "VERSION").read_text().strip()
    if tuple(int(part) for part in version.lstrip("v").split(".")) < OLDEST_SDK:
        sys.exit(f"The RXDK SDK is {version}; XShell needs "
                 f"v{'.'.join(map(str, OLDEST_SDK))} or later. Update it.")


def main():
    check_sdk()
    source = ROOT / "original" / "C"
    for name in ("media", "images", "data", "sounds"):
        shutil.rmtree(ROOT / name, ignore_errors=True)
        shutil.copytree(source / name, ROOT / name)
    shutil.copy(source / "xlaunch.ini", ROOT)
    print("ready: now run rxdk build")


if __name__ == "__main__":
    main()
