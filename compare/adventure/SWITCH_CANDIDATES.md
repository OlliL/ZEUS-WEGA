# adventure (ZEUS 3.21): what is known, candidates for the compiler and the library

Three programs: /usr/games/adventure (`okplay.c`), /usr/games/lib/advsaver (`advsaver.c`, without -O), /usr/games/lib/adventure (the game: 4.1cBSD, changed
for ZEUS; it loads `glorkz`, writes itself with its data into a file and appends the messages). Source: `src/common/cmd/games/adv`. The first two are byte-identical with
ccv0 and ccv0z and the libc below, after `codesz` (okplay 739, advsaver 731). The game: ccv0z without -O (`ld r7,r7`: `OLD_D2Z`, not ccv0), `-:a-H`, linked with `-i`,
in the order done init io main save subr vocab wizard savegame. The appended messages are to be compared again when the program is identical.

Measured 2026-12-24 against the linked program: code and data have the length of the original with the pointer form of K2; what differs is this.

| | Behaviour | Mechanism, pass | Witnesses | Status |
|---|---|---|---|---|
| K1 | `if (tab[i].l != 0)`, l a long: `ldl rr2,_tab(r3)` into the pair of the index; ours takes rr0 | codgen; ccv0p does it so, ccv0z not | linkdata 0x460, 0x546, 0x8fc | candidate |
| K2 | `hints[i][2]` of `int hints[20][5]`: `ld r2,_hints+4(r3)`, no `add r3,#_hints`; every version has the add; `*(*(hints+i)+2)` gives the bytes in ccv0z | cparse or optim: the constant index | score 0x166, checkhints (4) | candidate |
| K3 | `(1-p)*water+(p/2)*(water+oil)`: the first product in rr2, ours in rr0 | codgen, getreg; three other orders of the terms do not give it | liq2 0x3414 | candidate |
| K4 | the order of the bss: holdng, saved, knfloc, gaveup (and axe) do not lie where `-H` puts them | the old cas with `-H` is in use. Measured with the model (asorder.py): with the slots 65, 370, 676, 1956 taken before the first name of done.c all commons stand as in the original. Guess: four more permanent names in the PLZ assembler of 1981, as the unknown name in slot 1861 (OLDCC.md, D17); which names is not known, the /bin/as of WEGA and of ZEUS 3.21 have the same table without them | bss | candidate |

arithmetic (08/81, the same libc) has open places of the same time: compare/arithmetic/SWITCH_CANDIDATES.md.

## The library and advheader

libc-v25 has all members since 2026-12-24 (owner: yes); new is `endopen` 0_7, the version without the modes "rw" and "wr" (exact with ccv0, ccv0p, ccv0z).

advheader is the first 40 bytes of another build of lib/adventure: its data are 2 bytes longer (0x6350, lib/adventure 0x634e). The other bytes (entry, word 20) are those of lib/adventure;
the linker of today writes others.
