"""Copy the built XShell to a console over FTP, ready to test.

Writes the XBE to C:\\xshell.xbe. The first time, the console's own is kept as
xshell_original.xbe. The assets are expected to be on C: already, as they are on
a console that has had the XDK Launcher. Asks for the FTP sign-in; nothing is
saved.

Usage: python push_xshell.py [console-ip]
"""
import ftplib
import getpass
import sys
from pathlib import Path

HOST = sys.argv[1] if len(sys.argv) > 1 else "192.168.1.118"
PORT = 21
XBE = Path(__file__).resolve().parent / "out" / "Release" / "XShell.xbe"
ROOT = "/HDD0-C"
NAME = "xshell.xbe"
ORIGINAL = "xshell_original.xbe"
NEEDED = ("media", "images", "data", "sounds")


def names(ftp, folder):
    """The names in a folder, in lower case, and each file's size."""
    lines = []
    ftp.cwd(folder)
    ftp.retrlines("LIST", lines.append)
    found = {}
    for line in lines:
        parts = line.split(None, 8)
        if len(parts) == 9:
            found[parts[8].lower()] = parts[4]
    return found


def main():
    if not XBE.is_file():
        sys.exit(f"Build first: {XBE} is missing.")
    size = XBE.stat().st_size

    ftp = ftplib.FTP()
    ftp.connect(HOST, PORT, timeout=30)
    ftp.login(input("FTP user: "), getpass.getpass("FTP password: "))
    there = names(ftp, ROOT)
    missing = [n for n in NEEDED if n not in there]
    if missing:
        sys.exit(f"Nothing copied: C: has no {', '.join(missing)} folder.")

    # Only ever once, so that a later copy cannot write over the console's own.
    if NAME in there and ORIGINAL not in there:
        ftp.rename(NAME, ORIGINAL)
        print(f"The console's {NAME} is kept as {ORIGINAL}.")
    with open(XBE, "rb") as source:
        ftp.storbinary(f"STOR {NAME}", source)
    copied = names(ftp, ROOT).get(NAME.lower())
    ftp.quit()
    if copied != str(size):
        sys.exit(f"Copy failed: {NAME} is {copied} bytes on the console, {size} here.")
    print(f"Done. {NAME} is on C: ({size} bytes). Start it from the console.")


if __name__ == "__main__":
    main()
