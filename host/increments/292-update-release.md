# 292 ZEUS 3.21 UPDATE: the tapes, the full release, the tag

## Status

done 2026-12-29: released (the tag `v3.21-update` on `master`, 486775f4d; the release on GitHub). Planned 2026-12-26 (owner).

## Goal

a) The update tape; b) the full release with the update in it: the installation tape and the hard disks of ZEUS, the floppies and disks of WEGA; the tag `v3.21-update`.

## Done when

- The update tape is byte-identical with `zeus-3.21-upgrade.tap`; installed on ZEUS 3.21 in MAME, the system has the files of `tmp/zeus321update_root`.
- `make release` makes both tapes, the disks and the media of WEGA; all of them install or boot in MAME.
- The full run (CHECK-4) is green; the changelog is complete.

## Read first

- `270-zeus-release.md`; `275-zeus-tag.md`; `host/tapes/README.md`.

## Known

- The full installation tape with the update never existed: it has no original (GEN-14). Proven are its files, one by one, and the installation. The tape of 3.21 itself comes from the tag `v3.21`.
- `/` of the disk of ZEUS had 89 blocks free with the package plzasm (270): the larger files need a look.

## Steps

1. [x] The update tape: `host/tapes/mkupdate.py`, byte-identical with the original.
2. [x] Its installation on ZEUS 3.21 in MAME.
3. [x] The full installation tape and the hard disks with the update; the expected lists of both systems.
4. [x] `make release` for all; the boots in MAME.
5. [x] The full run, the head of the changelog. The tag and the merge: the owner.
6. [x] The native build of WEGA in MAME (the owner), 2026-12-28: `/z/install` of the disk compared with `nativecmp.py`: 1817 of 1817 files, no fault.
7. [x] The native build of ZEUS in MAME (the owner), 2026-12-29: compared in the same way, 1861 files, no fault.

## Decisions

- 2026-12-26 (owner): the full release carries a new kernel, generated with `sys1.o` and `md.o` of the update. It is the one meant difference to "3.21 with the update installed", where the kernel is the old one until a sysgen: the list of
  files left out of the comparison holds the kernel and nothing else.
- 2026-12-27 (owner): the release still names itself 3.21. The full tape is the file `zeus-3.21-update-install.tap`, not to be taken for the original; the labels of its dumps are the old ones, their dates
  are moved by whole days behind the last file of the update; the kernel has the date of `md.o`. Modes, owners and dates of the files are those of the update tape; `/usr/lib/me` is 755, root.
- 2026-12-27 (owner): the branch goes into `master` when the owner has built everything natively on ZEUS and WEGA; then the tag.

## Not part of it

- The native build in MAME: the owner alone.

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-27: the update tape byte-identical. `host/mame/zeus_update.py`: installed on 3.21 in MAME, 1220 files compared with `ZEUS_ROOT`, 0 errors. tar of 3.21 does not restore the owners: the files belong to root then.
- 2026-12-27: the installation tape with the update (`mktape.py --update`); `expected-zeus321.csv` comes from it, held against `ZEUS_ROOT`. `make release`: 19 ZIPs; WEGA 1817 and ZEUS 1861 files as expected.
- 2026-12-27: MAME: both disks of WEGA boot (11 of 11 commands), the installation from the 14 floppies (1431 entries) and of the packages (533 entries) as expected; disk 2 of ZEUS boots with the new kernel.
- 2026-12-27: `MAME_ZEUS` prints some decimal numbers wrong (tar of ZEUS: `cas, 75724 bytes` for 91724, `delta` 38868 for 39028, `popt` 10366 for 26366; 16000 or 160 too few). The files are right, and the same tar under z8k-emu
  prints the right numbers: a fault of the CPU of that MAME is guessed, not looked for.
- 2026-12-27: MAME: the installation from the new tape is complete, its disk like that of `mkzeusdisk.py` but for the package plzasm (and what the system writes); disk 1 boots too. `zeus_install.py` waits longer for
  the lost+found of makenewfs: on a busy host 300 seconds were too short, with the original tape as well.
