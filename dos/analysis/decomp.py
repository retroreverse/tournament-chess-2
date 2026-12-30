"""Draft C from the disassembly of the game's code segment: symbolic execution of each basic block, then if/loop/switch
recovery.  decomp.py [funcnumber|offset ...]   A reading aid only; the sources in SRC/ are written by hand from it."""
import re, sys
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(Path(__file__).resolve().parent), str(HERE)]
import funcs, prepare
from ne import NE
sys.setrecursionlimit(20000)
import names
MSG = {int(b): a for a, b in re.findall(r'#define\s+(\w+)\s+(\d+)', (HERE / 'build/TTICHS.H').read_text('cp437'))}
DLL = HERE / 'ref/TTICHS.DLL'
DATA = NE(DLL).segs[2]['data']
SIG = dict(dfaAcqLock='ppiii', dfaAcqNPLock='pi', dfaSetBlk='p', outmlt='i', prfmlt='m*', strcpy='pp', setmbk='p', stzcpy='ppi',
  atol='p', sameas='pp', sprintf='pp*', dfaUpdate='p', clrmlt='', rawmsg='m', strlen='p', memset='pii', usroff='i', strcat='pp',
  rejectreq='', c2bcpy='ppi', dfaQuery='pii', samepatu='pp', rsp2read='pipp', parsin='', dfaGetAbsLock='plii', dfaAbs='',
  itemidx='pi', rstrin='', free='p', BTUPMT='ii', uacoff='i', today='', l2as='l', stgopt='m', sameto='pp', dfaDelete='',
  BTUMIL='ii', tolower='i', stp4cs='p', stlcpy='ppi', ncdate='i', itemcnt='p', dfaInsert='p', dfaQueryNP='i', spr='p*', onsys='p',
  numopt='mii', getMsgBlk='mpi', cofdat='i', alcdup='p', vsprintf='ppp', senddpk='ipipipp', dfaOpen='pip', dfaInsertDup='p',
  dfaClose='p', cnvd2s='pp', stdchk='p', shocst='pp*', dcdate='p', cnvs2d='p', strncpy='ppi', samein='pp', rsp2write='iipp',
  register_textvar='pp', register_module='p', register_agent='p', qroom='ii', pmlt='p', opnmsg='p', now='', nctime='i',
  instat='pi', hook_announce='p', haskey='p', gmdnam='p', globalcmd='p', dfsthn='', dfaRstBlk='', clsmsg='p', chropt='m',
  BTUOBA='i', BTUINJ='ii', BTUCLO='i', alcblok='ii', addannom='ppp', addanno='p', alczer='i', ptrblok='pi', injoth='')
DBG = 0
R16 = 'ax bx cx dx si di es bp sp ds ss cs'.split()


def N(n): return ('num', n & 0xffff)
def lin(e):
    if e[0] == 'num': return e[1], {}
    if e[0] == 'lin': return e[1], dict(e[2])
    return 0, {e: 1}
def mk(c, t):
    t = {k: v for k, v in t.items() if v & 0xffff}
    c &= 0xffff
    if not t: return ('num', c)
    if not c and len(t) == 1 and list(t.values()) == [1]: return next(iter(t))
    return ('lin', c, tuple(t.items()))
def add(a, b, s=1):
    ca, ta = lin(a); cb, tb = lin(b)
    for k, v in tb.items(): ta[k] = ta.get(k, 0) + s * v
    return mk(ca + s * cb, ta)
def mul(a, k):
    c, t = lin(a); return mk(c * k, {x: v * k for x, v in t.items()})
def sg(n, w=16):
    return n - 65536 if n > 0xff00 else n
def cs(k): k &= 0xffff; return k - 65536 if k > 0x7fff else k


NEG = dict(je='jne', jl='jge', jg='jle', jb='jae', ja='jbe', js='jns'); NEG.update({v: k for k, v in list(NEG.items())})


def shorten(rows):
    """jcc $+3; jmp X  is one conditional jump that did not reach."""
    out = []; i = 0
    while i < len(rows):
        r = rows[i]; m = re.match(r'(j\w+) 0x([0-9a-f]+)$', r[2])
        if m and m[1] in NEG and i + 1 < len(rows):
            q = rows[i + 1]; w = re.match(r'jmp 0x([0-9a-f]+)$', q[2])
            if w and int(m[2], 16) == q[0] + q[1]:
                out.append((r[0], r[1] + q[1], f'{NEG[m[1]]} 0x{w[1]}', '')); i += 2; continue
        out.append(r); i += 1
    return out


class Fn:
    def __init__(self, rows, starts, idx):
        rows = shorten(rows)
        self.rows = rows; self.starts = starts; self.idx = idx
        self.at = {r[0]: i for i, r in enumerate(rows)}
        self.tables = {}
        self.start = rows[0][0]
        self.epi = None
        texts = [r[2] for r in rows]
        k = len(rows) - 1
        while k >= 0 and texts[k] != 'retf': k -= 1
        while k > 0 and (texts[k - 1] in ('leave', 'pop ds', 'pop di', 'pop si', 'pop bp') or texts[k - 1].startswith('mov sp')): k -= 1
        self.epi = rows[k][0]; self.epi_i = k
        self.ptrargs = set(int(m[1], 16) for t in texts for m in [re.match(r'l[ed]s \w\w,DWORD PTR \[bp\+0x([0-9a-f]+)\]', t)] if m)
        self.extra = set()
        i = 0; seq = ['enter', 'push bp', 'mov bp,sp', 'push si', 'push di', 'push ds', 'mov ax,0x0', 'mov ds,ax']
        for q in seq:
            if rows[i][2].startswith(q) and (q != 'mov ax,0x0' or rows[i][3] == 'seg S3'): i += 1
        self.pend = rows[i][0]

    # -- blocks
    def split(self):
        lead = {self.start} | self.extra
        rows = self.rows
        for i, (a, n, t, note) in enumerate(rows[:self.epi_i]):
            m = re.match(r'(j\w+|loop) 0x([0-9a-f]+)$', t)
            if m: lead |= {int(m[2], 16), a + n}
            m = re.match(r'jmp WORD PTR cs:\[(\w+)([+-])0x([0-9a-f]+)\]', t)
            if m:
                base = int(m[2] + m[3], 16) & 0xffff; self.tables[a] = self.table(i, base)
                lead |= {x for _, x in self.tables[a]} | {a + n}
            if t == 'retf': lead.add(a + n)
        lead.add(self.epi)
        self.lead = sorted(x for x in lead if x in self.at and x <= self.epi)
        self.code = {}
        for i, l in enumerate(self.lead):
            e = self.at[self.lead[i + 1]] if i + 1 < len(self.lead) else self.at[self.epi]
            self.code[l] = rows[self.at[l]:e]

    def word(self, p): return CODE[p] | CODE[p + 1] << 8

    def table(self, i, base):
        rows = self.rows
        for j in range(i - 1, max(i - 14, 0), -1):
            t = rows[j][2]
            m = re.match(r'cmp bx,0x([0-9a-f]+)', t)
            if m:
                n = int(m[1], 16) + 1; low = 0
                for q in range(j - 1, j - 2, -1):
                    if rows[q][2] == 'dec bx': low = 1
                    mm = re.match(r'sub bx,0x([0-9a-f]+)', rows[q][2])
                    if mm: low = int(mm[1], 16)
                return [(k + low, self.word(base + 2 * k)) for k in range(n)]
            m = re.match(r'mov cx,0x([0-9a-f]+)', t)
            if m and rows[i - 2][2].startswith('loop') or (m and any(r[2].startswith('loop') for r in rows[j:i])):
                n = int(m[1], 16); b = int(re.match(r'mov bx,0x([0-9a-f]+)', rows[j + 1][2])[1], 16)
                self.scan = True
                return [(self.word(b + 2 * k), self.word(b + 2 * k + 2 * n)) for k in range(n)]
        raise ValueError(hex(rows[i][0]))

    # -- operands
    def operand(self, o, note, st, size=None):
        o = o.strip()
        if o in R16: return st.get(o, ('reg', o))
        if re.fullmatch(r'[abcd][lh]', o):
            r = o[0] + 'x'; v = st.get(r, ('reg', r))
            if o[1] == 'l':
                if v[0] == 'pair': return v[1]
                if v[0] in ('sx', 'zx'): return v[1]
                return ('byte', v)
            if v[0] == 'pair': return v[2]
            if v[0] == 'zx': return N(0)
            return ('hibyte', v)
        if re.fullmatch(r'0x[0-9a-f]+', o):
            if note: return ('seg', note) if 'seg' in note else ('num', int(o, 16))
            return N(int(o, 16))
        return self.mem(o, note, st, size)

    def mem(self, o, note, st, size):
        m = re.match(r'(?:(BYTE|WORD|DWORD) PTR )?(?:([cdes]s):)?(?:\[([^\]]+)\]|0x([0-9a-f]+))$', o)
        if not m: raise ValueError(o)
        size = {'BYTE': 1, 'WORD': 2, 'DWORD': 4}.get(m[1], size)
        base = N(0); space = m[2]; off = 0
        if m[4]: off = int(m[4], 16)
        else:
            for sign, part in re.findall(r'([+-]?)([^+-]+)', m[3]):
                if part.startswith('0x'): off += int(sign + part, 16)
                elif part == 'bp': space = space or 'ss'
                else: base = add(base, st.get(part, ('reg', part)))
        space = space or 'ds'
        if space == 'ds': return ('mem', 'ds', add(base, N(off)), size)
        if space == 'ss': return ('mem', 'ss', add(base, N(off)), size)
        if space == 'cs': return ('mem', 'cs', add(base, N(off)), size)
        es = st.get('es', ('reg', 'es'))
        if note and 'seg' not in note:
            nm, _, x = note.partition('+'); return ('mem', nm.lstrip('_'), add(base, N(off + int(x or 0))), size)
        return ('mem', 'far', far(es, add(base, N(off))), size)


