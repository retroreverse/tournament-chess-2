# TTI Worldgroup 3.00 DOS Data Converters & Splitters: Byte-Exact Rebuild

**Status: all four EXEs are 100% byte-identical to their released binaries** (`cmp -s` exit 0, exact SHA-256), built from
clean, genuine C source with no post-link patching and no inline machine-code blobs.

```bash
cd /home/retroreverse/agent/dedos/reconstructions/games/tti-converters
python3 build.py                   # clean rebuild + verify all 4 targets
python3 build.py TTIBKCVT TTICHSPL # clean rebuild + verify specific targets
```

`build.py` deletes `obj/`, `out/`, and `ref/` on every run, verifies SHA-256 digests of all toolchain and SDK inputs,
extracts fresh reference EXEs from the read-only vendor archives into `ref/`, compiles Worldgroup 3.00 `LDFCAPI.LIB` and
all four TTI utility sources with Borland C++ 5.0, links each EXE with TLINK 7.1, copies the linker's own outputs to `out/`,
and exits 0 only if every target matches `cmp -s ref/<EXE> out/<EXE>` with exit 0.

## Targets & Verification Results

All archives are read-only under `/home/retroreverse/Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/`:

| Target | Archive / Inner ZIP | Output EXE | Size (bytes) | SHA-256 (rebuilt = reference) | `cmp -s` | Source |
|---|---|---|---:|---|---|---|
| `TTIBKCVT` | `Professional Backgammon/Professional Backgammon 3.06 DOS [6220c3].zip` → `GAMMON.ZIP` | `out/TTIBKCVT.EXE` | 142,106 | `43f4d780ceb7971c8d9d51225362d7ff59965c053b3e43c05dd85c5d41aae71d` | 0 | `src/TTIBKCVT.C` |
| `TTICKCVT` | `Tournament Checkers/Tournament Checkers 3.20 DOS.zip` → `CHECKERS.ZIP` | `out/TTICKCVT.EXE` | 141,786 | `5bebfd4d72629de08e6a03fefbd2d0706b1b92200180f2279809d87dfd09ff62` | 0 | `src/TTICKCVT.C` |
| `TTIOTCVT` | `Tournament Othello/Tournament Othello 3.00 DOS.zip` → `OTHELLO.ZIP` | `out/TTIOTCVT.EXE` | 141,690 | `5aebf15379f6994564d5f8b90815b1df3187839a7b2408131361fdf446465046` | 0 | `src/TTIOTCVT.C` |
| `TTICHSPL` | `Tournament Chess II/Tournament Chess II 5.00 DOS.zip` → `CHESS.ZIP` | `out/TTICHSPL.EXE` | 141,882 | `8e9e0868e232c552f263ab99e64272de2e58b8e5ba991253009e9378a2ea82c6` | 0 | `src/TTICHSPL.C` |

## Architecture & What Each Utility Does

All four utilities are 16-bit DOS large-model (`-ml`) Worldgroup 3.00 custom data file conversion (`DFCAPI`) executables
invoked by `WGSDFCVT.EXE` via their respective `WGSDFCVT/*.CVT` templates (`CustomConvert:`). Each program follows
Galacticomm's `WGSGDCVT.C` custom converter template (`dfcCustInit`, `dfcOpenFiles`, `dfaCountRec`, `dfcChkDskSpc`,
`dfcSupFlags`, `dfaStepLO`/`dfaStepNX` loop using `takeInit`/`takeChar`/`takeShort`/`takeUtil`, `dfaInsert`, `dfaClose`,
`dfcClrRecs`, `clsvid`):

- **`src/TTIBKCVT.C`** (`TTIBKCVT.EXE`, 1,152 bytes user code): Converts Pro Backgammon 2.0 `TTIBAKGM.DAT` (400-byte records
  with 14-byte per-player spare fields and 167-byte trailing spare) to WG 3.00 `TTIBKGM2.DAT` (205-byte `struct game`).
  Calls `catastro("TTIBKCVT: Error reading record %lu in %s!", currec, argv[DSTIDX])` on conversion failure.
