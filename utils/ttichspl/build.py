#!/usr/bin/env python3
"""Clean byte-exact rebuild of the four TTI Worldgroup 3.00 DOS data conversion utilities.

    python3 build.py                   # rebuild all 4, compare against fresh archive extractions
    python3 build.py TTIBKCVT TTICHSPL # rebuild only the named targets

Deletes obj/, out/, and ref/ first, extracts fresh reference EXEs from the read-only vendor
archives into ref/, compiles the Worldgroup 3.00 DFCAPI library and the four TTI converter
sources with Borland C++ 5.0 (BCC + TLIB + TLINK), copies the linkers' own outputs to out/,
and compares every EXE with `cmp -s`. Exits 0 only if all requested targets are byte-identical.
"""
import io
import os
import shutil
import subprocess
import sys
import zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
SRC = HERE / "src"
OBJ = HERE / "obj"
OUT = HERE / "out"
REF = HERE / "ref"

VENDOR = Path.home().joinpath("Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games")
BC50 = ROOT / "research/dos-ico/toolchain/BC50"
BC5 = ROOT / "research/nt-gsbl/toolchain/BC5"
WG3 = ROOT / "reconstructions/wg-cs-gcspcli/donor/full/wg-3.00/server"
LGCOMM = ROOT / "research/wg-astring/ref/kits/k300/lgcomm.lib"

TOOLS = {
    BC50 / "BIN/BCC.EXE": "572bd0ef40a380cc",
    BC5 / "BIN/TLIB.EXE": "907b6acb36700199",
    BC5 / "BIN/TLINK.EXE": "56119244595b4568",
    BC5 / "LIB/C0L.OBJ": "1b13612e767daef9",
    BC5 / "LIB/CL.LIB": "7fdc7298128d82dc",
    BC5 / "LIB/EMU.LIB": "cdb689fd66aeef14",
    BC5 / "LIB/MATHL.LIB": "123ac7ee8a9cee07",
    LGCOMM: "d3199471cc59abc0",
    WG3 / "dlib/nodef.def": "52e8b5dc1b1baabf",
    WG3 / "wgsrc/cvtdatf.c": "943adfd52a3e6ac7",
    WG3 / "wgsrc/take.c": "422f7d3f85071fe0",
    WG3 / "wgsrc/dfcdisp.c": "c8720af972279045",
    WG3 / "wgsrc/dfccust.c": "0b99951f64157c4a",
}

DFCAPI_SRCS = ["cvtdatf.c", "take.c", "dfcdisp.c", "dfccust.c"]

# Target -> (outer archive rel path, inner zip, exe name, expected SHA-256)
TARGETS = {
    "TTIBKCVT": (
        "Professional Backgammon/Professional Backgammon 3.06 DOS [6220c3].zip",
        "GAMMON.ZIP",
        "TTIBKCVT.EXE",
        "43f4d780ceb7971c8d9d51225362d7ff59965c053b3e43c05dd85c5d41aae71d",
    ),
    "TTICKCVT": (
        "Tournament Checkers/Tournament Checkers 3.20 DOS.zip",
        "CHECKERS.ZIP",
        "TTICKCVT.EXE",
        "5bebfd4d72629de08e6a03fefbd2d0706b1b92200180f2279809d87dfd09ff62",
    ),
    "TTIOTCVT": (
        "Tournament Othello/Tournament Othello 3.00 DOS.zip",
        "OTHELLO.ZIP",
        "TTIOTCVT.EXE",
        "5aebf15379f6994564d5f8b90815b1df3187839a7b2408131361fdf446465046",
    ),
    "TTICHSPL": (
        "Tournament Chess II/Tournament Chess II 5.00 DOS.zip",
        "CHESS.ZIP",
        "TTICHSPL.EXE",
        "8e9e0868e232c552f263ab99e64272de2e58b8e5ba991253009e9378a2ea82c6",
    ),
}