def far(hi, lo):
    """Join a segment and an offset."""
    if hi[0] == 'hi':
        c, t = lin(lo)
        k = ('lo', hi[1])
        if t.get(k) == 1:
            del t[k]; return padd(hi[1], mk(c, t))
    if hi[0] == 'mem' and hi[3] == 2:
        c, t = lin(lo)
        for k in t:
            if k[0] == 'mem' and k[1] == hi[1] and k[3] == 2 and t[k] == 1 and add(hi[2], k[2], -1) == ('num', 2):
                t = dict(t); del t[k]; return padd(('mem', hi[1], k[2], 4), mk(c, t))
    if hi == ('reg', 'ds'):
        c, t = lin(lo)
        for k in t:
            if k[0] == 'cond' and t[k] == 1:
                q = dict(t); del q[k]; q = mk(c, q)
                return ('cond', k[1], far(hi, add(k[2], q)), far(hi, add(k[3], q)))
    if hi == ('reg', 'ds'): return ('addr', 'ds', lo)
    if hi == ('reg', 'ss'):
        return ('addr', 'ss', lo)
    if hi[0] == 'seg':
        s = hi[1].split()
        return ('addr', 'ds' if s == ['seg', 'S3'] else 'code' if s == ['seg', 'S2'] else s[0].lstrip('_').split('+')[0], lo)
    if hi[0] == 'num' and lo[0] == 'num': return ('long', hi[1] << 16 | lo[1])
    return ('far', hi, lo)


def padd(p, x):
    if x == ('num', 0): return p
    if p[0] == 'addr': return ('addr', p[1], add(p[2], x))
    if p[0] == 'padd': return padd(p[1], add(p[2], x))
    return ('padd', p, x)


def local(n):
    n = cs(n); return f'a{n:x}' if n > 0 else f'v{-n:x}'


def string(off):
    if off < 0x6b2: return None
    e = DATA.find(b'\0', off)
    s = DATA[off:e].decode('latin1')
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('\33', '\\33').replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t') + '"'


def hx(n): return str(sg(n))


def terms(t):
    out = ''
    for k, v in t:
        v = cs(v); s = P(k, 9)
        out += ('-' if v < 0 else '+' if out else '') + (s if abs(v) == 1 else f'{s}*{abs(v)}')
    return out


def lv(space, a, size):
    """Name of a memory operand."""
    c, t = lin(a)
    n = names.lvalue(space, c, t, size, P)
    if n: return n
    return f'{space}_{c:x}' + (f'[{terms(t.items())}]' if t else '')


def flags(e):
    """x->flags&ISGCSU and the like, tested in halves."""
    if e[0] == 'bin' and e[1] == '|' and e[2][0] == 'bin' and e[3][0] == 'bin' and e[2][1] == e[3][1] == '&':
        a, x = e[2][2:]; b, y = e[3][2:]
        if x[0] == y[0] == 'num' and a[0] == 'mem': return P(a[:3] + (4,), 9) + '&' + BIT.get(x[1] | y[1] << 16, hex(x[1] | y[1] << 16))
    if e[0] == 'bin' and e[1] == '&' and e[3][0] == 'num': 
        s = P(e[2], 9)
        if s.endswith(('->flags', '->ansifl')) and not s.startswith('ses') : return s + '&' + (BIT.get(e[3][1]) if 'flags' in s else 'ANSON')
        if s == 'ses->flags': return s + '&LISTING'
    return None


BIT = {0x800000: 'ISGCSU', 0x40: 'MASTER', 1: 'NOINJO', 2: 'INJOIP'}


def P(e, prec=0):
    k = e[0]
    if k == 'bin' and flags(e): return '(' + flags(e) + ')' if prec else flags(e)
    if k == 'lin' and e[1] == 1 and len(e[2]) == 1 and e[2][0][1] == 1 and e[2][0][0][0] == 'bin' and e[2][0][0][1] == 'sbb': return '!' + P(lin(e[2][0][0][3])[1] and next(iter(lin(e[2][0][0][3])[1])), 9)
    if k == 'num': return hx(e[1])
    if k == 'long': return 'NULL' if e[1] == 0 else f'{e[1]}L' if e[1] < 1 << 31 else f'{e[1] - (1 << 32)}L'
    if k == 'reg': return names.reg.get(e[1], e[1])
    if k == 'msg':
        x = e[1]
        if x[0] == 'cond': return P(('cond', x[1], ('msg', x[2]), ('msg', x[3])))
        c, t = lin(x)
        if x[0] == 'num' or x[0] == 'lin':
            q = c if c in MSG else c + 1
            return MSG[q] + ('' if q == c else '-1') + (('' if terms(t.items())[0] == '-' else '+') + terms(t.items()) if t else '')
        return P(x)
    if k == 'seg': return f'SEG({e[1]})'
    if k == 'lin':
        s = terms(e[2]); c = cs(e[1])
        if c > 0 and s[0] == '-': s = f'{c}{s}'; c = 0
        if c: s += f'{c:+d}'
        return f'({s})' if prec else s
    if k == 'mem':
        if e[1] == 'far':
            p = e[2]; off = N(0)
            if p[0] == 'padd': p, off = p[1], p[2]
            if p[0] == 'addr': return lv(p[1], p[2], e[3])
            n = names.deref(e[2], e[3], P, lin)
            if n: return n[0]
            return f'{P(p, 9)}->q{P(off)}'
        return lv(e[1], e[2], e[3])
    if k == 'addr':
        c, t = lin(e[2])
        if e[1] == 'ds' and not t and string(c): return string(c)
        if e[1] == 'code': return names.func(c)
        n = names.lvalue(e[1], c, t, None, P)
        return n or f'&{e[1]}_{c:x}' + (f'[{terms(t.items())}]' if t else '')
    if k == 'padd':
        n = names.deref(e, None, P, lin)
        return n[0] if n else f'({P(e[1], 9)}+{P(e[2])})'
    if k == 'far': return f'MK({P(e[1])},{P(e[2])})'
    if k == 'lo' and e[1][0] in ('call', 'tmp'): return P(e[1], prec)
    if k in ('lo', 'hi', 'byte', 'hibyte'): return f'{k.upper()}({P(e[1])})'
    if k == 'sx': return P(e[1], prec)
    if k == 'zx' or k == 'byte': return P(e[1], prec)
    if k == 'sxl': return f'(long){P(e[1], 9)}'
    if k == 'pair': return f'PAIR({P(e[1])},{P(e[2])})'
    if k == 'bin': return f'({P(e[2], 9)}{e[1]}{P(e[3], 9)})'
    if k == 'un': return f'{e[1]}{P(e[2], 9)}'
    if k == 'call' and names.pointer(e, P): return names.pointer(e, P)
    if k == 'call' and e[1].startswith('dfa'):
        v = [P(x) for x in e[2]]; n = e[1]
        op = {5: 'EQ', 8: 'GT', 12: 'LO', 13: 'HI', 6: 'NX', 7: 'PR'}
        if n == 'dfaAcqLock':
            o = op[int(v[3])]; return f'dfaAcq{o}({v[0]},{v[2]})' if o in ('LO', 'HI') else f'dfaAcq{o}({v[0]},{v[1]},{v[2]})'
        if n == 'dfaAcqNPLock': return f'dfaAcq{op[int(v[2])]}({v[0]})'
        if n == 'dfaQueryNP': return 'dfaQueryNX()' if v[0] == '56' else 'dfaQueryPR()'
        if n == 'dfaQuery': return {55: 'dfaQueryEQ({0},{1})', 58: 'dfaQueryGT({0},{1})', 62: 'dfaQueryLO({1})', 63: 'dfaQueryHI({1})'}[int(v[2])].format(*v)
        if n == 'dfaGetAbsLock': return f'dfaAbsRec({v[0]},{v[2]})' if v[1] == 'dfaAbs()' else f'dfaGetAbs({v[0]},{v[1]},{v[2]})'
    if k == 'call' and e[1] == 'dfaAcqNPLock': pass
    if k == 'call': return f'{e[1]}({",".join(P(x) for x in e[2])})'
    if k == 'cond': return f'({C(e[1], True)} ? {P(e[3])} : {P(e[2])})'
    if k == 'tmp': return e[1]
    return repr(e)


