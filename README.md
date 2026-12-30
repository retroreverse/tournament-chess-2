# Tournament Chess II (`TTICHS.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Tournament Chess II |
| **DLL / Binary ID(s)** | `TTICHS.DLL` |
| **Version(s)** | 5.00 (1997/1998) |
| **DOS Platform** | Yes (BC++ 5.0 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full (terse comments) |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (3 merged files, 0 DOS-only, 0 NT-only) |
| **Support Utilities** | `TTICHSPL.EXE` (byte-exact) |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **DOS→NT uppercase type macros / search-and-replace artifacts:** Uses `CHAR, INT, LONG, SHORT, UCHAR, UINT, ULONG, USHORT` (often from lazy DOS 16-bit `int`/`long` → NT Win32 search-and-replace porting).
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Which archive:*
    - The DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
  - *Targets & Verification Results:*
    - Compile flags** (exact Worldgroup 3.00 `GCRULES.MAK` `OS=DOS MODEL=L` release flags):
    - DGCDOS -DGCDOSL -P-c -d -DTSC_C -ml -Tt -K -c -Ob -Oe -Os -k- -Ol -Op -w-sus -w-sig -w-pin -w-pro -g0
    - Librarian & Linker**: Borland `TLIB 4.00` and `TLINK 7.1` (`research/nt-gsbl/toolchain/BC5/BIN/`) under `dosbox-staging`,

