"""Copy the console's C: partition (XShell and the files it loads) over FTP.

Read-only on the console. Asks for the FTP sign-in; nothing is saved.
Usage: python pull_xshell.py [console-ip]
"""
import ftplib
import getpass
import sys
from pathlib import Path

HOST = sys.argv[1] if len(sys.argv) > 1 else "192.168.1.118"
DEST = Path(__file__).resolve().parent / "original" / "C"


def pull(ftp, remote, local):
    local.mkdir(parents=True, exist_ok=True)
    lines = []
    ftp.cwd(remote)
    ftp.retrlines("LIST", lines.append)
    for line in lines:
        parts = line.split(None, 8)
        if len(parts) < 9:
            print("skipped unreadable listing line:", line)
            continue
        name = parts[8]
        if name in (".", "..") or any(c in name for c in '/\\:'):
            continue
        path = f"{remote.rstrip('/')}/{name}"
        if line.startswith("d"):
            pull(ftp, path, local / name)
            continue
        print(path, parts[4])
        try:
            with open(local / name, "wb") as out:
                ftp.retrbinary("RETR " + path, out.write)
        except ftplib.error_perm as error:
            print("  failed:", error)


def main():
    ftp = ftplib.FTP()
    ftp.connect(HOST, 21, timeout=30)
    ftp.login(input("FTP user: "), getpass.getpass("FTP password: "))
    pull(ftp, "/HDD0-C", DEST)
    ftp.quit()
    print("Done. Files are in", DEST)


if __name__ == "__main__":
    main()
