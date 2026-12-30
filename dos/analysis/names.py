"""Names and types for decomp.py: records, shared variables, functions and their variables in TTICHS.DLL."""
import re
SIZE = dict(int=2, uint=2, short=2, long=4, ulong=4, char=1, va_list=4, ptr=4)
STRUCT = {}


def parse(decl):
    """'type name[2][3]' or 'type *name' -> (name, type)."""
    decl = decl.strip()
    m = re.match(r'((?:struct |unsigned )?\w+)\s*(\**)\s*(\w+)((?:\[\d+\])*)$', decl)
    t = m[1].replace('unsigned ', 'u').replace('struct ', '')
    t = ('struct', t) if m[1].startswith('struct') else t
    for _ in m[2]: t = ('ptr', t)
    for d in reversed(re.findall(r'\[(\d+)\]', m[4])): t = ('array', t, int(d))
    return m[3], t


def sizeof(t):
    if isinstance(t, str): return SIZE[t]
    if t[0] == 'ptr': return 4
    if t[0] == 'array': return sizeof(t[1]) * t[2]
    return STRUCT[t[1]][1]


def struct(name, text, at=None):
    off = 0; f = {}
    for d in text.split(';'):
        if not d.strip(): continue
        if d.strip()[0] == '@': off = int(d.strip()[1:], 16); continue
        n, t = parse(d); f[off] = (n, t); off += sizeof(t)
    STRUCT[name] = (f, off)


struct('game', 'int number; char white[30]; char black[30]; int status; char begun[10]; char last_date[10]; int board[8][8]; int turn;'
       'int moves; int castled[2][2]; int check[2]; char last_move[8]; int passed[2][2]; char last_time[10]; int draw; int unrated')
struct('move', 'char key[8]; int game; int number; char white[12]; char black[12]')
struct('player', 'char userid[30]; int games; ulong rating; int wins; int losses; int draws; int finished; ulong points; ulong lowest;'
       'int announce; int ansi; int scroll; int game')
struct('session', 'int game; int unused2; int side; int unused6; long position; int listing; int listed; char list_user[30]; int flags;'
       'char lines[4][250]; struct player player; int rip; int entering; char squares[20]')
struct('clgame', 'int number; char white[29]; int white_castled[2]; int white_check; char black[29]; int black_castled[2]; int black_check;'
       'char begun[8]; char last_date[8]; char last_time[8]; int board[8][8]; int turn; int moves; char last_move[7]; int unrated;'
       'int draw; int may_end; int over')
struct('clline', 'int number; char white[29]; char black[29]; int moves; char last_date[8]; char begun[8]; int turn')
struct('clmoves', 'int number; char white[160][10]; char black[160][10]; int moves')
struct('clscore', 'char userid[29]; ulong rating; int wins; int losses; int draws; int finished')
struct('user', 'ulong flags;@16;int state; int substt')
struct('usracc', 'char userid[30];@d0;char ansifl;@dc;short flags')
struct('saunam', '@2d;char suffix[40]')
STRUCT['module'] = ({}, 61); STRUCT['agent'] = ({}, 25); STRUCT['flddef'] = ({}, 12); STRUCT['DFAFILE'] = ({}, 1)

GLOB = {k: parse(v) for k, v in {
    0: 'struct module chess_module', 0x3d: 'struct agent chess_agent', 0x86: 'struct flddef game_fda[14]', 0x12e: 'struct flddef line_fda[7]',
    0x182: 'struct flddef score_fda[7]', 0x1d6: 'struct flddef scores_fda[2]', 0x1ee: 'struct flddef moves_fda[4]',
    0x22a: 'int loaded', 0x22c: 'char *piece_text[19]', 0x278: 'char *rated_text[2]', 0x280: 'char *line_text[8]', 0x2b0: 'char rip_digits[3]',
    0x2b3: 'struct game game', 0x3b5: 'struct move move', 0x3d9: 'struct player player', 0x416: 'struct clgame *client_record',
    0x41a: 'struct clline *client_line', 0x41e: 'struct clscore client_high[10]', 0x5b8: 'struct clmoves *client_moves',
    0x5bc: 'char *option_text[4]', 0x5cc: 'int chess_state', 0x5ce: 'struct DFAFILE *messages', 0x5d2: 'struct DFAFILE *game_file',
    0x5d6: 'struct DFAFILE *move_file', 0x5da: 'struct DFAFILE *player_file', 0x5de: 'struct session *sessions', 0x5e2: 'int max_games',
    0x5e4: 'int max_days', 0x5e6: 'int max_idle', 0x5e8: 'int min_moves', 0x5ea: 'int no_advert', 0x5ec: 'int no_turns', 0x5ee: 'int no_squares',
    0x5f0: 'char command_char[2]', 0x5f2: 'char edited[30]', 0x610: 'char *activation', 0x614: 'char *chess_key', 0x618: 'char client_text[150]',
    0x6ae: 'int *client_game'}.items()}