def C(c, neg=False, inner=False):
    """Print a condition tuple (op, a, b)."""
    if c[0] in ('&&', '||'):
        op = c[0]
        if neg: op = '&&' if op == '||' else '||'
        return ('(%s)' if inner else '%s') % f' {op} '.join(C(x, neg, True) for x in c[1])
    if c[0] == '!': return C(c[1], not neg, inner)
    op, a, b = c
    if neg: op = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>', '<u': '>=u', '>=u': '<u', '>u': '<=u', '<=u': '>u'}.get(op, '!' + op)
    if b == ('num', 0) and op in ('==', '!='):
        return ('!' if op == '==' else '') + P(a, 9)
    return f'{P(a, 9)} {op} {P(b, 9)}'


JCC = dict(je='==', jne='!=', jl='<', jge='>=', jg='>', jle='<=', jb='<u', jae='>=u', ja='>u', jbe='<=u')
PROTO = {}


def uses(e, pred):
    if not isinstance(e, tuple): return False
    if pred(e): return True
    return any(uses(x, pred) for x in e[1:] if isinstance(x, tuple))


class Block:
    def __init__(s): s.stmts = []; s.cond = None; s.t = None; s.f = None; s.sw = None; s.ret = False


class Exec(Fn):
    def run(self):
        while True:
            self.split(); self.livein(); self.edges = {}; self.dead = set(); self.blocks = {}; self.entry = {self.start: ({}, [])}
            try: self.sweep(); return
            except Retry as r:
                assert r.args[0] not in self.lead, hex(r.args[0]); self.extra.add(r.args[0])

    def succ(self, l):
        rows = self.code[l]
        if not rows: return [self.next(l)]
        a, n, t, note = rows[-1]
        m = re.match(r'(j\w+|loop) 0x([0-9a-f]+)$', t)
        if m: return ([int(m[2], 16)] + ([] if m[1] == 'jmp' else [a + n]))
        if a in self.tables: return sorted({x for _, x in self.tables[a]})
        if t == 'retf': return []
        return [a + n]

    def livein(self):
        """Registers a block reads before writing."""
        use = {}; deff = {}
        for l, rows in self.code.items():
            u = set(); d = set()
            for a, n, t, note in rows:
                r, w = self.rw(t)
                u |= r - d; d |= w
            use[l], deff[l] = u, d
        use[self.epi] = {'i': {'ax'}, 'p': {'ax', 'dx'}}.get(self.retval, set()); deff[self.epi] = set()
        self.live = {l: set(use[l]) for l in self.lead}
        ch = True
        self.preds = {l: [] for l in self.lead}
        for l in self.lead:
            if l == self.epi: continue
            for s in self.succ(l): self.preds.setdefault(s, []).append(l)
        # the value returned
        self.returns = names is not None and self.start in getattr(names, 'RET', {}) and names.RET[self.start] or None
        while ch:
            ch = False
            for l in reversed(self.lead):
                if l == self.epi: continue
                o = set().union(*[self.live[s] for s in self.succ(l) if s in self.live])
                n = use[l] | (o - deff[l])
                if n - self.live[l]: self.live[l] |= n; ch = True

    @staticmethod
    def rw(t):
        op, _, rest = t.partition(' ')
        regs = lambda s: {x if x in R16 else x[0] + 'x' for x in re.findall(r'\b(?:ax|bx|cx|dx|si|di|es|[abcd][lh])\b', s)}
        if op == 'call': return set(), {'ax', 'bx', 'cx', 'dx', 'es'}
        if op == 'cwd': return {'ax'}, {'dx'}
        if op == 'cbw': return {'ax'}, {'ax'}
        if op == 'loop': return {'cx'}, {'cx'}
        if op in ('imul', 'idiv', 'mul', 'div') and ',' not in rest: return regs(rest) | {'ax'} | ({'dx'} if 'div' in op else set()), {'ax', 'dx'}
        if op == 'les':
            a, b = rest.split(',', 1); return regs(b), {a, 'es'}
        if op == 'xor' or op == 'sub':
            a, b = rest.split(',', 1)
            if a == b: return set(), regs(a) if a in R16 else set()
        if op in ('mov', 'lea', 'pop'):
            a, _, b = rest.partition(',')
            if '[' not in a and ':' not in a: return regs(b), (regs(a) if a in R16 else set()) if op != 'pop' else regs(a)
            return regs(a) | regs(b), set()
        if op in ('push', 'cmp', 'test'): return regs(rest), set()
        a = rest.split(',')[0]
        return regs(rest), regs(a) if a in R16 else set()

    def next(self, l):
        return self.lead[self.lead.index(l) + 1]

    def sweep(self):
        for l in self.lead:
            if l == self.epi: continue
            b = self.blocks[l] = Block()
            pend = self.edges.get(l, [])
            if l in self.entry: st, stack = {}, []
            elif not pend: st, stack = {}, []       # only reached backwards
            else:
                last = pend[-1]
                stack = last[2]
                st = {}
                multi = len(self.preds[l]) > 1
                for src, s, k in pend:
                    if k != stack: self.dup(src, l, s, k)
                tern = self.ternary(l) if multi and all(k == stack for _, _, k in pend) else None
                if not multi: st = dict(last[1])
                elif tern: st = tern
                else:
                    ok = [s for src, s, k in pend if k == stack]
                    back = any(p >= l for p in self.preds[l])
                    for r in R16:
                        vals = {s.get(r, ('reg', r)) for s in ok}
                        if len(vals) == 1 and not back: st[r] = vals.pop()
                        elif r in self.live[l] and r in ('ax', 'bx', 'cx', 'dx', 'si', 'di'):
                            for src, s, k in pend:
                                if k != stack: continue
                                v = s.get(r, ('reg', r))
                                if v != ('reg', r): self.blocks[src].stmts.append(('set', ('reg', r), v))
                            st[r] = ('reg', r)
            for i in b.stmts: pass
            st, stack = self.block(b, self.code[l], st, list(stack))
            self.finish(b, l, st, stack)

    def ternary(self, l):
        ps = sorted(set(self.preds[l]))
        if len(ps) != 2: return None
        A, B = ps
        if B < A or l in ps or any(p not in self.blocks for p in ps) or self.next(B) != l: return None
        ba, bb = self.blocks[A], self.blocks[B]
        dead = getattr(self, 'dead', set())
        if ba.stmts or bb.stmts or ba.cond or bb.cond or A in dead or B in dead: return None
        i = self.lead.index(A) - 1
        if i < 0 or self.next(A) != B: return None
        while i > 0 and not self.blocks[self.lead[i]].stmts and self.blocks[self.lead[i]].cond and self.lead[i] not in dead \
            and self.preds[self.lead[i]] and all(self.lead.index(p) < i and self.blocks[p].cond for p in self.preds[self.lead[i]]) \
            and not {self.blocks[self.lead[i]].t} - {A, B, self.lead[i + 1]} - {self.lead[x] for x in range(i, self.lead.index(A))} \
            and all({self.blocks[p].t, self.blocks[p].f} <= {A, B} | set(self.lead[self.lead.index(p):self.lead.index(A)]) for p in self.preds[self.lead[i]]): i -= 1
        H = self.lead[i]; bh = self.blocks[H]
        if not bh.cond or not self.preds[A] or not self.preds[B]: return None
        span = self.lead[i:self.lead.index(A)]
        if not set(self.preds[A]) | set(self.preds[B]) <= set(span): return None
        self.order = self.lead
        c, T, k = self.chain(i, self.lead.index(A), sub=False)
        if self.lead[k] != span[-1] or T not in (A, B): return None
        if T == A: return None
        sa = next(s for q, s, _ in self.edges[l] if q == A); sb = next(s for q, s, _ in self.edges[l] if q == B)
        st = {}
        for r in R16:
            x, y = sa.get(r, ('reg', r)), sb.get(r, ('reg', r))
            if x == y: st[r] = x
            elif r in self.live[l]: st[r] = ('cond', c, y, x)
        self.dead = dead | set(span[1:]) | {A, B}
        bh.cond = None; bh.f = None; bh.t = l; self.preds[l] = [H]
        return st

    def dup(self, src, l, st, stack):
        """The jump src->l leaves arguments on the stack: finish the call here."""
        b = self.blocks[src]; st = dict(st); stack = list(stack)
        for guard in range(8):
            rows = self.code[l]; pre = []
            for i, r in enumerate(rows):
                if re.match(r'j|loop', r[2]): break
                st, stack = self.block(b, [r], st, stack); DBG and print(r, stack)
                if self.epi == r[0] + r[1] and not stack: self.retarget(b, l, self.epi, src, st); b.axret = st.get('ax', ('reg', 'ax')); b.dxret = st.get('dx', ('reg', 'dx')); return
                if not stack and (i + 1 == len(rows) or not (rows[i + 1][2].startswith(('add sp', 'pop cx')))):
                    # settled only when the result is used or not needed
                    nxt = r[0] + r[1]
                    if nxt not in self.lead: raise Retry(nxt)
                    self.retarget(b, l, nxt, src, st); return
            if len(self.succ(l)) != 1:
                b.stmts.append(('note', f'stack jump into {l:04x}')); return
            l = self.succ(l)[0]
        raise ValueError

    def retarget(self, b, l, nxt, src, st):
        b.t = nxt
        self.preds[nxt].append(src)
        if nxt not in self.blocks: self.edges.setdefault(nxt, []).insert(0, (src, st, []))

    def flush(self, b, st, pred):
        """Values read from memory about to change: keep them in named temporaries."""
        for r in ('ax', 'bx', 'cx', 'dx', 'si', 'di', 'es'):
            v = st.get(r)
            if v and v[0] not in ('num', 'reg', 'tmp') and uses(v, pred):
                if r in ('es',): continue
                b.stmts.append(('set', ('reg', r), v)); st[r] = ('reg', r)

    def store(self, b, st, dst, v):
        if dst[0] == 'mem':
            # two halves of a long
            if b.stmts and b.stmts[-1][0] == 'set':
                d2, v2 = b.stmts[-1][1:]
                if d2[0] == 'mem' and d2[3] == 2 and dst[3] == 2 and d2[1] == dst[1]:
                    w = None
                    if dst[1] != 'far' and add(d2[2], dst[2], -1) == ('num', 2): w = ('mem', dst[1], dst[2], 4)
                    if dst[1] == 'far':
                        p, q = d2[2], dst[2]
                        pb, po = (p[1], p[2]) if p[0] == 'padd' else (p, N(0))
                        qb, qo = (q[1], q[2]) if q[0] == 'padd' else (q, N(0))
                        if pb == qb and add(po, qo, -1) == ('num', 2): w = ('mem', 'far', q, 4)
                    if w:
                        j = far(v2, v)
                        if j[0] != 'far' and (j[0] != 'long' or j[1] == 0 and dst[1] == 'x'):
                            b.stmts[-1] = ('set', w, j); return
            self.flush(b, st, lambda e: e[:3] == dst[:3])
        b.stmts.append(('set', dst, v))

    def setreg(self, b, st, r, v):
        if r in R16:
            if v[0] != 'num': pass
            for o in R16:
                if o != r and o in st and uses(st[o], lambda e: e == ('reg', r)):
                    if o not in ('es', 'ds', 'ss'):
                        b.stmts.append(('set', ('reg', o), st[o])); st[o] = ('reg', o)
            st[r] = v
        else:
            x = r[0] + 'x'; o = st.get(x, ('reg', x))
            lo, hi = (o[1], o[2]) if o[0] == 'pair' else (('byte', o), ('hibyte', o))
            if r[1] == 'l': st[x] = ('pair', v, hi)
            else:
                st[x] = ('zx', lo) if v == ('num', 0) else ('pair', lo, v)

    def block(self, b, rows, st, stack):
        G = lambda o, note='', size=None: self.operand(o, note, st, size)
        for a, n, t, note in rows:
            op, _, rest = t.partition(' ')
            if a < self.pend: continue
            if op in ('nop', 'leave'): continue
            if op == 'push':
                if rest == 'cs': continue
                if rest == 'ds': stack.append(('reg', 'ds'))
                else: stack.append(G(rest, note, 2))
            elif op == 'pop':
                if a >= self.epi: continue
                if stack: v = stack.pop()
                else: v = ('reg', rest)
                if v[0] == 'junk': continue
                self.setreg(b, st, rest, v)
            elif op == 'mov':
                d, s = rest.split(',', 1)
                size = 1 if re.fullmatch('[abcd][lh]', s) or re.fullmatch('[abcd][lh]', d) else 2
                isreg = re.fullmatch(r'[a-ds][xilh]|di|[ed]s', d)
                v = G(s, note if not isreg or 'PTR' in s or ':' in s or 'seg' in note else '', size)
                if isreg:
                    if d == 'ds': continue
                    self.setreg(b, st, d, v)
                else:
                    dst = G(d, '' if 'seg' in note else note, size)
                    if dst[3] == 1 and v[0] == 'num': v = ('num', v[1] & 255)
                    self.store(b, st, dst, v)
            elif op == 'lea':
                d, s = rest.split(',', 1); m = self.mem(s, note, st, 2); self.setreg(b, st, d, m[2])
            elif op == 'les':
                d, s = rest.split(',', 1); m = G(s, note, 4)
                self.setreg(b, st, d, ('lo', m)); st['es'] = ('hi', m)
            elif op == 'call':
                st, stack = self.call(b, t, note, st, stack)
            elif op in ('add', 'sub') and rest.startswith('sp,'):
                n = int(rest[3:], 16) // 2
                while n and stack and stack[-1][0] == 'junk': stack.pop(); n -= 1
            elif op in ('add', 'sub', 'adc', 'sbb'):
                d, s = rest.split(',', 1)
                x = G(d, note, 2)
                if d == s and op == 'sub': v = N(0)
                else:
                    y = G(s, note, x[3] if x[0] == 'mem' else 2)
                    if op in ('adc', 'sbb'): v = ('bin', op, x, y)
                    else: v = add(x, y, 1 if op == 'add' else -1) if not (x[0] in ('byte',)) else ('bin', '+' if op == 'add' else '-', x, y)
                if d in R16 or re.fullmatch('[abcd][lh]', d): self.setreg(b, st, d, v)
                elif x[0] == 'mem' and v[0] != 'num':
                    self.flush(b, st, lambda e: e[:3] == x[:3]); b.stmts.append(('op', {'add': '+=', 'sub': '-=', 'adc': '+c=', 'sbb': '-c='}[op], x, y))
                st['f'] = (v, N(0))
            elif op in ('inc', 'dec'):
                x = G(rest, note, 2)
                if rest in R16: self.setreg(b, st, rest, add(x, N(1), 1 if op == 'inc' else -1))
                elif re.fullmatch('[abcd][lh]', rest): self.setreg(b, st, rest, add(x, N(1), 1 if op == 'inc' else -1))
                else: self.flush(b, st, lambda e: e[:3] == x[:3]); b.stmts.append(('op', '++' if op == 'inc' else '--', x, None))
                st['f'] = (st.get(rest, x), N(0))
            elif op in ('shl', 'sar', 'shr') :
                d, s = rest.split(',', 1); x = G(d, note, 2); y = G(s, '', 2)
                v = mul(x, 1 << y[1]) if op == 'shl' and y[0] == 'num' else ('bin', {'shl': '<<', 'sar': '>>', 'shr': '>>u'}[op], x, y)
                if d in R16 or len(d) == 2: self.setreg(b, st, d, v)
                else: b.stmts.append(('op', {'shl': '<<=', 'sar': '>>=', 'shr': '>>u='}[op], x, y))
                st['f'] = (v, N(0))
            elif op in ('and', 'or', 'xor'):
                d, s = rest.split(',', 1); x = G(d, note, 2); y = G(s, note, x[3] if x[0] == 'mem' else 2)
                if d == s:
                    if op == 'xor': self.setreg(b, st, d, N(0))
                    else: st['f'] = (x, N(0))
                    if op == 'xor': st['f'] = (N(0), N(0))
                    continue
                if op == 'xor' and y == ('sgn', x): self.setreg(b, st, d, ('abs1', x)); continue
                v = ('bin', {'and': '&', 'or': '|', 'xor': '^'}[op], x, y)
                if d in R16 or len(d) == 2:
                    if x[0] == 'hi' and y[0] == 'hi' and op == 'or': pass
                    self.setreg(b, st, d, v)
                else: b.stmts.append(('op', v[1] + '=', x, y))
                st['f'] = (v, N(0))
            elif op == 'cmp':
                d, s = rest.split(',', 1); x = G(d, note, 1 if len(s) == 2 and s[1] in 'lh' else 2); y = G(s, note, x[3] if x[0] == 'mem' else 1 if len(d) == 2 and d[1] in 'lh' else 2)
                st['f'] = (x, y)
            elif op == 'test':
                d, s = rest.split(',', 1); x = G(d, note, 2); y = G(s, '', 2); st['f'] = (('bin', '&', x, y), N(0))
            elif op == 'cbw':
                x = st.get('ax', ('reg', 'ax')); st['ax'] = ('sx', x[1] if x[0] == 'pair' else ('byte', x))
            elif op == 'cwd':
                x = st.get('ax', ('reg', 'ax')); st['dx'] = ('sgn', x)
            elif op == 'neg': x = G(rest, note, 2); self.setreg(b, st, rest, mul(x, -1)); st['f'] = (x, N(0))
            elif op == 'not': self.setreg(b, st, rest, ('un', '~', G(rest, note, 2)))
            elif op == 'xchg':
                d, s = rest.split(','); x, y = G(d), G(s); st[d], st[s] = y, x
            elif op in ('imul', 'idiv', 'mul', 'div'):
                p = rest.split(',')
                if len(p) == 3 or len(p) == 2:
                    x = G(p[-2], note, 2); y = G(p[-1], '', 2)
                    self.setreg(b, st, p[0], mul(x, y[1]) if y[0] == 'num' else ('bin', '*', x, y))
                else:
                    x = st.get('ax', ('reg', 'ax')); y = G(rest, note, 2)
                    if 'mul' in op: st['ax'] = mul(x, y[1]) if y[0] == 'num' else ('bin', '*', x, y); st['dx'] = ('bin', '*hi', x, y)
                    else: st['ax'] = ('bin', '/', x, y); st['dx'] = ('bin', '%', x, y)
            elif op[0] == 'j' or op == 'loop' or op == 'retf': pass
            else: b.stmts.append(('note', f'?? {a:04x} {t}'))
            if op in ('sub',) and False: pass
            v = st.get('ax')
            if v and v[0] == 'lin':
                d = dict(v[2])
                if v[1] == 0 and len(d) == 2:
                    for k, c in d.items():
                        if k[0] == 'abs1' and c == 1 and any(q[0] == 'sgn' for q in d): st['ax'] = ('call', 'abs', (k[1],))
        return st, stack

    def prologue(self, t, note):
        return t in ('push bp', 'mov bp,sp', 'push si', 'push di', 'push ds') and self.pro(t) or t.startswith('enter') or \
            (t.startswith('mov ax,') and note == 'seg S3') or t == 'mov ds,ax'

    def pro(self, t):
        return True

    def call(self, b, t, note, st, stack):
        m = re.match(r'call 0x([0-9a-f]+)$', t); pops = None
        after = self.after
        if note: name = note.lstrip('_').split()[0]
        elif m: name = names.func(int(m[1], 16)) if names else f'f_{int(m[1], 16):04x}'
        else: name = 'CALL[' + t + ']'
        if name in ('F_LXMUL@', 'F_LDIV@', 'F_LMOD@', 'F_LUDIV@', 'F_LUMOD@', 'F_LXURSH@', 'F_LXLSH@', 'F_LXRSH@'):
            ax, bx, cx, dx = (st.get(r, ('reg', r)) for r in ('ax', 'bx', 'cx', 'dx'))
            if name == 'F_LXMUL@': x, y = lng(dx, ax), lng(cx, bx); o = '*'
            elif 'SH@' in name: x, y = lng(dx, ax), ('byte', cx) if cx[0] != 'pair' else cx[1]; o = {'U': '>>u', 'L': '<<', 'R': '>>'}[name[4 if name != 'F_LXLSH@' else 4]] if name != 'F_LXURSH@' else '>>u'
            else:
                w = [stack.pop() for _ in range(4)]; x = lng(w[1], w[0]); y = lng(w[3], w[2]); o = {'F_LDIV@': '/', 'F_LMOD@': '%', 'F_LUDIV@': '/u', 'F_LUMOD@': '%u'}[name]
            v = ('bin', o, x, y); st = self.clobber(b, st); st['ax'], st['dx'] = ('lo', v), ('hi', v); return st, stack
        n = self.argwords(name, stack)
        args = []; take = stack[len(stack) - n:]; del stack[len(stack) - n:]
        words = take[::-1]
        sig = SIG.get(name) or PROTO.get(name) or (names.PROTO.get(name) if names else None)
        i = 0; k = 0
        while i < len(words):
            ty = None
            if sig is not None:
                ty = sig[k] if k < len(sig) and sig[k] != '*' and '*' not in sig[:k] else '*'
            two = ty in ('p', 'l')
            if not two and ty not in ('i', 'm') and i + 1 < len(words): two = self.ispair(words[i + 1], words[i])
            if two and i + 1 < len(words):
                args.append(far(words[i + 1], words[i]) if ty != 'l' else lng(words[i + 1], words[i])); i += 2
            else:
                w = words[i]
                args.append(('msg', w) if ty == 'm' and w[0] in ('num', 'lin', 'cond') else w); i += 1
            k += 1
        e = ('call', name, tuple(args))
        st = self.clobber(b, st)
        self.cnt = getattr(self, 'cnt', 0) + 1
        kind = names.pure(name) if names else name in ('ptrblok', 'usroff', 'uacoff')
        used = self.uses_result(self.pos_after(t))
        stack += [('junk',)] * n
        st = dict(st)
        if used:
            if kind:
                st['ax'] = ('lo', e); st['dx'] = ('hi', e)
            else:
                b.stmts.append(('call', e, self.cnt)); st['ax'] = ('lo', ('res', self.cnt, e)); st['dx'] = ('hi', ('res', self.cnt, e))
        else: b.stmts.append(('call', e, 0))
        return st, stack

    def clobber(self, b, st):
        st = dict(st)
        for r in ('ax', 'bx', 'cx', 'dx', 'es', 'f'): st.pop(r, None)
        return st

    def argwords(self, name, stack):
        """Number of argument words: the clean-up after the call says it."""
        i = self.cur
        t = []; k = i + 1
        while len(t) < 3 and k < len(self.rows):
            m = re.match(r'jmp 0x([0-9a-f]+)$', self.rows[k][2])
            if m and int(m[1], 16) in self.at: k = self.at[int(m[1], 16)]; continue
            t.append(self.rows[k][2]); k += 1
        t += [''] * 3
        m = re.match(r'add sp,0x([0-9a-f]+)', t[0])
        if m: return int(m[1], 16) // 2
        n = 0
        while n < 2 and t[n] == 'pop cx': n += 1
        return n

    def pos_after(self, t):
        i = self.cur + 1
        while i < len(self.rows):
            m = re.match(r'jmp 0x([0-9a-f]+)$', self.rows[i][2])
            if m and int(m[1], 16) in self.at and self.rows[self.at[int(m[1], 16)]][2].startswith(('add sp', 'pop cx')): i = self.at[int(m[1], 16)]
            if self.rows[i][2].startswith('add sp') or self.rows[i][2] == 'pop cx': i += 1
            else: break
        return i

    def uses_result(self, i):
        for _ in range(12):
            if i >= self.epi_i: return True if self.retval else False
            t = self.rows[i][2]
            r, w = self.rw(t)
            if 'ax' in r or 'dx' in r: return True
            if 'ax' in w: return False
            m = re.match(r'jmp 0x([0-9a-f]+)$', t)
            if m: i = self.at[int(m[1], 16)]; continue
            i += 1
        return False
    retval = False

    def ispair(self, hi, lo):
        if hi == ('reg', 'ds') or hi == ('reg', 'ss') or hi[0] == 'seg': return True
        if hi[0] == 'hi' or (hi[0] == 'num' and False): return True
        if hi[0] == 'mem':
            if hi[1] == 'ss' and hi[2][0] == 'num':
                o = cs(hi[2][1]) - 2; return o in self.ptrargs or lo[0] == 'mem' and hi[1:2] == lo[1:2] and lo[2] == N(o) and o < 0 and hi[2] in self.ptrloc
            f = far(hi, lo)
            return f[0] != 'far' and hi[1] != 'ss'
        return False
    ptrloc = ()

    def finish(self, b, l, st, stack):
        rows = self.code[l]
        t = rows[-1][2] if rows else ''; a = rows[-1][0] if rows else l; n = rows[-1][1] if rows else 0
        m = re.match(r'(j\w+|loop) 0x([0-9a-f]+)$', t)
        def edge(to, s=st, k=stack):
            if to == self.epi:
                b.axret = s.get('ax', ('reg', 'ax')); b.dxret = s.get('dx', ('reg', 'dx'))
                if b.cond and self.retval and b.axret != ('reg', 'ax'):
                    b.stmts.append(('set', ('reg', 'ax'), b.axret)); b.axret = ('reg', 'ax')
                return
            if to in self.blocks and [x for x in k if x[0] != 'junk'] and not b.cond:
                self.dup(l, to, s, list(k)); return
            if to in self.blocks:
                for r in self.live.get(to, ()):
                    v = s.get(r, ('reg', r))
                    if r in ('ax', 'bx', 'cx', 'dx', 'si', 'di') and v != ('reg', r): b.stmts.append(('set', ('reg', r), v))
                return
            self.edges.setdefault(to, []).append((l, dict(s), [x for x in k]))
        if a in self.tables:
            x = st.get('bx', ('reg', 'bx')); b.sw = (x, self.tables[a])
            for to in sorted({x for _, x in self.tables[a]}): edge(to)
        elif m and m[1] == 'jmp': b.t = int(m[2], 16); edge(b.t)
        elif m:
            f = st.get('f')
            op = JCC.get(m[1], m[1])
            if op in ('js', 'jns'): op = {'js': '<', 'jns': '>='}[op]
            b.cond = (op, *(f or (('reg', 'FLAGS'), ('num', 0)))); b.t = int(m[2], 16); b.f = a + n
            edge(b.t); edge(b.f)
        elif t == 'retf': b.ret = True
        else: b.t = a + n if rows else self.next(l); edge(b.t)

    # record the current row index for argwords
    after = 0
    _b = block
    def block(self, b, rows, st, stack):
        for r in rows:
            self.cur = self.at[r[0]]
            st, stack = self._b(b, [r], st, stack)
        return st, stack


