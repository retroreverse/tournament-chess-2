"""Read files of the Tournament Chess II 5.00 DOS release.  The archive is only read, never written."""
import io, zipfile
from pathlib import Path

ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Tournament Chess II/'
           'Tournament Chess II 5.00 DOS.zip')


def read(*names):
    with zipfile.ZipFile(ZIP) as outer, zipfile.ZipFile(io.BytesIO(outer.read('CHESS.ZIP'))) as inner:
        return [inner.read(n) for n in names]
