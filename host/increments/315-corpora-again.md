# 315 ZEUS/WEGA 3.3: the corpora once more

## Status

active since 2026-12-30 (owner); after 310, before 318.

## Goal

When the faults are fixed (310), all corpora are gone over once more: what they do not test yet, and what they leave out only because of a fault that is gone.

## Done when

- Every corpus was looked at: its gaps are closed, or stand in its `findings.json` with the reason.
- No case is left out, cut or marked because of an issue that is closed.
- The frozen inputs of the compiler passes reach 85 % of the branches, or what is missing is named as out of reach.

## Steps

1. [x] (2026-12-30, Log) What is left out today: `NATIVE_NA`, `EXCLUDE`, `PASS_UNDEF`, `GOPT_ENDS`, the marks `differs.SYSTEM.json`, the notes "no cases" of the issues; each one held against the issues closed in 310, and the case taken in.
2. [ ] Measured what the corpora reach of their programs, to find the weak ones. The compiler passes have host ports (gcov); how it is measured for a program that runs in the emulator only is open
   (a guess: the addresses z8k-emu runs through, held against the symbols of the program).
3. [ ] The weak corpora extended, the ones with the largest gaps first.
4. [ ] The second round for the compiler passes. A fault keeps branches out of reach until 310, as what follows it is undefined and not the same on both sides: #62 (about 170 branches of cas), #503 and #504 (codgen
   behind gopt).
5. [ ] The new expectations recorded in the form of 301.

## Log

- 2026-12-27: planned (owner).
- 2026-12-30: begun (owner). Step 1: of the skip lists of the compiler passes only the runs are left that print addresses of the program (codgen `-eee`, debug output of gopt) and `as -f` with an option as its argument; cpp and plzsys run 10 cases more, 138 entries of cas and cparse had no file any more.
  `RC_UNDEFINED` (20 corpora did not compare the exit status) is gone: 4 programs were mended long ago, the others and 20 more with the same fault now (#874; the recorded status of getfile was 50, of uusub 255). "Too many page numbers" of nroff has its case and showed that the messages about the
  options were lost (#875). `HOST_KNOWN` and `NATIVE_NA` have no closed issue. The dead inputs of `corpusc.py` (`EXCLUDE`, `PASS_UNDEF`, `GOPT_ENDS`) are deleted.
- 2026-12-30: step 2: `host/tools/corpuscov.py` measures again; it takes the directory of the sources from the tree of the build, not from the `COVERAGE` tables deleted in 302.
