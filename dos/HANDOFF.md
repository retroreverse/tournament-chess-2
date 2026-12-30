# Tournament Chess II 5.00 for Worldgroup 3 DOS (1997-03-04): HANDOFF (2026-12-23)

**Status: byte-identical.** `TTICHS.DLL` is TLINK's own output, 107,012 bytes, `cmp -s` exit 0.
SHA-256, built and released: `bdfb086b11f5ea0755fa6ac184402610075d10b509dc1e2517e3e226855af605`.

    python3 build.py        # deletes build/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

## Files

- `SRC/CHESS.C`: the game and the agent for the Windows client program. `SRC/CHESS.H`: records, constants.
- `SRC/LICENSE.H`: the activation check, included by `CHESS.C`. **Do not publish or commit it.**
  The same goes for `TTICHS.DLL`, `ref/` and `build/` (vendor files).
- `archive.py` reads the release, `prepare.py` stages the inputs, `dos.py` runs DOSBox, `ne.py` reads NE files.
- `analysis/`: not used by the build. `fdiff.py` compares function by function and skips the activation check;
  `nedis.py` and `decomp.py` do not skip it, so do not paste their output for segment 2 from 0xdc6d to 0xdd43.

The message numbers come from the release's `TTICHS.MSG`, through the SDK's `WGSMSX.EXE`.

## Toolchain

| Tool | Version | SHA-256 starts |
|---|---|---|
| `BCC.EXE` | Borland C++ 5.0, run under Wine | `572bd0ef40a380cc` |
| `TLINK.EXE` | 7.1.28.1 (Borland C++ 5.0, January 1996), DOSBox | `2c08d71aa70892d7` |
| `IMPLIB.EXE` | same kit, DOSBox | `76bf4f869de38ccd` |
| `TASM.EXE` | 4.0, start-up object only, DOSBox | `30b5dd70bb8d9770` |
| `PHAPI.LIB` | Phar Lap 286 3.12, BC4 set | `9a3858381611d55b` |

Headers, `.DEF` files and `WGSMSX.EXE` are the Worldgroup 3.00 DOS SDK's. The flags are its `GCRULES.MAK`
(`OS=DOS MODEL=P`): `-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`, plus
warning switches and `-g0`. Link: `C0WGDLL CHESS`, `PHAPI WGSERVER GALGSBL`, `/m /n /s /Twd`, `NODEF.DEF`.
Nothing is changed after the link. Other Borland versions were not tried.

**Reconstructed input:** the SDK links `bc5\lib\c0phdll.obj`, and no copy is known here. `C0WGDLL.OBJ` is assembled from
`research/dos-gsbl-wg3/src96/c0wgdll.asm`. It is the only assembly in the build.

## What the bytes say about the source

- `player.rating` is signed, `points` and `lowest` are unsigned.
- `for (turn=0,i=0 ; ...)` and `for (i=0,k=0 ; ...)`: the order of the two stores decides whether the compiler keeps
  the first test of the loop. Do not tidy them.
- With equal use counts the local declared first gets the register, so the order of declarations matters.
- The match proves code and data, not names, comments or layout.

## Found in the original, and kept (marked "Original:" in the source)

- The global command `show user` without a name lists nothing.
- `show_others` tests `usaptr->flags` for `ISGCSU`; `usrptr->flags` is meant.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
