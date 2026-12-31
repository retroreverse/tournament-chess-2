"""Clean build of TTICHS.DLL (Tournament Chess II 5.00, Worldgroup NT, 1998-03-19) and comparison with the original.

    python3 build.py                 delete ref/, obj/, out/ and .wine/, rebuild everything, compare; exit 0 = identical
    python3 build.py quick           the same, but keep the Wine prefix
    python3 build.py try [options]   only compile, into obj/, with extra compiler options

Borland C++ 5.0 (BCC32, IMPLIB, TLINK32) under Wine, in a private prefix of this folder.  libfaketime holds the clock at the
time of the original link, which TLINK32 writes in the PE header.  TLINK32's output is the DLL; nothing is changed
after the link.
"""
import os, re, shutil, subprocess, sys, time
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import archive

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / 'src'
OBJ, OUT, REF, PREFIX = (HERE / n for n in ('obj', 'out', 'ref', '.wine'))
INC, DEF = HERE / 'vendor/inc', HERE / 'vendor/def'      # headers and .DEF files of the Worldgroup 3.10 NT kit
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'
BCINC = DEDOS / 'research/dos-ico/toolchain/BC50/INCLUDE'      # the same headers, with the SYS folder
FAKETIME = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
DLL = 'ttichs.DLL'                                      # the export table has the name in this spelling
SHA = 'c5c9e5fc27d390dd192644fc13dc92301fbd4f266069a5272df4dc7e1776e117'
LINKED = '1998-03-19 10:58:26'                          # PE header

UNITS = ['CHESS']
FLAGS = '-c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om'.split()
LINK_FLAGS = '-Tpd -ap -c -m -V3.10'
TOOLS = {                                               # Borland C++ 5.0, the first release
    BC / 'BIN/bcc32.exe': '30740914bef52524',
    BC / 'BIN/tlink32.exe': '811f05efdf6e7c3b',
    BC / 'LIB/c0d32.obj': 'b9055fd26dfc1359',
    BC / 'LIB/cw32mti.lib': 'f34b5be14c04cc86',
    BC / 'LIB/import32.lib': 'fbea7a2ac0f8ed15',
    BC / 'BIN/IMPLIB.EXE': 'be83476ab78d9bff',
}


def digest(path): return sha256(path.read_bytes()).hexdigest()


def win(path): return 'Z:' + str(path).replace('/', '\\')


def environment(fake=True):
    env = dict(os.environ, DISPLAY='', WAYLAND_DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(PREFIX), TZ='UTC',
               WINEDLLOVERRIDES='winemenubuilder.exe=d')
    if fake: env.update(LD_PRELOAD=str(FAKETIME), FAKETIME=LINKED, FAKETIME_DONT_FAKE_MONOTONIC='1')
    return env


def run(command, log, env):
    with log.open('wb') as out:                         # a file: Wine's services would keep a pipe open
        rc = subprocess.run([str(c) for c in command], cwd=HERE, env=env, stdin=subprocess.DEVNULL, stdout=out,
                            stderr=subprocess.STDOUT, timeout=300).returncode
    text = log.read_bytes().decode('latin1')
    if rc or re.search(r'^\s*(Error|Fatal)', text, re.M): raise SystemExit(f'{log.name}: exit {rc}\n{text[-3000:]}')
    return [l.strip() for l in text.splitlines() if l.startswith('Warning')]


def stop_wine():
    """End the wineserver of this folder's prefix, and no other."""
    env = environment(False)
    assert env['WINEPREFIX'] == str(PREFIX)
    if PREFIX.exists():
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        subprocess.run(['wineserver', '-w'], env=env, stderr=subprocess.DEVNULL, timeout=60)


def reference():
    """The released DLL and message file, taken fresh from the vendor archive."""
    data, msg = archive.read('TTICHS.DLL', 'TTICHS.MSG')
    assert sha256(data).hexdigest() == SHA, 'not the released DLL'
    return data, msg


def message_header(msg):
    """The option and message numbers: the position in the .MSG file, not counting LANGUAGE."""
    text, names, pos = msg.read_bytes().decode('latin1'), [], 0
    while (start := text.find('{', pos)) >= 0:
        end = text.index('}', start)
        while text[end - 1] == '~': end = text.index('}', end + 1)          # ~} is a brace in the text
        name = re.search(r'(?m)^([A-Z][A-Z0-9]*)[ \t]*$', text[pos:start])
        if name and name[1] != 'LANGUAGE': names.append(name[1])
        pos = end + 1
    return ''.join(f'#define {n:<8} {i}\r\n' for i, n in enumerate(names))


