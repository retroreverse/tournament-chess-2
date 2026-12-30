# Tournament Chess II 5.00 for Worldgroup NT (1998-03-19): HANDOFF (2026-12-23)

**Status: byte-identical.** `out/ttichs.DLL` is TLINK32's own output, 73,728 bytes, `cmp -s` exit 0.
SHA-256, built and released: `c5c9e5fc27d390dd192644fc13dc92301fbd4f266069a5272df4dc7e1776e117`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section
    python3 -B tools/fdiff.py    # function by function, addresses masked

## Which archive

| Archive | `TTICHS.DLL` linked | SHA-256 starts | |
|---|---|---|---|
| `[87b339]` | 1998-03-19 10:58:26 | `c5c9e5fc27d390dd` | **the target**: newest, in `TTICHS.Z` |
| `[e5ada5]` | 1997-03-04 13:02:10 | `edd343f92753889f` | older source and SDK, in `CHESS.Z` |
| `[fd82fd]` | 1996-12-06 15:20:50 | `b848849ef1478077` | differs from `[e5ada5]` in two DATA bytes and the time stamp |

None of the three DLLs contains the text "Elwynor". The `.MDF` of the target names Galacticomm as developer, as the 1997 one
does; the `.MSG` names Tessier Technologies.

## Files

- `src/CHESS.C`, `src/CHESS.H`: the game and the agent for the Windows client program.
- `src/LICENSE.H`: the activation check, included by `CHESS.C`. **Do not publish or commit it.**
  The same goes for `ref/`, `obj/`, `out/` and `vendor/` (vendor files).
- `TTICHS.H` (message numbers) is generated in `obj/` from the archive's `TTICHS.MSG`.
- `vendor/`: headers, `wgserver.def` and `galgsbl.def` of the Worldgroup 3.10 NT kit (`research/wg310-nt`), with their hashes.
- `tools/`: `iszextract.py` is part of the build, the rest are working aids. `fdiff.py` never shows `is_activated()`;
  `dis.py` would, so keep it away from that function.

## Toolchain

Borland C++ 5.0, first release, under Wine: the kit and flags of `../tournament-checkers-nt`. `build.py` checks the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file: `c0d32.obj CHESS.OBJ`, then `cw32mti import32 wgserver galgsbl`.
  The export table has the name as `ttichs.DLL`, so that is the output's name.
- **The SDK is Worldgroup 3.10**, not the 3.00 of Checkers and Othello: `instat()` returns a `GBOOL`, and the import is
  spelled `galgsbl.dll`. That spelling comes from the file name of `galgsbl.def`, which names no library.
- libfaketime holds 1998-03-19 10:58:26 (UTC). TimeDateStamp `574d2473` is Borland's: DOS date in the low word, DOS time
  in the high word. Tools that read it as Unix time show 2016.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.
- `-4` for `-3`, or leaving out `-Ol`, `-Oc`, `-Oe`, `-Ob`, `-Z` or `-Om`, made no difference in the instructions compared,
  so the match does not prove them. `-Ot` and `-d` do matter.

## Differences from the DOS source (`../tournament-chess2-dos/SRC`)

The texts and commands are the same. What differs:

- Behaviour, all three changed after the 1997 NT DLL as well: `create_game` stores today's date as the start (was
  `--/--/--`), `take_seat` no longer sets the start date, and the loop in `new_rating` has a signed counter.
- Types: records, session data, game numbers and most flags are `SHORT`; squares, sides and most loop variables are
  32-bit `int`. The client's field tables have the aligned offsets.
- Data: the text pointers of `draw_board` are uninitialized, `spare` is gone, and `LICENSE.H` has other constants.
- Same logic, other form, because BCC32 compiles the forms differently: mostly early returns for nested tests in
  `chess_input`, `agent_read`, `agent_write`, `global_command`, `list_step`, `client_list`, `client_join`, `pawn_blocked`.
  Whether these forms also give the DOS module was not tried.

## What the bytes say about the source

- Assignments marked "No effect" leave no trace but the order of the registers. They are needed for the match. That there
  was one is sound; which variable or value it was is a guess.
- `x+=1` and `x++` compile differently when the operand contains a call (`count_result`).

## Limits

- The match proves code and data, not names, comments or layout.
- The DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