- **`src/TTICKCVT.C`** (`TTICKCVT.EXE`, 877 bytes user code): Converts Tournament Checkers 2.0 `TTICHKGM.DAT` (450-byte
  records with 39-byte per-player spare and 95-byte trailing spare, and reordered fields) to WG 3.00 `TTICHEKG.DAT`
  (277-byte `struct game`).
- **`src/TTIOTCVT.C`** (`TTIOTCVT.EXE`, 787 bytes user code): Converts Tournament Othello 2.0 `TTIOTHGM.DAT` (450-byte source
  buffer, 43-byte per-player spare and 110-byte trailing spare) to WG 3.00 `TTIOTHG2.DAT` (269-byte `struct othgame`, with
  30-byte `move` field).
- **`src/TTICHSPL.C`** (`TTICHSPL.EXE`, 947 bytes user code): Converts Tournament Chess II 2.0 `TTICPL.DAT` (300-byte records
  storing `rating`, `points`, and `lowest` as 8-byte IEEE `double`s, with `games` after `finished` and 228-byte trailing
  spare) to WG 3.00 `TTICPL2.DAT` (60-byte `struct player` with 32-bit `LONG`/`ULONG` `rating`, `points`, `lowest`).
  Calls `catastro("TTICHSPL: Error getting source data!")` on conversion failure.

## Toolchain & Flags

- **Compiler**: Borland C++ 5.00 (first release, Feb 21 1996) `BCC.EXE` (`research/dos-ico/toolchain/BC50/BIN/BCC.EXE`,
  SHA-256 `572bd0ef40a380cc...`), run under Wine in a private prefix (`obj/.wine/`).
  - Note: BC 5.01 (`Aug 8 1996`, SHA-256 `538956c3...`) emits 5-byte `test word ptr [bp-x], 1` (`f7 46 xx 01 00`) for
    `if (cvtflg&1)`, whereas BC 5.00 emits 4-byte `test byte ptr [bp-x], 1` (`f6 46 xx 01`) matching both the released TTI
    converters and Galacticomm's own WG 3.00 `WGSGDCVT.EXE`.
- **Compile flags** (exact Worldgroup 3.00 `GCRULES.MAK` `OS=DOS MODEL=L` release flags):
  ```
  -DGCDOS -DGCDOSL -P-c -d -DTSC_C -ml -Tt -K -c -Ob -Oe -Os -k- -Ol -Op -w-sus -w-sig -w-pin -w-pro -g0
  ```
- **Librarian & Linker**: Borland `TLIB 4.00` and `TLINK 7.1` (`research/nt-gsbl/toolchain/BC5/BIN/`) under `dosbox-staging`,
  linking `C0L.OBJ`, `<TARGET>.OBJ`, Worldgroup 3.00 `LGCOMM.LIB` (`research/wg-astring/ref/kits/k300/lgcomm.lib`),
  Borland `EMU.LIB`, `MATHL.LIB`, `CL.LIB`, and `LDFCAPI.LIB` (built fresh from Worldgroup 3.00 SDK `cvtdatf.c`, `take.c`,
  `dfcdisp.c`, `dfccust.c` in `reconstructions/wg-cs-gcspcli/donor/full/wg-3.00/server/wgsrc/`):
  ```
  TLIB LDFCAPI.LIB +CVTDATF.OBJ +TAKE.OBJ +DFCDISP.OBJ +DFCCUST.OBJ /0
  TLINK -LC:;B:\LIB @<TARGET>.LNK
  ```
  with response file:
  ```
  B:\LIB\C0L.OBJ <TARGET>.OBJ
  <TARGET>.EXE
  <TARGET>.MAP
  LGCOMM EMU MATHL CL LDFCAPI /m /n /s /Tde
  NODEF.DEF
  ```

## Notes

- Zero registration codes or activation constants are present or inspected.
- Reference archives were only read; nothing was committed or pushed to git.
