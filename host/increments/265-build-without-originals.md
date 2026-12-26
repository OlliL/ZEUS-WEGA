# 265 The build without the originals: checkall and the release by one way

## Status

open, active (2026-12-26, owner), before 270: found by the first `make release` of 3.21.

## Goal

"WEGA 3.1 is dead" (owner): everything runs with 3.21. No build takes a tool, a library or a file of `tmp/wega31_root`; what needs a part of 3.1 takes it from `old/` (SRC-15).

## Done when

- `checkall.sh` and `make release` build by the same script, `host/tools/selfbuild.sh`; the originals are only compared with.
- ZEUS made this way is identical in all 1847 files; the full run is green with the shipped trees made by the compiler of 3.21.
- `make -C host oldroot`, `src`, `wbin` and `oldcc.sh matrix` go the same way.

## Read first

`host/tools/selfbuild.sh`; `old/OLDCC.md`, "vw"; `180-release.md`, step 4 (the C99 tools).

## Known

- Until now only `make release` built with the C99 tools of `host/` (180); checkall had the originals of WEGA 3.1 under the emulator as cc, scc, cas, ld, sld, as, ar, yacc, ... Since 210 the tools of 3.21
  (and the C99 ones, which follow them) differ from those of 3.1, and `make release` had not been run since: checkall could not see what follows.
- Measured with the tools of 3.21 as the system, ZEUS: 31 of 1847 files differed. 18 by the drivers ccvm, ccvq, ccvz, ccvl, sccvl, which took popt, codgen, cparse of the system; 13 by `CC = cc` in the Makefiles of
  `old/lib/oldlibc` (doprnt 0_4, 0_9, 0_10, filbuf 0_5, malloc 0_7). With both on vw: 1847 identical. A native build on ZEUS 3.21 would have had the same faults.
- The cpp of 3.21 tells names apart up to 64 characters, that of 3.1 up to 8: `timex.c` had CPU_KERNEL for CPU_KERNAL of the header and did not compile.
- The command line of the old drivers (`cmd[200]`) was too short for the longer paths: 1000 there.
- adventure copies its texts with `/bin/cat` of the system, nroff and troff read their tables of `/usr/lib` when the macros are packed: both are in the root of the build.

## Steps

1. [x] The old drivers and `old/lib` on vw; the first vw in stage1.
2. [x] `host/tools/selfbuild.sh`; `release.sh` and `checkall.sh` on it.
3. [x] `expected-wega321.csv` without sizes and checksums (GEN-2); the images are checked against the install tree.
4. [x] `checkall.sh -b` (313 s: ZEUS 1847 identical).
5. [x] `make -C host oldroot`, `src`, `wbin` (now in `tmp/self`; `tmp/oldroot`, `tmp/wbin` are no longer used), and `oldcc.sh matrix` (hbin.sh logs the C99 tools too; the 680 modules of cc and scc
   made again are those of the build, the tables stay as they were).
6. [ ] The full run.

## Decisions

- 2026-12-26 (owner): the old drivers take nothing of ZEUS or of the system but the old programs in `old/` that are the state of 3.1. `src/wega` builds with the shipped compiler of 3.21 by definition. WEGA has no
  differences to any list: it need not be byte-identical.
- The originals stay the reference of the corpora (the program compared with, and the root its cases run in).

## Log

- 2026-12-26: steps 1 to 3; from an empty directory, no original tool: ZEUS 1847 identical, WEGA 1817 of 1817 files there, the parts of vw the same as before.
- 2026-12-26: steps 4 and 5. The matrix first gave 0 witnesses for OLD_D65 in ccvq: a pass is compiled by the cc of the system, now a C99 tool, and its calls were not made again without the switch.