IMPORT = {k: parse(v) for k, v in {
    'usaptr': 'struct usracc *usaptr', 'othuap': 'struct usracc *othuap', 'usrptr': 'struct user *usrptr', 'othusp': 'struct user *othusp',
    'margv': 'char *margv[20]', 'rsptmp': 'char *rsptmp', 'prfbuf': 'char *prfbuf', 'input': 'char input[256]', 'namtmp': 'struct saunam *namtmp',
    'usrnum': 'int usrnum', 'othusn': 'int othusn', 'nterms': 'int nterms', 'margc': 'int margc', 'inplen': 'int inplen', 'status': 'int status',
    'clingo': 'int clingo', 'BTUX25': 'char bturno[9]', 'languages': 'char **languages'}.items()}

# offset: signature | locals in stack order | register=name
F = '''
0000 void init__ttichs(void) | int number
0286 void chess_status(void) |
02d1 GBOOL chess_logon(void) |
0477 void chess_finish(void) |
04c3 void chess_hangup(void) |
050d void chess_cleanup(void) |
068b void chess_delete(char *userid) |
06cc GBOOL chess_input(void) | int number; int temp; char userid[30]
256a void agent_read(int direction,struct saunam *dpknam) | char *name
2808 void agent_write(struct saunam *dpknam,uint length,char *value) | char *name; char *text; int number; int i
2e62 GBOOL global_command(void) | int number; int ansi; int language; char *command; struct player record
3b8b char *command_text(void) |
3b9c void clear_pieces(int side) | int col; int row; int odd
3cda void move_piece(int side) | int fromcol; int fromrow; int tocol; int torow; int mate; int castle; char letter; char action; char toletter; char fromletter; int check; char *text; char *tomate; int width; char key[8]
4a99 void show_info(void) | int i
4c48 void update_info(void) |
4cf5 void create_game(int number) | | cx=row dx=col
4ebc void draw_pieces(int number,int side) | int col; int row
5102 void show_screen(int number) |
521e void send_white(int number,int playing) |
52e7 void send_black(int number,int playing) |
53b0 void send_both(int number,int playing) |
54ac void send_waiting(int number) |
5578 void tell_game(int number,int except,int message,...) | va_list args; char *format; char *text
55fc void send_game(int number,int except,char *text) | int i
58ae void send_others(int number,char *text,int except,int except2) | int i
5b72 void tell_user(int message,...) | va_list args; char *format; char *text
5bf0 void show_text(char *text) | int i
5e18 void tell_all(int message,...) | va_list args; char *format; char *text; int i
610a void save_player(char *userid) | char key[30]
6182 ulong average_rating(ulong points,int wins,int losses,int finished) |
61bc ulong new_rating(ulong rating,ulong opponent,int result) | ulong expected; ulong power; ulong factor; int i
62c6 void count_result(char *winner,char *loser,int draw) | ulong winner_rating; ulong loser_rating; ulong before; char key[30]
6db4 void load_player(void) |
7077 int take_seat(char *userid,int number) | char key[30]
728e void draw_white(int fromcol,int fromrow,int tocol,int torow,int piece) | int i
741f void draw_black(int fromcol,int fromrow,int tocol,int torow,int piece) | int i; int odd
75b6 void go_to(int col,int row) |
75d7 void list_moves(int number,int first) | int i; char key[8]
7806 void scan_users(int full) | int count
7a44 int start_game(void) | int i; int black; int number; int last; char userid[30]
7d26 void show_high(int full) | int i; int first
817f void delete_moves(int number,int moves) | int i; char key[8]
81ea void drop_game(char *white,char *black) | char key[30]
828b ulong rating_of(char *userid) | ulong rating; char key[30]
8336 void draw_labels(int side) | int i
8540 void list_present(void) | uint total; uint count; char *text
878b void list_watchers(int number) | int total; int count; char *text
8bc2 void show_board(void) |
8e4f void draw_board(int ansi,int side) | int i; int j; int piece; char names[2][30]; char lines[8][80]
939d void join_game(void) |
9573 void show_help(void) |
959a void do_scan(void) |
969f void do_high(void) | int i
97e2 void flip_board(void) |
9a02 void toggle_full(void) |
9c42 void show_score(void) | char userid[30]; struct player record
9dca void do_list(int number) |
9f15 void toggle_ansi(void) |
9feb void leave_module(void) |
a03a void try_move(void) |
a133 void do_talk(void) |
a19f void do_start(void) |
a238 void restore_screen(void) |
a325 void set_rated(void) | int unrated
a4a7 void show_games(void) |
a5de void do_yell(void) |
a646 int next_game(int client) | int i; int turn; int current
a9cd void resign_game(int number,int client) | char key[8]; struct player record
adf8 void rip_move(int fromcol,int fromrow,int tocol,int torow,int piece) |
ae32 void show_move(int fromcol,int fromrow,int tocol,int torow,int piece) |
af05 void send_board(int ansi,int number,int who) |
b0c8 void list_step(void) |
b24e void list_game(void) | char names[2][30]; char note[30]
b5a4 void list_games(int which) | int i; int j; int count; int swap; int number; int found[100]
ba20 int has_turn(void) | int i; int turn
bb63 void end_listing(void) |
bd23 void offer_draw(int number,int client) | char key[8]; struct player record
c0f9 int is_move(void) | int fromcol; int fromrow
c1f1 void tell_opponent(int number,char *userid,char *text) | struct player record
c345 void show_others(void) | int ansi; struct player record
c591 void sysop_menu(void) |
c5ca void show_player(void) |
c826 int pawn_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | int cols; int rows | dx=blocked
c96d int rook_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | int i | dx=i cx=blocked
cabe int knight_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | | ax=blocked
cb71 int bishop_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | int blocked; int i; int cols; int rows; int row | dx=col
cc51 int queen_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | int cols | dx=blocked
ccdd int is_attacked(int side,int col,int row) | int i; int j; int piece
cd43 int king_blocked(int side,int fromcol,int fromrow,int tocol,int torow) | int cols; int rows; int piece; int step | ax=blocked
cf15 int is_check(int fromcol,int fromrow,int tocol,int torow,int side,int castle,int promote) | int i; int j; int check; int blackrow; int blackcol; int whiterow; int whitecol; int saved[8][8]
d364 int no_moves(int side) | int i; int j
d434 int is_stuck(int side,int piece,int col,int row) | int i; int j; int k; int taken; int saved[8][8] | cx=m
d5a3 int cannot_reach(int piece,int side,int fromcol,int fromrow,int tocol,int torow) | | dx=other
d6f7 int king_away(int side,int fromcol,int fromrow,int tocol,int torow) | int cols; int rows
d781 void show_valid(int number,int client) | int found; int i; int j; int side
d9e5 int show_piece_moves(int side,int piece,int col,int row,int client) | int i; int j; int taken; int found
db16 int is_blocked(int piece,int side,int fromcol,int fromrow,int tocol,int torow) |
dbf4 void show_piece(int col,int row,int piece) | | cx=letter
dc6d int is_activated(void) |
dd44 char *rip_number(int value) |
dd96 void enter_move(void) |
de90 void draw_square(int col,int row,int piece) | char x[10]; char y[10]; char *icon; int odd
e03f void mark_square(void) | int col; int row; char x[10]; char y[10]
e111 void unmark_square(void) | int col; int row; char x[10]; char y[10]; int odd
e204 void rip_list(void) |
e2b6 void do_rip_move(void) |
e334 void end_rip_move(void) | int col; int row; int torow
e458 void client_data(char *name) | int number
e4f6 void convert_game(int number) | int i
e6ce int read_game(int number) |
e721 void client_list(char *name,int direction) | int number
e8ed void send_clients(int number,char *text,int except,int except2) | int i; char *buffer
ea0d void client_valid(char *name) | int number; int col; int row; int side; char *next; char list[500]
ed49 void client_start(char *name) | int i; int black; int number; int last
f01e void load_client(void) |
f2ac void client_scores(char *name) | int count
f404 void convert_score(int i) |
f47f void client_last(char *name) | int number; char key[8]; int i
f5f2 void client_users(char *name) | int number; int i; int found; struct user *user
f770 void client_all(void) | int found; int i; struct user *user
f88a void update_clients(int number) | int i
f94e void announce_turn(void) |
f9a2 void client_join(int number) |
fbe9 void send_input(int number) | int i
'''
FUNC, PROTO, LOCAL, REG, HEAD, LOCALS, RET = {}, {}, {}, {}, {}, {}, {}
for line in F.strip().splitlines():
    off, rest = line.split(' ', 1); off = int(off, 16)
    sig, *more = [x.strip() for x in (rest + ' |').split('|')]
    m = re.match(r'(.*?)(\w+)\((.*)\)$', sig)
    FUNC[off] = m[2]; HEAD[off] = sig; tab = {}; p = 6; proto = ''
    for a in m[3].split(','):
        if a in ('void', '...'): proto += '*' if a == '...' else ''; continue
        n, t = parse(a); tab[p] = (n, t); s = sizeof(t)
        proto += 'm' if n == 'message' else {'ptr': 'p'}.get(t[0]) or ('l' if s == 4 else 'i'); p += max(2, s)
    if m[1].strip() != 'void': RET[off] = 'p' if '*' in m[1] or 'long' in m[1] else 'i'
    LOCALS[off] = more[0]; q = 0
    for d in more[0].split(';'):
        if d.strip(): n, t = parse(d); q -= sizeof(t); tab[q] = (n, t)
    LOCAL[off] = tab; PROTO[m[2]] = proto
    REG[off] = dict(x.split('=') for x in (more[1].split() if len(more) > 1 else []))
