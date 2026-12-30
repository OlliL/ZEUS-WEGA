# 308 ZEUS/WEGA 3.3: the manual pages stay packed

## Status

done 2026-12-28; the time of the first call measured in MAME 2026-12-29 (Log).

## Goal

The manual pages stay packed on the disk, `man` unpacks them itself.

## Done when

- `man` reads packed and unpacked pages on both systems, its corpus holds; `new.install` unpacks none.
- The time of the first call is measured in MAME and told to the owner.

## Steps

1. [x] (2026-12-28) The manual pages stay packed on the disk (owner 2026-12-25): `new.install` unpacks them no more, `man` unpacks a page itself before it formats it (`.z`, as `pcat` does). It saves about 1060 blocks in /usr
   (measured with 3.21; the partitions stay as they are). Measure how much longer the first call of a page takes (short, middle, long page; on the P8000 in MAME, not only in the emulator); later calls take the formatted page in
   `/tmp/man`. See who else reads `/usr/man`: makewhatis, whereis, the script `text`. ZEUS too (owner 2026-12-28; until then its pages were delivered plain).

## Decisions

- 2026-12-28 (owner): already fixed on the branch `zeus40`; the solution is taken over from there (not checked yet).
- 2026-12-28 (owner): an increment of its own, until then step 10 of 300.
- 2026-12-28 (owner): the pages are packed on both systems, all but those others take in by `.so`.

## Log

- 2026-12-28, read, nothing changed yet: the solution is commit `6fa937510` of `zeus40` (man.c, getNAME.c, whereis.c, `src/packman.sh`, new.install.sh, man.1 of WEGA, `host/floppies/manifest.csv`, the cases of man, getNAME, whereis).
  It applies here but for `src/Makefile` and `compare/man/corpus.py` (one line each, by hand: the target `packman`, ROOT_WRITES with `usr/man/man1/`). The manifest: pages others take in by `.so` lie plain on the floppies.
  To do besides: the case packed-pages of `compare/newinstall` (new.install unpacks no more), record man, getNAME, whereis (ours, meant), CHANGELOG, `checkall -b`, the full run, then the lists of the release and the checksums anew
  (they also lack the four sources of `/usr/src` changed in 306). `mktape.py --changed` is only needed when ZEUS is to be delivered packed too: the plan says unpacked.
- 2026-12-28: taken over from `zeus40` (`6fa937510`), and what it lacks: `host/release/mkdisk.py` (`--pack`) and `installtest.py` put the pages packed on the ready disk of WEGA, as an installation from the floppies leaves them; the list `expected-wega321.csv`
  describes the install tree, whose pages are plain. `packman.sh` on that tree packs just the 407 pages the manifest has packed, and the 4 of the packages for /z, which are installed plain. /usr/man of WEGA: 3210 blocks plain, 2201 packed, 1009 less.
  ZEUS is delivered with plain pages; `make packman PREFIX=` packs them.
  Corpora: the new cases packed (man, getNAME, whereis) and packed-beside-plain (man) recorded, all others as before. newinstall recorded anew: no unpacking, and the script now runs to its end (csh stopped at the first `unpack` without a match, so umfs
  and the last message were never tested).
  The lists and the checksum of the tape are written anew: WEGA 9 files, ZEUS 8 (whereis, man, getNAME, man.1, new.install of WEGA, the four sources of `/usr/src` of 306).
- 2026-12-28: the full run (`checkall-full`, NAME=33) ALL OK; `make release`: the install trees, the tape and the disks as in the lists, 18 ZIPs.
- 2026-12-28: ZEUS packed as well: `zeus-images.sh` packs a copy of the install tree by `src/packman.sh`, `mktape.py --changed` (from `zeus40`, without its package net) puts the pages into the places of the plain ones: 390 of 548 pages, 2940 blocks before, 2057 now.
  New: `mkexpected.py --zeus holds TAPE TREE` restores the tape and holds it against the packed tree (1942 files, all as there). `expected-zeus321.csv` describes the install tree, so its pages stay plain; the checksum of the tape is new.
  No program changed: no full run (CHECK-14), a release run.
- 2026-12-29: the first call in MAME, packed against unpacked: WEGA `ls` 28 to 30 s against 26, `ed` 73 against 67; ZEUS `ls` 18 to 19 against 17, `ed` 78 to 79 against 73. A later call 1 to 2 s. A short page (`pwd`) is not packed: `pack` saves no block there.
