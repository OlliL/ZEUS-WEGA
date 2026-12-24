# arithmetic (ZEUS 3.21): candidates for the compiler

Measured 2026-12-24 on ccv0p -O with single switches of its codgen taken out (in copies, no pass changed). The best set, ccv0p without D16A, D3AW and D3KC, leaves
two blocks and 8 bytes of data; craps, quiz, fortune, wump stay byte-identical with it (their objects do not change).

| | Behaviour | Mechanism, pass | Witnesses | Status |
|---|---|---|---|---|
| K1 | `++k%20`: `inc` in the frame, not ld, inc, ld | no D16A (codgen) | main, 0x278 | measured: gone without D16A |
| K2 | skrand: one load of the parameter less | no D3AW and no D3KC, both needed (codgen) | skrand, 0x3a8 of the build | measured: gone without both |
| K3 | `left[range] = left[i]; right[range++] = right[j]` over r1, though r0 is free | unknown (codgen, getreg); none of the 55 switches of v0p taken out one at a time gives r1 (D3J, D3K, D3KR: the pass does not build without; D6T: no object) | main, 0x21e, 0x232 | candidate; V7, System III, Plexus, System V and the BSDs have the same two lines |
| K4 | two double constants 0.0 at the start of the data, ours has one (data 1032, 1024) | guess: the constant of `rights + wrongs == 0.` is written although the compare does not use it; D12K writes the constants at their statements | data, offset 92 | candidate |

Not the reason: a mixture of the passes (cparse of v0, v0p, v1 with codgen of v0, v0a, v0p, v0z, v1, v1c, v1j, v1l; popt of v0p).

## State of 2026-12-24, evening: every difference is known

In copies (no pass changed) ccv0z with the four changes below gives the original but for one byte, that of row 4 (cmp, behind `codesz`):

| | Change | Pass | Counter-check |
|---|---|---|---|
| 1 | `OLD_D22` (double arguments in rq4) | cparse, codgen | the other programs of ccv0z have no doubles in their sources (grep); not run again |
| 2 | K4: equal double constants are not merged (`fltlab`) | cparse | as 1 |
| 3 | K3: the scratch word of an assignment memory to memory (template 011, not for bytes) takes r1 when only the pair rr0 is free | codgen | contradicts adventure (08/81) and plz, byte-identical with ccv0z: `ld r0,_dloc(r2); ld _odloc(r3),r0`, the same register lists |
| 4 | `fdiv f0,f1` is 8e04 41a4, not 41a0 | cas | the only one in ZEUS 3.21; hangman, prof (07/82) and the other files of the scan have a0. The 4 is the size field of a memory operand: probably a wrong table row (guess) |

K1 and K2 are right with ccv0z as it is. K3: a trace of getreg shows the free list rr0, rr4, rr6 with r2, r3 busy; a name loaded in the same state goes into r0 in the
original too (`ld r0,j` in front of the product), so only the scratch differs. 228 source forms of the statement (types, casts, pointer forms, locals): none gives r1.
A search of all programs of ZEUS 3.21 for `ld rN,X(r2); ld Y(r3),rN` finds r1 only here. So it is a compiler of its own, older or newer than ccv0z: rows 3 and 4 have one witness each.
