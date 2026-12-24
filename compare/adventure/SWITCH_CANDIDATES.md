# adventure (ZEUS 3.21): what is known, candidates for the compiler and the library

Three programs: /usr/games/adventure (`okplay.c`), /usr/games/lib/advsaver (`advsaver.c`, without -O), /usr/games/lib/adventure (the game: 4.1cBSD, changed
for ZEUS; it loads `glorkz`, writes itself with its data into a file and appends the messages). Source: `src/common/cmd/games/adv`. The first two are byte-identical with
ccv0 and ccv0z and the libc below, after `codesz` (okplay 739, advsaver 731). The game: ccv0z without -O (`ld r7,r7`: `OLD_D2Z`, not ccv0), `-:a-H`, linked with `-i`,
in the order done init io main save subr vocab wizard savegame. The appended messages are to be compared again when the program is identical.

Measured 2026-12-24 against the linked program: code and data have the length of the original with the pointer form of K2; what differs is this.

| | Behaviour | Mechanism, pass | Witnesses | Status |
|---|---|---|---|---|
| K1 | `if (tab[i].l != 0)`, l a long: `ldl rr2,_tab(r3)` into the pair of the index; ccv0z takes rr0 | codgen: `OLD_D2O` (v0p has it) added to v0z | linkdata 0x460, 0x546, 0x8fc | measured in a copy 2026-12-24: all three gone, nothing else in the linked program moves; nplz, ztoc.1, dsasov, scgov (all other users of ccv0z) unchanged. Built (owner: yes) |
| K2 | `hints[i][2]` of `int hints[20][5]`: `ld r2,_hints+4(r3)`, no `add r3,#_hints` | codgen, fixfld: the rule of `OLD_D5G` for a constant second index, until now of vc only | score 0x166, checkhints (4); backgammon moverecord (ccv0) | built 2026-12-24 (owner: yes) |
| K3 | `(1-p)*water+(p/2)*(water+oil)`: the first product in rr2, ours in rr0 | codgen, getreg; three other orders of the terms do not give it | liq2 0x3414 | candidate |

arithmetic (08/81, the same libc) is byte-identical with a compiler of its own, ccv0y (compare/arithmetic/COMPILER.md).

Measured 2026-12-24 (copies of the pass, no source changed): every switch of the codgen of v0 taken out of v0z alone, every one of v0p added alone (v0z without D2QF, D2V, D3J, D3K, D3K2, D3KR
does not build). K1: only D2O gives all three places. K2: none. K3: none gives it; without D2P the pair of the quotient is used again (`mult rr4,r2`), but rdesc and linkdata lose places.
The switches of arithmetic (v0p without D16A, D3AW, D3KC) leave more functions of adventure open than v0z.

## The library and advheader

libc-v25 has all members since 2026-12-24 (owner: yes); new is `endopen` 0_7, the version without the modes "rw" and "wr" (exact with ccv0, ccv0p, ccv0z).

advheader is the first 40 bytes of another build of lib/adventure: its data are 2 bytes longer (0x6350, lib/adventure 0x634e). The other bytes (entry, word 20) are those of lib/adventure;
the linker of today writes others.

## The order of the bss (solved)

`advbss.c`, linked first, sets it (owner 2026-12-24; as `exbss.c` of ex): every address of the bss is that of the original. With `-H` alone 133 of 137 commons stand right; holdng, saved, knfloc and
gaveup do not: as if the slots 65, 370, 676, 1956 of the table of the assembler were taken before the first name (model, asorder.py). The names are not guessed.
