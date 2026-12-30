"""Reads the released Tournament Chess II 5.00 NT files straight from the vendor archive (never written to).

The archive of 1998-03-19 [87b339] has the newest DLL.  The module is in TTICHS.Z (InstallShield 3) of the zip file;
tools/iszextract.py unpacks that."""
import subprocess, sys, tempfile, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Tournament Chess II/'
               'Tournament Chess II 5.00 NT [87b339].zip')


def read(*names):
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        with zipfile.ZipFile(ARCHIVE) as z: (tmp / 'TTICHS.Z').write_bytes(z.read('TTICHS.Z'))
        subprocess.run([sys.executable, '-I', str(HERE / 'tools/iszextract.py'), str(tmp / 'TTICHS.Z'),
                        str(tmp / 'x')], check=True, stdout=subprocess.DEVNULL)
        files = {p.name: p for p in (tmp / 'x').rglob('*') if p.is_file()}
        return [files[n].read_bytes() for n in names]


if __name__ == '__main__':
    for name in ('TTICHS.DLL', 'TTICHS.MSG'):
        data, = read(name)
        print(name, len(data), sha256(data).hexdigest())
