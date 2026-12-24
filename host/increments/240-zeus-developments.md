# 240 ZEUS 3.21: the further developments

## Status

active; closed together with 230 by one full run at the end of both (owner 2026-12-24); begun on 2026-12-24 with learn and the games (see the log). Planned 2026-12-22 (increment 200, stage 4 of the owner). Cut into increments of its own when it is begun.

## Goal

The packages of stage 4 of `host/ZEUSPKG.md` (97 packages, 858 files: a newer SCCS revision in ZEUS, or files only ZEUS has)
byte-identical with ZEUS 3.21.

## Done when

- Every file of stage 4 exact against ZEUS 3.21; WEGA's own changes of a package kept (`src/wega` beside `src/zeus`, 178).
- The changelog names what each package changes in content and function; the issues of the bugs it fixes are closed.
- The programs put aside (list below) are solved: each byte-identical, or the owner has decided about it (owner 2026-12-24).

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 4); `178-final-structure.md` (placement: a package of ZEUS that WEGA developed itself).

## Known

- Three parts (2026-12-22): (a) the commands with a newer revision, most of them one file (about 70: sh, csh, ed, find, fsck, mkfs,
  ps, getty, init, login, ...); (b) the large packages: text 70 files (nroff, troff, the macros), acct 29, sccs 27, uucp 19, ex 7,
  queuer 6, tabset 6, backend, problems, remote 4 each; (c) what only ZEUS has: learn (538 files, the lessons), games (46), vtz,
  voldump, taper, reserv, 300/300s/450, crash, which, last, leave, ...
- From stage 3 (230; owner 2026-12-24): `usr/pub/voldump`, `usr/pub/voldump.run` (package dump).
- Moved to 250 (owner 2026-12-24): `usr/stand/boot` (package standalone).
- The sources: System III (`tmp/sys3`) and Plexus (`tmp/plexus`) as for WEGA; for the new packages also 4.1BSD and System V
  (`tmp/sysv`, the unix-history-archive).

## Steps

Order (owner 2026-12-24): first everything as far as source changes carry (HOWTO_reconstruct.md, chapter 3), what stays open is put aside; the search in detail (chapters 5 and 6) comes last,
for all that is put aside together.

1. [x] Scripts and data: makenewfs, mkmt, package, reservrc, taperrc, termcap.others, ddate, voldump, voldump.run, tabset (4), term/tab300-12.
2. [x] The programs: taper and reserv (one file), mktape, model, wbz, prom, slink, isrio, SYS, vtzset (with usr/lib/vtz).
3. [x] vhm (byte-identical, written from the binary; libcurses-v1 got the five members it needs); adventure (`src/common/cmd/games/adv`, from 4.1cBSD; libc-v25 got 24 modules,
   owner: yes): /usr/games/adventure and lib/advsaver byte-identical, lib/adventure and lib/advheader put aside.
4. [ ] What is put aside (table below), with the witnesses of 2 and 3.
5. [ ] The one full run for 230 and 240.

## Put aside, to be solved before the end of this increment

They differ by the state of the compiler, as far as known not by the source. At the end they are looked at together (also with acctcom and acctdusg, 230): programs of the same time can show the same compiler, which one
alone does not prove. A new compiler, or a switch in another one than vz, only with the owner.

| Program | What differs | Measured in |
|---|---|---|
| `usr/games/arithmetic` | 3 places in main and skrand; between ccv0 and ccv0p | `compare/arithmetic/findings.json` |
| `usr/games/backgammon` | 3 functions (moverecord, prtmov, eval): constant offsets taken together, ccv0 does not | `compare/backgammon/findings.json` |
| `usr/games/lib/adventure` | 4 functions (linkdata, score, checkhints, liq2), the order of 4 variables of the bss; between ccv0p and ccv0z, like arithmetic | `compare/adventure/SWITCH_CANDIDATES.md` |
| `usr/games/lib/advheader` | 5 bytes: the header of another build (data 2 bytes longer than in lib/adventure) | `compare/adventure/SWITCH_CANDIDATES.md` |
| `usr/games/hangman` | 2 functions (startnew, pscore): a float kept in its register, ccv0p does not; the incomplete OLD_D22 of ccv0p | `compare/hangman/findings.json` |

## Decisions

## Log

