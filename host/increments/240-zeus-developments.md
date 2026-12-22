# 240 ZEUS 3.21: the further developments

## Status

open (after 230). Planned 2026-12-22 (increment 200, stage 4 of the owner). Cut into increments of its own when it is begun.

## Goal

The packages of stage 4 of `host/ZEUSPKG.md` (97 packages, 858 files: a newer SCCS revision in ZEUS, or files only ZEUS has)
byte-identical with ZEUS 3.21.

## Done when

- Every file of stage 4 exact against ZEUS 3.21; WEGA's own changes of a package kept (`src/wega` beside `src/zeus`, 178).
- The changelog names what each package changes in content and function; the issues of the bugs it fixes are closed.

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 4); `178-final-structure.md` (placement: a package of ZEUS that WEGA developed itself).

## Known

- Three parts (2026-12-22): (a) the commands with a newer revision, most of them one file (about 70: sh, csh, ed, find, fsck, mkfs,
  ps, getty, init, login, ...); (b) the large packages: text 70 files (nroff, troff, the macros), acct 29, sccs 27, uucp 19, ex 7,
  queuer 6, tabset 6, backend, problems, remote 4 each; (c) what only ZEUS has: learn (538 files, the lessons), games (46), vtz,
  voldump, taper, reserv, 300/300s/450, crash, which, last, leave, ...
- The sources: System III (`tmp/sys3`) and Plexus (`tmp/plexus`) as for WEGA; for the new packages also 4.1BSD and System V
  (`tmp/sysv`, the unix-history-archive).

## Steps

1. [ ] The cut into increments (by size and by what depends on what).

## Decisions

## Log

- 2026-12-22: planned.