STATE = {'1000': 'LINEWHITE', '2000': 'FULLWHITE', '3000': 'FULLBLACK', '4000': 'WAITWHITE', '5000': 'WAITBLACK', '6000': 'WAITEND',
         '10000': 'SYSMENU', '10100': 'SYSUSER', '10101': 'SYSEDIT', '10400': 'SYSRESET', '10500': 'SYSLOGON'}
PIECE = {0: 'EMPTY', 1: 'WPAWN', 2: 'WROOK', 3: 'WKNIGHT', 4: 'WBISHOP', 5: 'WQUEEN', 6: 'WKING', 11: 'BPAWN', 12: 'BROOK', 13: 'BKNIGHT', 14: 'BBISHOP',
         15: 'BQUEEN', 16: 'BKING'}


def tidy(L):
    ind = lambda x: len(x) - len(x.lstrip())
    i = len(L) - 1
    while i > 0:                                    # x=..; while (..x..) { ..; x++; }  ->  for
        m = re.match(r'( *)while \((.*)\) \{$', L[i]); a = re.match(r'( *)(\w+)=(.*);$', L[i - 1])
        if m and a and a[1] == m[1] and re.search(r'\b' + a[2] + r'\b', m[2]):
            e = next(q for q in range(i + 1, len(L)) if L[q] == m[1] + '}')
            st = L[e - 1].strip()
            if re.match(re.escape(a[2]) + r'(\+\+|--|\+=.*);$', st) and ind(L[e - 1]) == ind(L[i]) + 5:
                body = L[i + 1:e - 1]
                if body and re.match(r'L\w+:$', body[-1]):
                    g = body.pop()[:-1]; body = [x.replace(f'goto {g};', 'continue;') for x in body]
                L[i - 1:e + 1] = [f'{m[1]}for ({a[2]}={a[3]} ; {m[2]} ; {st[:-1]}) {{'] + body + [m[1] + '}']
        i -= 1
    out = []
    for x in L:
        x = re.sub(r'for \((\w+=[^;]*); (.*?) ; ', r'for (\1 ; \2 ; ', x)
        x = re.sub(r'(if|while) \(\((.*)\)\) \{', lambda m: f'{m[1]} ({m[2]}) {{' if bal(m[2]) else m[0], x)
        x = re.sub(r'([<>]=?)u ', r'\1 ', x)
        if 'substt' in x or 'state' in x: x = re.sub(r'\b(\d{4,5})\b', lambda m: STATE.get(m[1], m[1]), x)
        x = re.sub(r'args=&ss_\w+', 'va_start(args,message)', x)
        x = re.sub(r'(board\[[^\]]*\]\[[^\]]*\](?: ?[=!]= ?|=)|piece [!=]= )(\d+)\b', lambda m: m[1] + PIECE.get(int(m[2]), m[2]), x)
        x = re.sub(r'(st[zl]cpy\(.*),30\)', r'\1,UIDSIZ)', x)
        x = re.sub(r'\((\w+)->player,0,60', r'(\1->player,0,sizeof(struct player)', x)
        x = re.sub(r'\b(usaptr|othuap)(?=[,)])', r'\1->userid', x).replace('  ;', ' ;')
        if out:
            m = re.match(r' *(t\d+)=(.*);$', out[-1])
            if m and len(re.findall(r'\b' + m[1] + r'\b', x)) == 1 and sum(m[1] in y for y in L) == 2: out.pop(); x = re.sub(r'\b' + m[1] + r'\b', lambda _: m[2], x)
        out.append(x)
    i = 0
    while i + 5 < len(out):                         # if (c) { ax=A; } else { ax=B; } use(ax)
        g = [re.match(r, out[i + k]) for k, r in enumerate([r'( *)if \((.*)\) \{$', r' *ax=(.*);$', r' *\}$', r' *else \{$', r' *ax=(.*);$', r' *\}$'])]
        if all(g) and i + 6 < len(out) and len(re.findall(r'\bax\b', out[i + 6])) == 1:
            v = [MSG.get(int(y), y) if y.isdigit() and int(y) > 250 else y for y in (g[1][1], g[4][1])]
            out[i:i + 7] = [re.sub(r'\bax\b', lambda _: f'({g[0][2]} ? {v[0]} : {v[1]})', out[i + 6])]
        i += 1
    return out