# Standard Worldgroup 3.00 GCRULES.MAK flags for OS=DOS, MODEL=L (large model)
CFIG = [
    "-DGCDOS -DGCDOSL -P-c -d -DTSC_C -ml -Tt",
    "-K -c -Ob -Oe -Os -k- -Ol -Op",
    "-w-sus -w-sig -w-pin -w-pro -g0",
]


def digest(data: bytes) -> str:
    return sha256(data).hexdigest()


def extract_ref(name: str) -> Path:
    outer_rel, inner_name, exe_name, expected_sha = TARGETS[name]
    with zipfile.ZipFile(VENDOR / outer_rel) as oz:
        with zipfile.ZipFile(io.BytesIO(oz.read(inner_name))) as iz:
            data = iz.read(exe_name)
    actual_sha = digest(data)
    assert actual_sha == expected_sha, f"Reference {exe_name} SHA mismatch: {actual_sha} != {expected_sha}"
    out_path = REF / exe_name
    out_path.write_bytes(data)
    return out_path


def stage_crlf(src: Path, dst: Path) -> None:
    dst.write_bytes(src.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))


def run_dosbox(work: Path, lines: list[str]) -> None:
    (work / "RUN.BAT").write_bytes(("\r\n".join(["@echo off", *lines, ""])).encode("cp437"))
    env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy", TZ="UTC")
    for v in ("DISPLAY", "WAYLAND_DISPLAY"):
        env.pop(v, None)
    cmd = [
        "timeout", "300", "dosbox-staging", "--noprimaryconf", "--nolocalconf",
        "-set", "output=surface", "-set", "nosound=true", "-set", "cpu_cycles=max", "-set", "memsize=32",
        "-c", f'mount b "{BC5}" -ro',
        "-c", f'mount c "{work}"',
        "-c", "c:", "-c", "call RUN.BAT", "-c", "exit",
    ]
    with open(work / "dosbox.log", "w") as log:
        subprocess.run(cmd, env=env, stdout=log, stderr=subprocess.STDOUT, check=False)