def export_list(template):
    """Resolve the #ifdef blocks of an SDK .DEF file for Windows NT; IMPLIB does not accept them."""
    out, live = [], [True]
    for line in template.read_text('cp437').splitlines():
        word = line.split()
        if word[:1] == ['#ifdef']: live.append(live[-1] and word[1] == 'GCWINNT')
        elif word[:1] == ['#ifndef']: live.append(live[-1] and word[1] != 'GCWINNT')
        elif word[:1] == ['#else']: live[-1] = live[-2] and not live[-1]
        elif word[:1] == ['#endif']: live.pop()
        elif line.startswith('#'): raise ValueError(line)
        elif live[-1]: out.append(line.rstrip() + '\r\n')
    assert len(live) == 1
    return ''.join(out)


def check_inputs():
    for path, sha in TOOLS.items(): assert digest(path).startswith(sha), f'{path} is not the expected file'
    for line in (HERE / 'vendor/SHA256SUMS').read_text().splitlines():
        sha, name = line.split()
        assert digest(HERE / 'vendor' / name) == sha, name
    for path in sorted(SRC.iterdir()):                  # no assembler, no raw bytes
        text = path.read_text('ascii')
        for what, rule in (('assembler', r'\b(_{0,2}asm|__emit__)\b'), ('raw bytes', r'\\x[0-9a-fA-F]'),
                           ('raw bytes', r'\b0[xX][0-9a-fA-F]+\w*\s*,\s*0[xX]')):
            assert not re.search(rule, text), f'{path.name}: {what}'


def main():
    mode, extra = (sys.argv[1] if len(sys.argv) > 1 else ''), sys.argv[2:]
    check_inputs()
    stop_wine()
    for d in [REF, OBJ, OUT] + ([] if mode else [PREFIX]): shutil.rmtree(d, ignore_errors=True)
    for d in (REF, OBJ, OUT): d.mkdir()
    data, msg = reference()
    (REF / 'TTICHS.DLL').write_bytes(data)
    (OBJ / 'TTICHS.MSG').write_bytes(msg)
    (OBJ / 'TTICHS.H').write_bytes(message_header(OBJ / 'TTICHS.MSG').encode('ascii'))
    if not (PREFIX / 'system.reg').exists():
        PREFIX.mkdir(exist_ok=True)
        run(['wineboot', '-u'], OUT / 'WINEBOOT.LOG', environment(False))
        stop_wine()
    subprocess.Popen(['wineserver', '-p'], env=environment(), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1)
    try:
        for unit in UNITS:
            warnings = run(['wine', BC / 'BIN/bcc32.exe', *FLAGS, *extra, *('-I' + win(d) for d in
                            (SRC, OBJ, INC, BCINC)), '-o' + win(OBJ / f'{unit}.OBJ'), win(SRC / f'{unit}.C')],
                           OBJ / f'{unit}.LOG', environment())
            print(f'{unit}: compiled, {len(warnings)} warnings')
            for w in warnings: print('   ', w.replace(win(HERE), '').strip())
        if mode == 'try': return 0
        # galgsbl.def names no library: IMPLIB takes the name of the DLL, lower case, from the name of the file.
        for lib in ('wgserver', 'galgsbl'):
            (OBJ / f'{lib}.def').write_bytes(export_list(DEF / f'{lib}.def').encode('cp437'))
            run(['wine', BC / 'BIN/IMPLIB.EXE', win(OBJ / f'{lib}.lib'), win(OBJ / f'{lib}.def')], OBJ / f'{lib}.LOG',
                environment())
        # The library order decides the import order.
        libraries = [BC / 'LIB/cw32mti.lib', BC / 'LIB/import32.lib', OBJ / 'wgserver.lib', OBJ / 'galgsbl.lib']
        objects = [BC / 'LIB/c0d32.obj', *(OBJ / f'{u}.OBJ' for u in UNITS)]
        (OUT / 'LINK.RSP').write_text(f'{LINK_FLAGS} {" ".join(map(win, objects))},{win(OUT / DLL)},'
                                      f'{win(OUT / "TTICHS.MAP")},+\n' + ' +\n'.join(map(win, libraries)) + '\n')
        run(['wine', BC / 'BIN/tlink32.exe', '@' + win(OUT / 'LINK.RSP')], OUT / 'LINK.LOG', environment())
        print('TLINK32: exit 0')
    finally:
        stop_wine()
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
