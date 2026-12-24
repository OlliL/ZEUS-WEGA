# 220 ZEUS 3.21: the packages that differ only in the copyright and crt0 strings

## Status

active (2026-12-23). Planned 2026-12-22 (increment 200, stage 2 of the owner).

## Goal

Every package of stage 2 of `host/ZEUSPKG.md` (142 packages, 158 files: byte-identical, or only the copyright and the crt0 strings
differ) byte-identical with ZEUS 3.21 from the sources of WEGA with the strings of ZEUS: the sources take ZEUS's SCCS lines, crt0
stamps and copyright, for both systems (owner 2026-12-22: no distinction between WEGA and ZEUS in strings the user does not see).

## Done when

- Every file of stage 2 exact against ZEUS 3.21 (checkall); the corpora of WEGA as before.
- The programs put aside (below) are solved: each byte-identical, or the owner has decided about it (owner 2026-12-24).
- `VERSION` of their corpora `'3.21'`; the changelog has their entry (no change of function: one line for all of them).

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 2); `old/OLDCC.md` (the compiler of each program: ZEUS's binaries keep the compiler of
  their time, `datemap.py` on `tmp/zeus321_root`).

## Known

- The strings: the SCCS lines `... 87wega3.2` of WEGA against ZEUS's, the crt0 stamp (`crt0.s Rev : 3.21`), the Zilog copyright
  (`wegarootcmp.py`, `COPYRIGHT`). They are written into the sources as ZEUS has them; no variable, no `#ifdef` by system for them.

## Steps

1. [x] The strings of ZEUS into the sources (the SCCS lines, the crt0 list).
2. [x] The programs that miss only a few bytes behind that; what differs by system (`#ifdef ZEUS`, `src/vdef.sh`).
3. [x] The text files: ZEUS's; the lines of a system by `src/common/etc/sys.sh`; the word lists of spell; the macro packages of System V.
4. [ ] The corpora of the identical programs on ZEUS (`SYSTEM = 'zeus'`, `VERSION = '3.21'`); a full checkall.
5. [ ] The programs put aside, gone through for the last time when the other programs of 230 and 240 are done.

## Put aside, to be solved before the end of this increment (owner 2026-12-24)

They come from 230 and 240; the list is kept here only. What was measured stands in the log named. All of them differ by the state of the compiler, not by the source as far as known.
At the end all of them are looked at together: programs of the same time can show the same compiler, which one alone does not prove. A new compiler, or a switch in
another one than vz, only with the owner.

| Program | What differs | Measured in |
|---|---|---|
| `bin/acctcom` | 146 bytes, the data of regex.o: frames of v1, strings of vm | 230 |
| `usr/lib/acct/acctdusg` | 4 bytes in inblks: ccvm with OLD_D72 | 230 |
| `usr/games/arithmetic` | 3 places in main and skrand; between ccv0 and ccv0p | 240, `compare/arithmetic/findings.json` |
| `usr/games/backgammon` | 3 functions (moverecord, prtmov, eval): constant offsets taken together, ccv0 does not | 240, `compare/backgammon/findings.json` |
| `usr/games/hangman` | 2 functions (startnew, pscore): a float kept in its register, ccv0p does not; the incomplete OLD_D22 of ccv0p | 240, `compare/hangman/findings.json` |

## Decisions

- 2026-12-23 (own, the owner asleep): a string the user sees or that names the system (`/wega`, "WEGA T/S assembly", U8000, "wega compatible",
  the `wega` of m4) stays by system: `#ifdef ZEUS`. Such an object depends on the file `vdef` (`src/vdef.sh`): the ZEUS install of checkall makes it again.
- 2026-12-23 (own): site and machine configuration (L.sys, L-devices, remotelines, crontab, queuer config, holidays, units, news), the
  help of more (German in WEGA), the header of the man pages (tmac.an), the mail user of runacct and the German words of
  spell stay by system; every other text is ZEUS's in both.
- 2026-12-23 (own): the corpora of programs with `#ifdef ZEUS` (quot, timex, fsdb, kdb, m4, LOAD, uimage, plzcg) stay on WEGA: the shipped build of
  checkall is WEGA's.

## Log

- 2026-12-22: planned.
- 2026-12-23: the strings: 419 files identical with ZEUS 3.21 (233 before). Then make, fsdb, kdb, LOAD, m4, bcheck, quot, timex, uimage and the
  passes of plzcg; fsdb needs the sys/param.h of its time (`old/head/oldlobyte`, issue #610; #611: p1o of a zero word).
- 2026-12-23: the texts, each by cmp. `hstop` of ZEUS has one word more ("outpus", found by its 11 bits). mmn, mmt, vmca, osdd, ptx, ucmp.[nt].m
  from the sources of System V by its macrunch and ntar, byte-identical; `cmp.n.[dt].m`, `cmp.t.t.m` as well with ZEUS's nroff and the
  clock at 13.08.1984, `cmp.t.d.m` of ZEUS does not fit its `cmp.t.t.m` (issue #612): they come with the nroff of ZEUS (240).
- 2026-12-23: the emulator: ustat (the ed of ZEUS asks before it writes) and the right to execute in a tree of another user of the host.
- 2026-12-23: checkall -b (s220b): all of ZEUS's files as listed but `llib-lc.ln`: the text of ZEUS has the comment and /*LINTLIBRARY*/ in two
  lines, the sed of the Makefile is gone (identical). The 177 corpora on ZEUS_ROOT: the expectations that named WEGA's tree adapted (utmp hidden by
  `.wh.utmp`, whoami, whatis, sact, the mode of mvdir); `ENV` of corpus.py takes None (as: TZ moves the stack its nest cases overflow).
