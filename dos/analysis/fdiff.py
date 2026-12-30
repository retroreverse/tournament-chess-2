"""Compare the code of TTICHS.DLL with the original function by function (operands of jumps and calls made relative).
fdiff.py            one line per function that differs
fdiff.py SEG START  the difference of one function (its offset in the original); never the licence check"""
import re, sys, difflib
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(Path(__file__).resolve().parent), str(HERE)]
import nedis as dis
LICENCE = 0xdc6d
def functions(path, seg):
    rows = dis.listing(path, seg); out = []; cur = []; far = 0
    for r in rows:
        if cur and prev in ('retf',) or (cur and prev.startswith('dw') and not r[2].startswith('dw')):
            if not r[2].startswith(('dw', 'db')) and r[0] > far: out.append(cur); cur = []
        cur.append(r); prev = r[2]
        m = re.match(r'j\w+ 0x([0-9a-f]+)$', prev)
        if m: far = max(far, int(m[1], 16))
    return out + [cur]
def norm(rows, starts):
    base = rows[0][0]; out = []
    for a, n, t, note in rows:
        m = re.match(r'(j\w+|dw) 0x([0-9a-f]+)$', t)
        if m: t = f'{m[1]} +{int(m[2], 16) - base:x}'
        m = re.match(r'call 0x([0-9a-f]+)$', t)
        if m: t = f'call f{starts.get(int(m[1], 16), m[1])}'
        m = re.match(r'S([23]):([0-9A-F]+)$', note)
        if m: note = 'S%s' % m[1]
        t = re.sub(r'cs:\[bx[^\]]*\]', 'cs:[bx+T]', t)
        out.append(t + (' ;' + note if note else ''))
    return out
def main():
    want = (int(sys.argv[1]), int(sys.argv[2], 16)) if len(sys.argv) > 2 else None
    for seg in (2,):
        A, B = functions(HERE / 'ref/TTICHS.DLL', seg), functions(HERE / 'TTICHS.DLL', seg)
        if not want: print(f'segment {seg}: {len(A)}/{len(B)} functions')
        sa = {f[0][0]: i for i, f in enumerate(A)}; sb = {f[0][0]: i for i, f in enumerate(B)}
        for i, (a, b) in enumerate(zip(A, B)):
            x, y = norm(a, sa), norm(b, sb)
            if want:
                if want == (seg, a[0][0]) and a[0][0] != LICENCE or 0:
                    for l in list(difflib.unified_diff(x, y, 'original', 'built', lineterm='', n=4)): print(l)
            elif x != y:
                r = difflib.SequenceMatcher(None, x, y, autojunk=False).ratio()
                print(f'  {i:3} {a[0][0]:04x}/{b[0][0]:04x}  {len(x)}/{len(y)} instructions  {r:.3f}')
main()