cur = {}; reg = {}


def enter(off):
    cur.clear(); cur.update(LOCAL.get(off, {})); reg.clear(); reg.update(REG.get(off, {}))


def resolve(name, t, c, terms, size, P):
    """(text, type) of the object at name+c+terms; size None = its address."""
    if isinstance(t, tuple) and t[0] == 'array':
        s = sizeof(t[1]); own = {k: v for k, v in terms.items() if v % s == 0}
        if size is None and not c and not terms and t[1][0] != 'array': return name, t
        rest = {k: v for k, v in terms.items() if k not in own}
        i = c // s; left = c - i * s
        parts = ''
        for k, v in own.items():
            v = (v ^ 0x8000) - 0x8000; w = v // s; x = P(k, 9)
            parts += ('-' if w < 0 else '+' if parts else '') + (x if abs(w) == 1 else f'{x}*{abs(w)}')
        if own: idx = parts + (f'{i:+d}' if i else '')
        else: idx = str(i)
        if idx[0] == '-' and i > 0: idx = f'{i}{parts}'
        return resolve(f'{name}[{idx}]', t[1], left, rest, size, P)
    if isinstance(t, tuple) and t[0] == 'struct':
        if not c and not terms and size is None: return '&' + name, t
        f = STRUCT[t[1]][0]; b = max((k for k in f if k <= c), default=None)
        if b is None: return None
        n, ft = f[b]
        dot = name[:-2] + '->' + n if name.endswith('->') else f'{name}.{n}'
        return resolve(dot, ft, c - b, terms, size, P)
    if terms or c and not (size == 1 and sizeof(t) > 1): return None
    return ('&' + name if size is None else name), t


