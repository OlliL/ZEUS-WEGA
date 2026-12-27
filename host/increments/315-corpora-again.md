# 315 ZEUS/WEGA 3.3: the corpora once more

## Status

open; after 310, before 320 (owner 2026-12-27).

## Goal

When the faults are fixed (310), all corpora are gone over once more: what they do not test yet, and what they leave out only because of a fault that is gone.

## Done when

- Every corpus was looked at: its gaps are closed, or stand in its `findings.json` with the reason.
- No case is left out, cut or marked because of an issue that is closed.
- The frozen inputs of the compiler passes reach 85 % of the branches, or what is missing is named as out of reach.

## Steps

1. [ ] What is left out today: `NATIVE_NA`, `EXCLUDE`, `PASS_UNDEF`, `GOPT_ENDS`, the marks `differs.SYSTEM.json`, the notes "no cases" of the issues; each one held against the issues closed in 310, and the case taken in.
2. [ ] Measured what the corpora reach of their programs, to find the weak ones. The compiler passes have host ports (gcov); how it is measured for a program that runs in the emulator only is open
   (a guess: the addresses z8k-emu runs through, held against the symbols of the program).
3. [ ] The weak corpora extended, the ones with the largest gaps first.
4. [ ] The second round for the compiler passes. A fault keeps branches out of reach until 310, as what follows it is undefined and not the same on both sides: #62 (about 170 branches of cas), #503 and #504 (codgen
   behind gopt).
5. [ ] The new expectations recorded in the form of 305.

## Log

- 2026-12-27: planned (owner).