- 2026-12-27: the full run (CHECK-4, NAME=update): 1859 identical, 0 open, 0 failed; both shipped trees complete; all corpora green but five results in four programs, each cleared and repeated alone, green (no second full run after them):
  cchain, scchain: `t6.c`, on which the compiler of the update never ends (#761), left out as in cparse; vls: `h` with the new libscreen in the shipped build (#767, `#ifdef SHIPPED` in vls.c and vnews.c, the normal build
  stays byte-identical); makewhatis: a result in the copied store `.corpus` held the paths of the other checkout. Before it two runs stopped early: `make shipped` of sccs had been broken since 288 (DEP_V27).
- 2026-12-28: the native build of ZEUS stopped in `old/cas` ("sld: parser.o: unrecognized relocation address type"): no fault of the tree but of MAME. A CHD with a parent (the `.dif` beside a compressed disk) loses a write of zeros
  to a hunk (4096 bytes) not yet in the `.dif` (`chd_file::write_hunk`, `src/lib/util/chd.cpp`: "if it's all zeros, do nothing more"); the old contents of the parent are read on, here blocks of the free list. Damaged: `parser.o`, `ntable.o`
  and the `codgen` of v1c. Remedy: a disk without a parent, `chdman copy -i X.dif -ip X.chd -c none -o NEW.chd`; the damaged files deleted, the same `make` again.
- 2026-12-28 (owner): `CHANGELOG.md` has a section of its own for the update, "3.21 update", against 3.21; the section "3.21" is that of `zeus321` again. Checked in detail (ISS-9) up to `2c9760d17`. Measured for it with the
  original tools of 3.21 and of the update under the emulator: the new `malloc.o` repairs a memory fault (the non-segmented malloc still has it: issue #815), `sld` a segment of exactly 64 KiB of commons, `-me` was incomplete on
  ZEUS 3.21. The numbers `co25` and `co26` come from `get` only (`p_ixuser` is set nowhere else).
- 2026-12-29: the native build of ZEUS in MAME done (owner), on the disk without a parent. `nativecmp.py zeus`: 1859 of 1861 files as expected, the other two differ as they must (the saved memory of adventure, the date in `cmp.n.d.m`);
  the file system of `/z` is consistent (blocks, free list, link counts). Open: the corpora with the changed emulator (their store is cold), the merge into `master`, the tag.
- 2026-12-29: 3.21 is released (tag `v3.21`, owner); `zeus321` merged up to `47b0f3c34`, the tree of the tag. The section "3.21 update" has its date. ISS-9 up to this merge: since `2c9760d17` only documents and corpora
  (dqueuer, nq, xq) changed, nothing to add.
- 2026-12-29 (owner): the ZIPs of the update have names of their own, not those of the release 3.21: `wega321-update-*`, `zeus321-update-*`; the update tape of Zilog alone is `zeus321-upgrade-tape.zip`. The README names the update.
- 2026-12-29: `checkall.sh -b` with a build log: 1859 identical, 0 open, 0 failed; WEGA 1817 files. The tables of END-2 renewed from it (partial in `COVERAGE_ZEUS.md`: only the two new kernels). `coverage.py` finds the headers and manual pages
  only one system has by their place: their install loops go through `ls` since the globs are gone, and `buildcmds.py` cannot follow that.
- 2026-12-29: the full run (CHECK-4) on `9ba3929c8`: the build green, 15 corpora of WEGA red, all for one cause outside of the tree: the files of `tmp/zeus321update_root` had the mode u+rwx (a clean-up command on 2026-12-27), and checkall
  gives its run trees the modes of that root. The root made anew with `zeusupdate.py` (the contents were the same), the 15 corpora green on it; the full run is repeated.
- 2026-12-29: the second full run, on `a2205e90e`: all green but getfile of WEGA: `ls -l` showed the times the host gave the files, equal only when the original and the candidate run in the same minute. The lines `host: touch` of the
  branch `zeus33` taken over; green alone, also with an empty store. The full run once more.
- 2026-12-29: the full run (CHECK-4) on `97a822030` green: 1859 identical, 0 open, 0 failed, all corpora. `make release` from the same commit: 19 ZIPs, WEGA 1817 and ZEUS 1861 files as expected, both tapes with their checksums, the update tape
  `cmp` with the original. Not booted in MAME again. The texts for the release and the merge: `build/out/release-3.21-update.md`, `commit-3.21-update.txt` (not in git). Left to the owner: the merge into `master`, the tag, the push.