def lvalue(space, c, terms, size, P, typed=False):
    tab = GLOB if space == 'ds' else cur if space == 'ss' else None
    if tab is None:
        if space not in IMPORT: return None
        n, t = IMPORT[space]; b = 0
    else:
        if space == 'ss': c = (c ^ 0x8000) - 0x8000
        b = max((k for k in tab if k <= c), default=None)
        if b is None: return None
        n, t = tab[b]
    r = resolve(n, t, c - b, terms, size, P)
    return r if typed else r and r[0]


def typeof(e, P, lin):
    """Type of a pointer expression."""
    if e[0] == 'mem':
        c, t = lin(e[2])
        if e[1] == 'far': r = deref(e[2], e[3], P, lin)
        else: r = lvalue(e[1], c, t, e[3], P, True)
        return r and r[1]
    if e[0] == 'call':
        return {'ptrblok': ('ptr', ('struct', 'session')), 'usroff': ('ptr', ('struct', 'user')), 'uacoff': ('ptr', ('struct', 'usracc'))}.get(e[1])
    if e[0] == 'cond': return typeof(e[2], P, lin)
    return None


def deref(p, size, P, lin):
    off = ('num', 0)
    if p[0] == 'padd': p, off = p[1], p[2]
    t = typeof(p, P, lin)
    if not t or t[0] != 'ptr': return None
    c, terms = lin(off); c = (c ^ 0x8000) - 0x8000
    s = P(p, 9)
    if isinstance(t[1], tuple) and t[1][0] == 'struct' and not terms:
        if size is None and not c: return s, t
        return resolve(s + '->', t[1], c, terms, size, P)
    if isinstance(t[1], tuple) and t[1][0] == 'struct' and all(v % sizeof(t[1]) for v in terms.values()):
        return resolve(s + '->', t[1], c, terms, size, P)
    if size is None and not c and not terms: return s, t
    return resolve(s, ('array', t[1], 999), c, terms, size, P)


def func(c): return FUNC.get(c, f'f_{c:04x}')
def pure(name): return name in ('ptrblok', 'usroff', 'uacoff')


def pointer(e, P):
    if e[0] == 'call' and e[1] == 'ptrblok':
        s = P(e[2][1]); return 'ses' if s == 'usrnum' else 'oth' if s == 'othusn' else f'sesof({s})'
    return None
