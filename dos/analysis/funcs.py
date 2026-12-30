"""List the functions of the game's code segment: number, offset, instructions, callers and imports used."""
import re, sys
from collections import Counter
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(Path(__file__).resolve().parent), str(HERE)]
import nedis as dis


def functions(path, seg):
    rows = dis.listing(path, seg); out = []; cur = []; far = 0; prev = ''
    for r in rows:
        if cur and (prev == 'retf' or (prev.startswith('dw') and not r[2].startswith('dw'))):
            if not r[2].startswith(('dw', 'db')) and r[0] > far: out.append(cur); cur = []
        cur.append(r); prev = r[2]
        m = re.match(r'j\w+ 0x([0-9a-f]+)$', prev)
        if m: far = max(far, int(m[1], 16))
    return out + [cur]


if __name__ == '__main__':
    fs = functions(sys.argv[1] if len(sys.argv) > 1 else HERE / 'ref/TTICHS.DLL', 2)
    starts = {f[0][0]: i for i, f in enumerate(fs)}
    callers = {i: [] for i in range(len(fs))}
    for i, f in enumerate(fs):
        for r in f:
            m = re.match(r'call 0x([0-9a-f]+)$', r[2])
            if m and int(m[1], 16) in starts: callers[starts[int(m[1], 16)]].append(i)
    for i, f in enumerate(fs):
        c = Counter(r[3] for r in f if r[2].startswith('call') and r[3])
        print(f'{i:3} {f[0][0]:04x} n={len(f)} by={sorted(set(callers[i]))} ' + ' '.join(f'{k}*{v}' if v > 1 else k for k, v in c.most_common(9)))
