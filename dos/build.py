"""Clean build of TTICHS.DLL (Tournament Chess II 5.00, Worldgroup 3 DOS, 1997-03-04), then the comparison with the original.

    python3 build.py        # exit 0 only if the DLL is byte-identical

Deletes build/, ref/ and TTICHS.DLL, stages everything again (prepare.py), then: WGSMSX, IMPLIB and TASM (start-up
object) in DOSBox, Borland C++ 5.0 BCC, TLINK in DOSBox.  TLINK's output is the DLL; nothing is changed after the link.

BCC.EXE is the genuine 16-bit compiler.  As in the Wheel of Fame rebuild it runs under Wine, not in DOSBox."""
import os, shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dos, prepare

HERE, OUT, SRC = prepare.HERE, prepare.OUT, prepare.SRC
BC5 = prepare.DEDOS / 'research/dos-ico/toolchain/BC50'
PHAR = prepare.DEDOS / 'research/dos-ico/toolchain/PHAR312'
INC = prepare.SDK / 'SRC__INCDOS.ZIP/INC'
BCC = BC5 / 'BIN/BCC.EXE'
TOOLS = {
    BCC: '572bd0ef40a380cc',
    dos.MOUNTS['i'] / 'BIN/IMPLIB.EXE': '76bf4f869de38ccd',
    dos.MOUNTS['i'] / 'BIN/TLINK.EXE': '2c08d71aa70892d7',
    dos.MOUNTS['t'] / 'BIN/TASM.EXE': '30b5dd70bb8d9770',
    PHAR / 'BC4/LIB/PHAPI.LIB': '9a3858381611d55b',
}


def digest(path): return sha256(path.read_bytes()).hexdigest()


def compile_c():
    """Compile the unit; returns the number of units that failed."""
    win = lambda p: 'Z:' + str(p).replace('/', '\\')
    env = dict(os.environ, WINEPREFIX=str(OUT / 'wine'), WINEDEBUG='-all', DISPLAY='', TZ='UTC',
               WINEDLLOVERRIDES='winedbg.exe=d;mscoree=;mshtml=')
    env.pop('WAYLAND_DISPLAY', None)
    quiet = dict(env=env, stdin=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run(['wineboot', '-i'], stdout=subprocess.DEVNULL, timeout=300, **quiet)
    prepare.put('INC.CFG', prepare.CFIG + ['-I' + ';'.join(map(win, [OUT, INC, BC5 / 'INCLUDE', PHAR / 'INC']))])
    bad = 0
    for name in prepare.OBJECTS:
        with (OUT / f'{name}.LOG').open('w') as log:
            code = subprocess.run(['wine', str(BCC), '@INC.CFG', win(OUT / f'{name}.C')], cwd=OUT, stdout=log,
                                  timeout=300, **quiet).returncode
        lines = (OUT / f'{name}.LOG').read_text('cp437').splitlines()
        errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
        made = [p for p in OUT.iterdir() if p.name.upper() == f'{name}.OBJ']
        if made: made[0].rename(OUT / f'{name}.OBJ')
        bad += bool(code or errors or not made)
        print(f'{name}: {len(errors)} errors, {sum(l.startswith("Warning") for l in lines)} warnings, '
              f'object {"made" if made else "MISSING"}')
        for l in errors: print('   ', l)
    subprocess.run(['wineserver', '-k', '-w'], **quiet)
    shutil.rmtree(OUT / 'wine', ignore_errors=True)
    return bad


def main():
    for tool, sha in TOOLS.items():
        assert digest(tool).startswith(sha), f'{tool} is not the expected file'
    dll = HERE / 'TTICHS.DLL'
    dll.unlink(missing_ok=True)
    for d in (OUT, prepare.REF): shutil.rmtree(d, ignore_errors=True)
    prepare.main()
    dos.run(OUT, 'STAGE1.BAT')
    assert digest(OUT / 'C0WGDLL.OBJ') == prepare.C0OBJ_SHA, 'C0WGDLL.OBJ is not the expected object'
    if compile_c(): return 1
    dos.run(OUT, 'STAGE2.BAT')
    for d in OUT.glob('xdg-*'): shutil.rmtree(d)
    if (OUT / 'LINK.RC').read_text().strip() != '0' or not (OUT / 'TTICHS.DLL').exists():
        print((OUT / 'LINK.LOG').read_text('cp437')); return 1
    print('TLINK exit 0')
    shutil.copyfile(OUT / 'TTICHS.DLL', dll)
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
