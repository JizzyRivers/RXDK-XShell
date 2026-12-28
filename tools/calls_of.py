"""List the calls inside one original function, with their relinked addresses."""
import struct, sys
img = open('analysis/xshell.exe', 'rb').read()
F = {int(l.split('\t')[0], 16): int(l.split('\t')[1]) for l in open('analysis/functions.tsv')}
S = {int(r[0], 16): r[4] for r in (l.rstrip('\n').split('\t') for l in open('analysis/symbols.tsv')) if r[0] != 'address'}
def thunk(t):
    if 0x77a60 <= t < 0x79800 and img[t - 0x10000] == 0xE9:
        return t + 5 + struct.unpack_from('<i', img, t - 0x10000 + 1)[0]
    return t
start = int(sys.argv[1], 16)
shift = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x1000
for l in open('analysis/refs.tsv'):
    a, n, t = l.rstrip('\n').split('\t'); a = int(a, 16)
    if start <= a < start + F[start] and img[a - 0x10000] in (0xE8, 0xFF):
        x = [int(v, 16) for v in t.split(',') if v and ':' not in v]
        d = thunk(x[0]) if x else 0
        print(f'{a:x} bp={a + shift:x} target={d:x} {S.get(d, "")[:60]}')
