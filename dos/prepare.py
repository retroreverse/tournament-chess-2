"""Write the build inputs of TTICHS.DLL (Tournament Chess II 5.00, Worldgroup 3 DOS) into build/: the sources from SRC/,
the staged vendor files, BUILD.LNK and the two batch files.  build.py writes INC.CFG.  Nothing is taken from the original DLL."""
from hashlib import sha256
from pathlib import Path
import os, shutil, time
import archive

HERE = Path(__file__).resolve().parent
SRC, OUT, REF = HERE.parent / 'src', HERE / 'build', HERE / 'ref'
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
SDK = Path.home().joinpath('agent/wgmod/wg312-recovery/older-cd/dos/unpacked/GALSRC')     # Worldgroup 3.00 DOS SDK
SHA = 'bdfb086b11f5ea0755fa6ac184402610075d10b509dc1e2517e3e226855af605'
OBJECTS = ['CHESS']                                                # one unit = code segment 2, data segment 3
DEFS = ['WGSERVER', 'GALGSBL']
# The start-up object of the Worldgroup 3 kit (bc5\lib\c0phdll.obj) is lost; this is the workspace's
# reconstruction of it, with the empty far-data segment that Borland's C0DL.OBJ declares as well.
C0ASM = DEDOS / 'research/dos-gsbl-wg3/src96/c0wgdll.asm'
C0ASM_SHA = 'c587051caa0e38f11fb90a87581c01d3baf27420454e570415761a2f93fed540'
C0OBJ_SHA = '959d1e6cc70f0b7c10cfc3461109d8a2908623a92d3e404bd52ac58fe929f918'
FARORDER = "FARORDER segment word public 'FAR_DATA'\nFARORDER ends\n"
C0ASM_TIME = (2026, 12, 11, 8, 38, 56, 0, 0, -1)                   # TASM stores the file time in the object
# GCRULES.MAK of the SDK, OS=DOS MODEL=P
CFIG = ['-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt', '-K -c -Ob -Oe -Os -k- -Ol -Op',
        '-w-sus -w-sig -w-pin -w-pro -g0']


def put(name, lines):
    (OUT / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def parse_def(src, defined=('GCDOS',)):
    """Resolve the #ifdef blocks of the SDK's .DEF templates (one template serves all systems)."""
    out, live = [], [True]
    for line in src.read_text('cp437').splitlines():
        word = line.split()
        if word[:1] == ['#ifdef']: live.append(live[-1] and word[1] in defined)
        elif word[:1] == ['#ifndef']: live.append(live[-1] and word[1] not in defined)
        elif word[:1] == ['#else']: live[-1] = live[-2] and not live[-1]
        elif word[:1] == ['#endif']: live.pop()
        elif line.startswith('#'): raise ValueError(line)
        elif live[-1]: out.append(line.rstrip())
    assert len(live) == 1
    return out


def reference():
    """A fresh copy of the released DLL (for the comparison) and its message file (for the message numbers)."""
    data, msg = archive.read('TTICHS.DLL', 'TTICHS.MSG')
    assert sha256(data).hexdigest() == SHA, 'reference DLL changed'
    REF.mkdir(exist_ok=True)
    (REF / 'TTICHS.DLL').write_bytes(data)
    (OUT / 'TTICHS.MSG').write_bytes(msg)


def main():
    if OUT.exists(): shutil.rmtree(OUT)
    OUT.mkdir()
    reference()
    for f in SRC.iterdir(): put(f.name, f.read_text('ascii').splitlines())
    for name in DEFS: put(name + '.DEF', parse_def(SDK / f'SRC__DLIBDOS.ZIP/DLIB/{name}.DEF'))
    shutil.copyfile(SDK / 'SRC__DLIBDOS.ZIP/DLIB/NODEF.DEF', OUT / 'NODEF.DEF')
    shutil.copyfile(DEDOS / 'research/dos-ico/toolchain/PHAR312/BC4/LIB/PHAPI.LIB', OUT / 'PHAPI.LIB')
    shutil.copyfile(SDK / 'SRC__TOOLSDOS.ZIP/WGTOOLS/WGSMSX.EXE', OUT / 'WGSMSX.EXE')
    raw = C0ASM.read_bytes(); assert sha256(raw).hexdigest() == C0ASM_SHA
    text = raw.decode('ascii').replace('\r\n', '\n')
    put('C0WGDLL.ASM', text.replace('_TEXT   ends\n', '_TEXT   ends\n' + FARORDER, 1).removesuffix('\n').split('\n'))
    os.utime(OUT / 'C0WGDLL.ASM', (time.mktime(C0ASM_TIME),) * 2)
    put('BUILD.LNK', ['C0WGDLL.OBJ +'] + [o + ' +' for o in OBJECTS[:-1]] +
        [OBJECTS[-1], 'TTICHS.DLL', 'TTICHS.MAP', 'PHAPI WGSERVER GALGSBL /m /n /s /Twd', 'NODEF.DEF'])
    put('STAGE1.BAT', ['@echo off', 'path i:\\bin', 'WGSMSX TTICHS.MSG nul TTICHS.H > MSX.LOG'] +
        [f'i:\\bin\\implib {d}.LIB {d}.DEF >> IMPLIB.LOG' for d in DEFS] +
        ['t:\\bin\\tasm /m2 C0WGDLL.ASM > TASM.LOG', 'exit'])
    put('STAGE2.BAT', ['@echo off', 'path i:\\bin', 'i:\\bin\\tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto failed',
        'echo 0 > LINK.RC', 'goto done', ':failed', 'echo 1 > LINK.RC', ':done', 'exit'])


if __name__ == '__main__':
    main()
