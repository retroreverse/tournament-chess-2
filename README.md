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

- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Which archive:*
    - The DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
  - *Targets & Verification Results:*
    - Compile flags** (exact Worldgroup 3.00 `GCRULES.MAK` `OS=DOS MODEL=L` release flags):
    - DGCDOS -DGCDOSL -P-c -d -DTSC_C -ml -Tt -K -c -Ob -Oe -Os -k- -Ol -Op -w-sus -w-sig -w-pin -w-pro -g0
    - Librarian & Linker**: Borland `TLIB 4.00` and `TLINK 7.1` (`research/nt-gsbl/toolchain/BC5/BIN/`) under `dosbox-staging`,

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