def bal(s):
    d = 0
    for c in s:
        d += (c == '(') - (c == ')')
        if d < 0: return False
    return True


def flat(L):
    """else { if ... }  ->  else if ..."""
    ind = lambda x: len(x) - len(x.lstrip())
    i = len(L) - 1
    while i >= 0:
        if L[i].strip() == 'else {':
            k = ind(L[i]); j = next((q for q in range(i + 1, len(L)) if ind(L[q]) == k and L[q].strip() == '}'), None)
            top = [L[q].strip() for q in range(i + 1, j or i) if ind(L[q]) == k + 5]
            if j and top and top[0].startswith('if (') and not any(x.startswith('if (') for x in top[1:]) and all(x == '}' or x.startswith(('else {', 'else if (')) for x in top[1:]) \
                    and not any(L[q].startswith('L') for q in range(i + 1, j)):
                L[i:j + 1] = [' ' * k + 'else ' + L[i + 1].strip()] + [x[5:] for x in L[i + 2:j]]
        i -= 1
    return L


class Retry(Exception): pass


def lng(hi, lo):
    if hi[0] == 'sgn' and hi[1] == lo: return ('sxl', lo)
    f = far(hi, lo); return f


# ---- structure
class Out(Exec):
    def emit(self, retval=False):
        self.retval = retval; self.run(); self.lines = []
        self.simplify()
        self.order = [l for l in self.lead if l != self.epi and l not in self.dead]
        self.labels = set()
        self.body(0, len(self.order), 0, [], self.epi)
        # print labels only where used
        out = []
        for lab, ind, s in self.lines:
            if s is None:
                if lab in self.labels: out.append(f'L{lab:04x}:')
            elif s: out.append('     ' * ind + '     ' + s)
        return '\n'.join(tidy(flat(out)))

    def simplify(self):
        """Fold call results into their use."""
        for b in self.blocks.values():
            changed = True
            tail = [('cond', b.cond)] if b.cond else []
            for i, s in enumerate(list(b.stmts)):
                if s[0] == 'call' and s[2]:
                    b.stmts[i] = ('call', s[1], s[2])
        users = {}
        def count(e, where):
            if isinstance(e, tuple):
                if e and e[0] == 'res': users.setdefault(e[1], []).append(where); return
                for x in e: count(x, where)
        for l, b in self.blocks.items():
            for i, s in enumerate(b.stmts):
                for x in s[1:]: count(x, (l, i))
            if b.cond: count(b.cond, (l, 'c'))
            if b.sw: count(b.sw[0], (l, 'c'))
            if hasattr(b, 'axret') and self.retval: count(b.axret, (l, 'r'))
        self.users = users
        self.fold = {}
        for l, b in self.blocks.items():
            for i, s in enumerate(b.stmts):
                if s[0] == 'call' and s[2]:
                    u = users.get(s[2], [])
                    places = set(u)
                    if len(places) == 1 and next(iter(places))[0] == l and self.near(b, i, next(iter(places))[1]): self.fold[s[2]] = True
                    elif not places: self.fold[s[2]] = None
                    else: self.fold[s[2]] = False

    def near(self, b, i, j):
        """No other statement between the call and its use."""
        n = len(b.stmts) if j in ('c', 'r') else j
        return all(x[0] == 'call' and x[2] for x in b.stmts[i + 1:n])

    def sub(self, e):
        if isinstance(e, tuple):
            if e and e[0] == 'res': return self.sub(e[2]) if self.fold.get(e[1]) else ('tmp', f't{e[1]}')
            return tuple(self.sub(x) for x in e)
        return e

    def stmt(self, s):
        if s[0] == 'note': return f'/* {s[1]} */'
        if s[0] == 'call':
            if s[2] == 0 or self.fold.get(s[2]) is None: return P(self.sub(s[1])) + ';'
            if self.fold[s[2]]: return None
            return f't{s[2]}=' + P(self.sub(s[1])) + ';'
        if s[0] == 'set':
            return P(self.sub(s[1])) + '=' + P(self.sub(s[2])) + ';'
        if s[0] == 'op': return P(self.sub(s[2])) + s[1] + (P(self.sub(s[3])) if s[3] else '') + ';'

    def text(self, l, ind):
        self.lines.append((l, ind, None))
        for s in self.blocks[l].stmts:
            t = self.stmt(s)
            if t: self.lines.append((l, ind, t))

    def put(self, ind, s): self.lines.append((0, ind, s))

    def jump(self, to, src, ind, follow, loops):
        if to == self.epi:
            if follow == self.epi and not self.retval: return
            r = ''
            b = self.blocks[src]
            if self.retval and hasattr(b, 'axret'):
                if self.retval == 'p': r = '(' + P(self.sub(far(b.dxret, b.axret))) + ')'
                else: r = '(' + P(self.sub(b.axret)) + ')'
            self.put(ind, f'return{r};'); return
        if to == follow: return
        for brk, cont in loops[-1:]:
            if to == brk: self.put(ind, 'break;'); return
            if to in cont: self.put(ind, 'continue;'); return
        tb = self.blocks.get(to)
        if tb and tb.t == self.epi and not tb.cond and not any(self.stmt(x) for x in tb.stmts): return self.jump(self.epi, to, ind, None, loops)
        self.labels.add(to); self.put(ind, f'goto L{to:04x};')

    def isret(self, src): return self.retval

    def body(self, i, j, ind, loops, follow):
        """Blocks order[i:j]; after them control goes to follow."""
        O = self.order
        idx = lambda a: O.index(a) if a in O else len(O)
        while i < j:
            l = O[i]; b = self.blocks[l]
            # do-while / rotated loop: a later block in range jumps back here
            back = [k for k in range(i, j) if l in (self.blocks[O[k]].t,) and (k > i or self.blocks[O[k]].t == l) and (l, k) not in getattr(self, 'done', set())]
            if back:
                k = max(back); self.__dict__.setdefault('done', set()).update({(l, q) for q in back})
                end = O[k + 1] if k + 1 < len(O) else self.epi
                tb = self.blocks[O[k]]
                if tb.cond:
                    # condition block k (maybe preceded by pure conditions)
                    mark = len(self.lines)
                    self.put(ind, 'do {')
                    self.body(i, k, ind + 1, loops + [(end, {O[k]})], O[k])
                    self.text(O[k], ind + 1)
                    ct = C(self.sub(tb.cond))
                    pv = next((q for q in range(mark - 1, -1, -1) if self.lines[q][2]), None); la = self.lines[-1][2]
                    m = re.match(r'(\w+)(\+\+|--|\+=.*|-=.*);$', la or ''); 
                    if m and pv is not None and self.lines[pv][2].startswith(m[1] + '=') and re.search(r'\b' + m[1] + r'\b', ct):
                        self.lines[mark] = (0, ind, f'for ({self.lines[pv][2]} {ct} ; {la[:-1]}) {{'); self.lines[pv] = (0, 0, ''); self.lines[-1] = (0, 0, ''); self.put(ind, '}')
                    else: self.put(ind, f'}} while ({ct});')
                else:
                    self.put(ind, 'for (;;) {')
                    sv = tb.t; 
                    self.body(i, k + 1, ind + 1, loops + [(end, {l})], l)
                    self.put(ind, '}')
                i = k + 1; continue
            self.text(l, ind)
            nxt = O[i + 1] if i + 1 < j else follow
            if b.sw:
                i = self.switch(b, i, j, ind, loops, follow); continue
            if b.ret: self.put(ind, 'return;'); i += 1; continue
            if not b.cond:
                # while loop: jmp to a condition whose block jumps back to the next block
                ti = idx(b.t) if b.t != self.epi else None
                if ti is not None and i + 1 < ti < j:
                    ks = [k for k in range(ti, j) if self.blocks[O[k]].cond and self.blocks[O[k]].t == O[i + 1]]
                    if ks:
                        k = max(ks); end = O[k + 1] if k + 1 < len(O) else self.epi
                        self.__dict__.setdefault('done', set()).update({(O[i + 1], q) for q in ks})
                        if k == ti and not any(self.stmt(s) for s in self.blocks[O[k]].stmts):
                            self.put(ind, f'while ({C(self.sub(self.blocks[O[k]].cond))}) {{')
                            self.body(i + 1, k, ind + 1, loops + [(end, {O[k]})], O[k])
                            self.put(ind, '}')
                        else:
                            self.put(ind, 'while (/*cond at the end*/) {')
                            self.body(i + 1, ti, ind + 1, loops + [(end, {O[ti]})], O[ti])
                            self.put(ind, '/*cond:*/')
                            self.body(ti, k, ind + 1, loops + [(end, {O[ti]})], O[k])
                            self.text(O[k], ind + 1)
                            self.put(ind, f'}} /* while ({C(self.sub(self.blocks[O[k]].cond))}) */')
                        i = k + 1; continue
                if b.t != nxt or (b.t == self.epi and self.retval): self.jump(b.t, l, ind, nxt, loops)
                i += 1; continue
            # condition: gather short circuits
            i = self.cond(i, j, ind, loops, follow)

    def cond(self, i, j, ind, loops, follow):
        O = self.order
        idx = lambda a: O.index(a) if a in O else 10 ** 6
        l = O[i]; c = self.sub(self.blocks[l].cond); T = self.blocks[l].t; k = i
        # chain: following pure condition blocks
        c, T, k = self.chain(i, j)
        F = O[k + 1] if k + 1 < len(O) else self.epi
        ti = idx(T) if T != self.epi else (j if follow == self.epi else 10 ** 6)
        nxt = O[k + 1] if k + 1 < j else follow
        if k + 1 < ti <= j or (ti == 10 ** 6 and T == follow and k + 1 < j):
            if ti == 10 ** 6: ti = j
            # else part?
            lb = self.blocks[O[ti - 1]]
            join = None
            if not lb.cond and not lb.sw and lb.t is not None and not lb.ret:
                u = idx(lb.t) if lb.t != self.epi else (10 ** 6 if self.retval or follow != self.epi else j)
                if ti < u <= j: join = u
                elif lb.t == follow and ti < j: join = j
            loopback = [q for q in range(ti, j) if False]
            mark = len(self.lines)
            self.put(ind, f'if ({C(c, True)}) {{')
            if join:
                jl = O[join] if join < j else follow
                self.body(k + 1, ti, ind + 1, loops, jl)
                if not [x for x in self.lines[mark + 1:] if x[2]]:
                    self.lines[mark] = (0, ind, f'if ({C(c)}) {{'); 
                    self.body(ti, join, ind + 1, loops, jl); self.put(ind, '}'); return join
                self.put(ind, '}'); self.put(ind, 'else {')
                self.body(ti, join, ind + 1, loops, jl)
                self.put(ind, '}'); return join
            if 0:
                self.body(k + 1, ti, ind + 1, loops, jl)
                self.put(ind, '}'); self.put(ind, 'else {')
                self.body(ti, join, ind + 1, loops, jl)
                self.put(ind, '}'); return join
            self.body(k + 1, ti, ind + 1, loops, T)
            self.put(ind, '}'); return ti
        if T == nxt: self.put(ind, f'/* if ({C(c)}) nothing */'); return k + 1
        self.put(ind, f'if ({C(c)}) {{'); self.jump(T, O[k], ind + 1, None, loops); self.put(ind, '}')
        return k + 1

    def chain(self, i, j, sub=True):
        """Merge tests joined by && and ||: returns (condition to jump, target, last block)."""
        O = self.order
        S = self.sub if sub else (lambda x: x)
        if not sub: self.fold = {}
        pure = lambda k: not any(self.stmt(s) for s in self.blocks[O[k]].stmts) and self.blocks[O[k]].cond
        # nodes: list of (cond, T, F) reduced by short circuit rules
        nodes = [[S(self.blocks[O[i]].cond), self.blocks[O[i]].t, i, i]]
        k = i + 1
        while k < j and pure(k) and len(self.preds[O[k]]) >= 1: 
            nodes.append([S(self.blocks[O[k]].cond), self.blocks[O[k]].t, k, k]); k += 1
        inner = set()
        ch = True
        while ch:
            ch = False
            for x in range(len(nodes) - 1):
                a, b = nodes[x], nodes[x + 1]
                after = O[b[3] + 1] if b[3] + 1 < len(O) else self.epi
                # b entered only from a
                ps = [p for p in self.preds[O[b[2]]] if not (O[a[2]] <= p <= O[a[3]])]
                if ps: continue
                if a[1] == b[1]: nodes[x:x + 2] = [[self.join('||', a[0], b[0]), a[1], a[2], b[3]]]; ch = True; break
                if a[1] == after: nodes[x:x + 2] = [[self.join('&&', ('!', a[0]), b[0]), b[1], a[2], b[3]]]; ch = True; break
        return nodes[0][0], nodes[0][1], nodes[0][3]

    @staticmethod
    def join(op, a, b):
        def parts(x, neg=False):
            if x[0] == '!': return parts(x[1], not neg)
            if x[0] in ('&&', '||'):
                o = x[0]
                if neg: o = '&&' if o == '||' else '||'
                if o == op: return [('!', y) if neg else y for y in x[1]]
            return [('!', x) if neg else x]
        return (op, tuple(parts(a) + parts(b)))

    def switch(self, b, i, j, ind, loops, follow):
        O = self.order; x, tab = b.sw
        x = self.sub(x)
        if x[0] in ('lin', 'mem', 'call'):
            c, t = lin(x)
            if all(v % 2 == 0 for v in t.values()): x = mk(c // 2 if c < 32768 else (c - 65536) // 2, {q: v // 2 for q, v in t.items()}); x = add(x, N(min(v for v, _ in tab))) if c else x
        heads = sorted({t for _, t in tab}); 
        self.put(ind, f'switch ({P(x)}) {{')
        # end of the switch: the most common jump target after the last head
        from collections import Counter
        last = O.index(heads[-1]) if heads[-1] in O else j; cnt = Counter()
        for k in range(i + 1, last + 1):
            if k < len(O):
                t = self.blocks[O[k]].t
                if t is not None and not self.blocks[O[k]].cond and (t == self.epi or t > O[last]): cnt[t] += 1
        end = cnt.most_common(1)[0][0] if cnt else follow
        ei = O.index(end) if end in O else j
        if ei > j: ei = j
        hs = [O.index(h) for h in heads if h in O and O.index(h) < ei]
        for n, h in enumerate(hs):
            for v, t in tab:
                if t == O[h]: self.put(ind, f'case {hx(v)}:')
            q = hs[n + 1] if n + 1 < len(hs) else ei
            self.body(h, q, ind + 1, loops + [(end, loops[-1][1] if loops else set())], O[q] if q < len(O) else end)
        for v, t in tab:
            if t not in [O[h] for h in hs]: self.put(ind, f'case {hx(v)}: -> L{t:04x}'); self.labels.add(t)
        self.put(ind, '}')
        return ei


FS = funcs.functions(DLL, 2)
CODE = NE(DLL).segs[1]['data']
starts = {f[0][0]: i for i, f in enumerate(FS)}

def results():
    """Functions whose value some caller uses: 'i' or 'p'."""
    out = {}
    for f in FS:
        x = Fn.__new__(Out); Fn.__init__(x, f, starts, 0)
        for i, r in enumerate(x.rows):
            m = re.match(r'call 0x([0-9a-f]+)$', r[2])
            if m:
                x.cur = i; j = x.pos_after(''); x.retval = False
                if x.uses_result(j):
                    k = 'i'
                    if any(q[2].startswith('push dx') or q[2].startswith('mov es,dx') for q in x.rows[j:j + 2]): k = 'p'
                    t = int(m[1], 16); out[t] = 'p' if 'p' in (k, out.get(t)) else 'i'
    return out


if __name__ == '__main__':
    names.RET = {**results(), **names.RET}
    want = []
    for a in sys.argv[1:]:
        if a == '-v': continue
        if '-' in a: x, y = a.split('-'); want += range(int(x), int(y) + 1)
        else: want.append(int(a) if len(a) < 4 else starts[int(a, 16)])
    for i in want or range(len(FS)):
        f = FS[i]
        if i == 99: print('/* activation check: not shown */'); continue
        o = Out(f, starts, i); start = f[0][0]; names.enter(start)
        o.ptrargs |= {p for p, (n, t) in names.cur.items() if p > 0 and (t[0] == 'ptr' or t in ('long', 'ulong'))}
        o.ptrloc = [N(p + 2) for p, (n, t) in names.cur.items() if p < 0 and (t[0] == 'ptr' or t in ('long', 'ulong'))]
        print(f'/* ---- {i} {start:04x} */')
        rv = (names.RET.get(start) if names else None) or False
        try:
            body = o.emit(rv)
            print(names.HEAD[start] + '\n{')
            for d in names.LOCALS[start].split(';'):
                if d.strip(): print('     ' + d.strip().replace('ulong', 'unsigned long').replace('uint', 'unsigned') + ';')
            for r, n in names.REG[start].items(): print(f'     int {n};')
            print('\n' + body + '\n}\n')
        except Exception as e:
            import traceback; print('FAILED', repr(e)); 
            if '-v' in sys.argv: traceback.print_exc()
