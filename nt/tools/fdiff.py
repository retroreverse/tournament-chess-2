"""Compare the code of the built DLL with the original, function by function, addresses masked.

    python3 -B tools/fdiff.py              the functions that differ
    python3 -B tools/fdiff.py NAME ...     the differing instructions of these; NAME+ shows all instructions
is_activated() (LICENSE.H) is only counted, never shown."""
import bisect, difflib, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from pe import PE
from find import publics

HIDDEN = {'_is_activated'}


def listing(pe):
    """[(address, text, jump target)] of CODE, imports and strings named, and the places that are called or stored."""
    _, va, vs, _, rs = pe.section('CODE'); _, dva, dvs, drp, drs = pe.section('DATA')
    low, high = pe.base + va, pe.base + va + rs
    stubs = pe.thunks(); out, calls = [], set()

    def one(m):
        v = int(m[1], 16)
        if v in stubs: return stubs[v]
        if v in pe.imp: return '&' + pe.imp[v]
        if pe.base + dva <= v < pe.base + dva + dvs:
            if v >= pe.base + dva + drs: return f'BSS{v:x}'
            s = pe.cstr(v - pe.base)[:30]
            return repr(s.decode('cp437')) if len(s) > 1 and all(c >= 32 or c in b'\x1b\r\n\t' for c in s) else f'DATA{v:x}'
        return 'CODE' if low <= v < high else m[0]
    for a, _, t in pe.disasm(low, high):
        m = re.match(r'(j\w+|call) 0x([0-9a-f]+)$', t); to = None
        if m and int(m[2], 16) not in stubs:
            to = int(m[2], 16)
            if m[1] == 'call': calls.add(to)
            t = m[1] + (' FUNC' if m[1] == 'call' else ' L')
        out.append((a, re.sub(r'0x([0-9a-f]{6})\b', one, t), to))
    for r in pe.relocs():                               # pointers to functions
        v = pe.u32(r)
        if dva <= r < dva + dvs and low <= v < high: calls.add(v)
    return out, calls


def split(rows, starts):
    starts, out = sorted(starts), {}
    for row in rows:
        i = bisect.bisect_right(starts, row[0]) - 1
        if i >= 0: out.setdefault(starts[i], []).append(row)
    return out


def key(text): return re.sub(r'(BSS|DATA)[0-9a-f]+', r'\1', text)

MSG = {int(b): a for a, b in re.findall(r'#define (\w+)\s+(\d+)', (HERE.parent / 'obj/TTICHS.H').read_text())}


def main():
    new, ref = PE(HERE.parent / 'out/ttichs.DLL'), PE(HERE.parent / 'ref/TTICHS.DLL')
    (b, _), (a, calls) = listing(new), listing(ref)
    base = new.base + new.section('CODE')[1]
    pub = {base + o: n for (s, o), n in publics(HERE.parent / 'out/TTICHS.MAP').items() if s == 1}
    text = lambda rows: [key(t) for _, t, _ in rows]
    # Both have the functions in the same order: pair them up, best match first in line.
    ours = [(pub[x], r) for x, r in sorted(split(b, pub).items())]
    exports = {base + int(x, 16) for x in EXTRA}
    if len(a) == len(b): calls, exports = set(), set(pub)   # same layout: the built one's names hold for both
    theirs = [r for _, r in sorted(split(a, calls | exports | {base}).items())]
    n, m = len(ours), len(theirs)
    ratio = {}
    for i in range(n):
        for j in range(max(0, i - 14), min(m, i + 15)):
            x, y = text(ours[i][1]), text(theirs[j])
            s = difflib.SequenceMatcher(None, x, y, False)
            ratio[i, j] = s.ratio() * 2 - .4 if s.real_quick_ratio() > .3 else -1
    best = [[0.0] * (m + 1) for _ in range(n + 1)]
    for i in range(n - 1, -1, -1):
        for j in range(m - 1, -1, -1):
            best[i][j] = max(best[i + 1][j], best[i][j + 1], best[i + 1][j + 1] + ratio.get((i, j), -1))
    pairs, i, j = [], 0, 0
    while i < n and j < m:
        if best[i][j] == best[i + 1][j + 1] + ratio.get((i, j), -1): pairs.append((ours[i], theirs[j])); i += 1; j += 1
        elif best[i][j] == best[i + 1][j]: print(f'{ours[i][0]}: no counterpart'); i += 1
        else: print(f'original {theirs[j][0][0]:x}: no counterpart'); j += 1
    want = {w.rstrip('+'): w.endswith('+') for w in sys.argv[1:]}
    bad = 0
    for (name, x), y in pairs:
        s = difflib.SequenceMatcher(None, text(y), text(x), False)
        ops = [o for o in s.get_opcodes() if o[0] != 'equal']
        if ops: bad += 1
        if not want:
            if ops: print(f'{name:26} {len(ops):3} places  original {y[0][0]:x}, {len(y)} instructions; built {x[0][0]:x}, {len(x)}')
            continue
        if name not in want: continue
        if name in HIDDEN: print(f'{name}: not shown'); continue
        names = {z[0][0]: n for (n, _), z in pairs} | {o[0][0]: n for (n, o), _ in pairs if o[0][0] not in {z[0][0] for _, z in pairs}}
        mine = {o[0][0]: n for (n, o), _ in pairs}
        def show(r, names=names):
            m = re.match(r'push 0x([0-9a-f]{2,3})$', r[1])
            return (f'{r[0]:x} {r[1]}' + (f' {r[2]:x}' if r[2] and ' L' in r[1] else '')
                    + (' ' + names.get(r[2], '?') if 'FUNC' in r[1] else '') + (' ' + MSG.get(int(m[1], 16), '') if m else ''))
        print(f'==== {name}  original {y[0][0]:x}, built {x[0][0]:x}')
        for op, i1, i2, j1, j2 in s.get_opcodes():
            if op == 'equal':
                if want[name]: rows = y[i1:i2]
                else: rows = y[max(i1, i2 - 2):i2]
                for r in rows: print('      ' + show(r))
            else:
                for r in y[i1:i2]: print('  org ' + show(r))
                for r in x[j1:j2]: print('  our ' + show(r, mine))
    if not want: print(f'{bad} of {len(pairs)} functions differ; {len(a)} / {len(b)} instructions')


EXTRA = ['120', '3c5a', '2e06', 'e2e7']                 # functions that nothing calls directly: offsets in CODE
if __name__ == '__main__': main()
