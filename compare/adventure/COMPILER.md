# adventure: the compiler, the library, the saved data

Three programs of 08/81, all byte-identical with ZEUS 3.21: /usr/games/adventure (`okplay.c`, ccv0 -O), /usr/games/lib/advsaver (`advsaver.c`, ccv0 without -O), /usr/games/lib/adventure
(the game, ccv0z without -O, `ld r7,r7`: `OLD_D2Z`; `-:a-H`, linked with `-i`). The size `codesz` sets: 739, 731, 731. The mechanism of the switches: old/OLDCC.md; the measurements:
old/OLDCC_LOG.md, 2026-12-24.

| Switch | Version | What it does | Witness |
|---|---|---|---|
| `OLD_D2O` | v0z (v0p has it too) | a long loaded through an odd address register into the pair below it | linkdata 0x460, 0x546, 0x8fc |
| `OLD_D5G`, constant second index | v0 and all built on it | `hints[i][2]`: `ld r2,_hints+4(r3)` | score 0x166, checkhints; backgammon moverecord |
| `OLD_D2MW` | v0z | a product stays in the pair of its factor | liq2 0x3414 (one witness: the owner's exception) |

## The library and advheader

libc-v25 has all members since 2026-12-24 (owner: yes); new is `endopen` 0_7, the version without the modes "rw" and "wr" (exact with ccv0, ccv0p, ccv0z).

advheader is the first 40 bytes of another build of lib/adventure: its data are 2 bytes longer (0x6350, lib/adventure 0x634e). `advhdr.c`, one int more, gives it (what the two bytes were is
not known). Word 20 is that of codesz (731).

## The saved data (solved 2026-12-24)

lib/adventure holds its data as they were when it wrote itself. `environ` is 0xffa6: the environment of that run was 48 bytes longer than the one of the emulator (`ENVIRON` in the Makefile; the
names are a guess). The rest of the last block of glorkz in the stdio buffer shows that glorkz ended with the line `0`, without the SCCS line of 4.1cBSD.

## The order of the bss (solved)

(Until 306; gone in 3.3.) `advbss.c`, linked first, sets it (owner 2026-12-24; as `exbss.c` of ex): every address of the bss is that of the original. With `-H` alone 133 of 137 commons stand right; holdng, saved, knfloc and
gaveup do not: as if the slots 65, 370, 676, 1956 of the table of the assembler were taken before the first name (model, asorder.py). The names are not guessed.