def compile_units(work: Path, sources: list[str], wine_prefix: Path) -> None:
    win = lambda p: "Z:" + str(p).replace("/", "\\")
    env = dict(
        os.environ,
        WINEPREFIX=str(wine_prefix),
        WINEDEBUG="-all",
        DISPLAY="",
        TZ="UTC",
        WINEDLLOVERRIDES="winemenubuilder.exe=d",
    )
    env.pop("WAYLAND_DISPLAY", None)
    quiet = dict(env=env, stdin=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if not wine_prefix.exists():
        subprocess.run(["wineboot", "-i"], stdout=subprocess.DEVNULL, timeout=300, **quiet)

    cfg = CFIG + ["-I" + ";".join(map(win, [WG3 / "inc", WG3 / "wgsrc", BC5 / "INCLUDE"]))]
    (work / "CC.CFG").write_bytes(("\r\n".join(cfg) + "\r\n").encode("ascii"))

    failed = 0
    for src in sources:
        stem = Path(src).stem.upper()
        log_path = work / f"{stem}.LOG"
        with log_path.open("w") as log:
            rc = subprocess.run(
                ["wine", str(BC50 / "BIN/BCC.EXE"), "@CC.CFG", src],
                cwd=work,
                stdout=log,
                timeout=300,
                **quiet,
            ).returncode
        lines = log_path.read_text("cp437", "replace").splitlines()
        errors = [l for l in lines if l.startswith(("Error", "Fatal"))]
        made = [p for p in work.iterdir() if p.name.upper() == f"{stem}.OBJ"]
        if made:
            made[0].rename(work / f"{stem}.OBJ")
        if rc or errors or not made:
            failed += 1
            print(f"COMPILE FAILED {src} (rc={rc}):")
            for l in lines:
                print("  ", l)
    subprocess.run(["wineserver", "-k", "-w"], stdout=subprocess.DEVNULL, **quiet)
    if failed:
        raise RuntimeError(f"{failed} source unit(s) failed to compile")


def main() -> int:
    selected = [a.upper() for a in sys.argv[1:]] or list(TARGETS.keys())
    for name in selected:
        if name not in TARGETS:
            print(f"Unknown target: {name} (valid: {', '.join(TARGETS)})", file=sys.stderr)
            return 2

    # Verify all toolchain and SDK inputs before building
    for path, expected_prefix in TOOLS.items():
        actual = digest(path.read_bytes())
        assert actual.startswith(expected_prefix), f"{path} SHA-256 mismatch: {actual} (expected {expected_prefix}...)"

    # Clean obj/, out/, ref/ completely before every run
    for d in (OBJ, OUT, REF):
        if d.exists():
            shutil.rmtree(d)
        d.mkdir(parents=True)

    # Extract fresh reference binaries
    for name in selected:
        extract_ref(name)

    work = OBJ / "work"
    work.mkdir()
    wine_prefix = OBJ / ".wine"

    # Stage WG 3.00 DFCAPI sources, LGCOMM.LIB, NODEF.DEF, and selected converter sources
    dfc_names = []
    for f in DFCAPI_SRCS:
        up = f.upper()
        stage_crlf(WG3 / "wgsrc" / f, work / up)
        dfc_names.append(up)

    user_names = []
    for name in selected:
        up = f"{name}.C"
        stage_crlf(SRC / up, work / up)
        user_names.append(up)

    shutil.copyfile(LGCOMM, work / "LGCOMM.LIB")
    shutil.copyfile(WG3 / "dlib/nodef.def", work / "NODEF.DEF")

    # Compile DFCAPI units + converter units with Borland C++ 5.0 BCC
    compile_units(work, dfc_names + user_names, wine_prefix)

    # Pack LDFCAPI.LIB and link each converter EXE with TLINK 7.1
    bat = ["B:\\BIN\\TLIB LDFCAPI.LIB +CVTDATF.OBJ +TAKE.OBJ +DFCDISP.OBJ +DFCCUST.OBJ /0 > TLIB.LOG"]
    for name in selected:
        lnk = [
            f"B:\\LIB\\C0L.OBJ {name}.OBJ",
            f"{name}.EXE",
            f"{name}.MAP",
            "LGCOMM EMU MATHL CL LDFCAPI /m /n /s /Tde",
            "NODEF.DEF",
        ]
        (work / f"{name}.LNK").write_bytes(("\r\n".join(lnk) + "\r\n").encode("ascii"))
        bat.append(f"B:\\BIN\\TLINK -LC:;B:\\LIB @{name}.LNK > {name}_L.LOG")

    run_dosbox(work, bat)

    all_ok = True
    for name in selected:
        exe_name = TARGETS[name][2]
        built = work / exe_name
        ref_file = REF / exe_name
        out_file = OUT / exe_name
        if not built.exists():
            print(f"FAIL {exe_name}: not produced by TLINK")
            print((work / f"{name}_L.LOG").read_text("cp437", "replace"))
            all_ok = False
            continue
        shutil.copyfile(built, out_file)
        rc = subprocess.run(["cmp", "-s", str(ref_file), str(out_file)]).returncode
        ref_bytes = ref_file.read_bytes()
        out_bytes = out_file.read_bytes()
        if rc == 0:
            print(f"MATCH {exe_name}: {len(out_bytes)} bytes, sha256={digest(out_bytes)}, cmp -s exit 0")
        else:
            all_ok = False
            # Quick diagnostic
            nmin = min(len(ref_bytes), len(out_bytes))
            first_diff = next((i for i in range(nmin) if ref_bytes[i] != out_bytes[i]), nmin)
            ndiffs = sum(1 for i in range(nmin) if ref_bytes[i] != out_bytes[i]) + abs(len(ref_bytes) - len(out_bytes))
            print(f"DIFF  {exe_name}: ref={len(ref_bytes)} out={len(out_bytes)} diffs={ndiffs} first_diff={first_diff:#x}")

    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