- 2026-12-22: planned.
- 2026-12-24: begun with what has its source in the unix-history-archive (own decision in the night, after the list of 230 was through):
  learn, byte-identical with all 538 files (V7, ccvm, libc-v12; tee, ftuser/count, ftuser/fetch ccv0 without -O, libc-v1). Issues #680, #681.
  Measured for the games (own code against V7, by driver): wump 100 % ccv0p, arithmetic 98 % and quiz 96 % ccv0; they are of 08/81 to 07/82, their libc
  is older than libc-v1 (crt0 is a member inside it: the program begins with main; 13 or so other members: filbuf, flsbuf, setbuf, cnvt, strlen ...).
  So the games need a new old libc (a libc-v0, `libc.py cut`), no new compiler: to be decided. fortune is not that of V7, craps, backgammon and hangman are
  not measured; adventure and vhm have no source found.
- 2026-12-24: the games (`src/common/cmd/games`, both systems): craps (Plexus), quiz, wump (V7), fortune (own source, not that of 3BSD) byte-identical, with quiz.k and
  fortunes; new libc-v24 and libc-v25 (owner: yes), libc-v1 with rand. Open in OPEN_ZEUS: arithmetic (3 places), hangman (2 functions), backgammon (3 functions): places
  where the compiler was another one than ccv0 and ccv0p; no source form gives them, no new switch made (owner: only in vz). Not begun: vhm, adventure (no
  source found). Corpora arithmetic, backgammon, craps, fortune, hangman, quiz, wump; issues #684 to #690. The owner: no further program for now.
- 2026-12-24: a German learn for the WEGA/VMX exists (owner's archive, 1988/89, two states). The newer tree `unixlear` fits our lessons: same lesson numbers and mostly the
  same steps: files 75 of 75, morefiles 45 of 45, editor 164 of 242 (complete in itself, ends earlier), C 51 of 59 with 10 of its own; no eqn, macros, ftuser. Tried with our
  learn on WEGA: files, C, editor run on from lesson to lesson. It needs /usr/lib/learn/newpage (a script with `true`); 14 lessons speak of VMX. The messages of learn are translated there too.
  Done (owner: yes): the program with eqn, ftuser, macros stays in src/common/cmd/learn; messages.h and the courses files, morefiles, editor, C are in src/zeus/cmd/learn (English)
  and src/wega/cmd/learn (German, with lcount and newpage). VMX is WEGA there. Checked: every one of the 345 lessons started by our learn; the 34 sample programs of the course C given
  as the answer: taken, after corrections of the old texts (typing errors in the samples, `#print` with tabs behind it, 13.1a had no check). `learn COURSE N` begins with the lesson behind N.
  Issue #692 (lcount is missing in ZEUS).
- 2026-12-24: step 1 done, each file by `cmp`: the scripts for the disks and tapes of the S8000 in src/zeus/cmd (WEGA has no such devices), termcap.others and four files of tabset for both systems;
  tab300-12 under its right name (WEGA keeps tab-12 beside it). makenewfs is installed with 700 (004 in the root: it locks itself after its run). Issues #694 (mkmt), #695 (voldump).
- 2026-12-24: reserv (taper is a link), byte-identical: no source found, written from the binary; ccvq, src/zeus/cmd. Corpus reserv: 19 cases, with reserving, freeing and the queue. For it the
  emulator keeps a node of mode 0 a node; as this makes the store of the corpora cold, the easy entries of increment 255 were built with it (owner). Issues #696, #697.
- 2026-12-24: mktape, model, wbz, byte-identical: written from the binaries; the libc of the system; ccvq (model with every compiler from ccvz to cc, mktape and wbz with ccvm to cc). In src/zeus/cmd: the
  tape units, the CPU board and block 0 of the S8000. Corpora model (14 cases), mktape (7), wbz (13); for them the emulator has `machine: board` (the switch and the flags of syscon, the type of
  the disk drives). Issue #698.
- 2026-12-24: SYS, isrio, vtzset, prom (07/82), slink (05/83), byte-identical: no source known, written from the binaries. They need nothing of the S8000: src/common/cmd, for WEGA too (Make.usr.bin.3), with
  the files of /usr/lib/vtz. SYS, isrio, vtzset, prom: ccv0 (ccv0z gives the same), libc-v1; getchar (SYS), which libc-v1 does not have, and fputc (vtzset), which it has further behind, are linked in front of
  it as objects (GETCHAR_V1, FPUTC_V1), the library is unchanged. slink: ccv1 (ccv1p gives the same), libc-v9. The second half of prom is LOAD (comm.d/LOAD.c) without its answers. Corpora SYS 9 cases,
  isrio 6, vtzset 24, prom 28, slink 20. Issues #699 to #702.
