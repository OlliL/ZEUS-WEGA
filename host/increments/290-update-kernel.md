# 290 ZEUS 3.21 UPDATE: the kernel

## Status

done 2026-12-27 (branch `zeus321update`); the boot in MAME: with the disks of 292. Planned 2026-12-26 (owner).

## Goal

`sys1.o` 4.14 (LIB1) and `md.o` 4.15 of the update.

## Done when

- Both objects byte-identical with the tape, the other members of LIB1 with 3.21.
- A kernel generated with them boots in MAME (there is no original of it).

## Read first

- `280-zeus-update.md`, Known; `250-zeus-kernel.md`; `262-one-kernel.md`.

## Known

- `sys1.c` stands in `src/common/uts/sys`, for both kernels; `md.c` in `src/zeus/uts/dev`.
- `src/zeus/uts/boot/md.c` (4.7) belongs to the standalone programs, which the update does not touch.

## Steps

1. [x] `sys1.c` 4.14.
2. [x] `md.c` 4.15.
3. [ ] LIB1, the kernel of ZEUS and of WEGA; the boot in MAME; `CHANGELOG.md`.

## Decisions

- 2026-12-26 (owner): what WEGA does with the change of `md.c` (`src/zeus`) is decided here, when it is reached; probably nothing, its `md.c` is another program.
- 2026-12-27: `/zeus` and its link `zeus2_3.21` are left out of the comparison by `host/tools/zeuscmp.py` (KERNEL), not listed in `OPEN_ZEUS`, which is empty now.
- 2026-12-27 (to be confirmed by the owner): WEGA gets `sys1.c` through `src/common`; its `md.c` is another driver and stays.

## Not part of it

- The native build in MAME: the owner alone.

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-27: `sys1.o`, `md.o`, `LIB1` byte-identical (sccvl). The kernel linked by sldvx and by the `sld` of the update under the emulator is the same file. Issue #766 (two faults of the new `md.c`); #714 is fixed by it.
- 2026-12-27: `checkall.sh -b` (NAME=update): 1859 identical, 0 open, 0 failed, the kernel left out. WEGA: only `LIB1` and `/wega` changed, `expected-wega321.csv` renewed.
