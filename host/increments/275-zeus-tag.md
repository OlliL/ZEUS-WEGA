# 275 ZEUS and WEGA 3.21: the release and the tag v3.21

## Status

done 2026-12-29: 3.21 is released (the tag `v3.21` on `master`, b54d8a636; the release on GitHub). Planned 2026-12-25 (owner; until then part of 270).

## Goal

The release 3.21 of both systems, the tag `v3.21` (one version number, 178). It is delivered without -DSHIPPED (HOWTO_reconstruct.md, SRC-12).

## Done when

- The full run (CHECK-4) is green; both systems boot in MAME.
- WEGA and ZEUS build themselves in MAME (steps 10 to 12, the acceptance by the owner).
- The changelog for `v3.21` is complete, checked against all commits; the tag; the release on GitHub with the artifacts (the push: the owner).

## Read first

- What the release is made of and `make release`: 270 (moved there 2026-12-26, owner). `180-release.md`, `195-wega31-tag.md` (how WEGA 3.1 was released and tagged); `270-zeus-release.md`.

## Steps

Floppies of WEGA 3.21 (facts: Known):

1. [x] Every file of 3.1 has its place on a floppy (2026-12-25).
2. [x] Every file new in 3.21 has its place (2026-12-25; `sys/sched.h` of 262: 2026-12-26).
3. [x] learn and the games as packages for /z, on three floppies of their own (2026-12-25, owner).
4. [x] Room on /usr: the partitions stay as in 3.1, WEGA does not install `cmp.*` and `ucmp.*` (2026-12-25, owner).
5. [x] MAME: install WEGA 3.21 from the start disk and the 14 floppies (`host/release/installtest.py`), the disk against `expected-wega321.csv`. Done 2026-12-26: 1431 of 1431 entries, the first start without a repair by fsck (#757).
6. [x] MAME: install the three package floppies with their INSTALL, start learn and a game (`host/release/pkgtest.py`). Done 2026-12-26: 533 of 533 entries; learn, fortune, wump, arithmetic, adventure start.

Release:

7. [x] The changelog checked against all commits (ISS-9). Done 2026-12-26, up to `570168b9e`; again 2026-12-28, up to `04d52e24a`: since then only Makefiles and the build changed, no delivered file, so no new line. The issues
   #758 to #803 are no limitations of 3.21: WEGA 3.1 has the fault too, or it lies in a new function (dial, libdm), in the update, 3.3 or 4.0. For the compilers measured: the 219 tests of `compare/ccrun` (branch zeus33), each alone, cc and
   scc, without -O, -O and -O1 to -O5, WEGA 3.1 against 3.21: nothing that was right in 3.1 is wrong in 3.21.
8. [x] The full run (CHECK-4), repeated after a repair until it is green (owner 2026-12-26). Green 2026-12-26 on `570168b9e`, again 2026-12-27 on `08b2f4354`, last 2026-12-29 on `a62ab089b` (the run before, on `cae9e185c`, had one red case, `order` of dqueuer under WEGA: the test asked for the queue while it still printed; the cases of dqueuer, nq and xq wait now).
9. [x] The images of the release from that commit: `make release`; both systems boot in MAME. Done 2026-12-26: 18 ZIPs from `570168b9e`, again 2026-12-27 from `08b2f4354` (not booted in MAME). All four disks booted in MAME as built from `f49d20bcc`; since then only the version texts of the kernel of WEGA changed, those disks the owner boots.

Acceptance, by the owner alone, before the merge (each takes more than 12 hours, also with `-nothrottle`; Claude never starts them, owner 2026-12-26); from a copy of the disk, MAME writes into it. Before `make`, in the csh (the old compilers are called by name,
their passes they find themselves): `set path=(/bin /usr/bin /etc /z/oldroot/bin)` and `setenv PATH "/bin:/usr/bin:/etc:/z/oldroot/bin"` (without the directory itself: in `old/sld` a `make` that goes on after a stop links `sld` anew, would start `./sld` and stop with "sld is write protected"; owner's build 2026-12-27):

10. [x] The native build of WEGA in MAME, from disk 2 of the release, in `/z/src`: `make -e SHELL=/bin/sh OLDROOT=/z/oldroot PREFIX=/z/install all install >& /z/make.log`
11. [x] The native build of ZEUS in MAME, from the disk `zeus-3.21-src`, in `/z/src`: `make -e SHELL=/bin/sh VARIANT=zeus VDEF=-DZEUS OLDROOT=/z/oldroot PREFIX=/z/install all install >& /z/make.log`
    Found 2026-12-27 by the owner in step 10: `make` stopped in `src/common/lib/libc` (`cmp -s vdef.n vdef || mv ...`, no `vdef` yet: make runs `sh -ce`, whose `-e` ends also at the left side of `||`; GNU make has no `-e`).
    Repaired in the Makefile (`set +e`), by hand on the disks being built, the build went on. After it both systems built on the host with `make .SHELLFLAGS=-ec` (no other command fails inside a line), install trees as before.
    To find such faults without MAME: `make -C host nativebuild SYS=wega|zeus NAME=n` (2026-12-27, owner; CHECK-11, `host/tools/nativebuild.sh`), the same build under the emulator. The first full runs of both systems are through (step 11).
    Found by it 2026-12-27, before the disks came there: both systems, `old/lib/oldlibPW/build` and `src/common/cmd/text/roff.d/nobj`, `tobj` must exist before `make` ("Directory build/: Cannot open"), now in git with `.keep`;
    ZEUS, `libp.a` needs plz, plzsys and plzcg ("Cannot load plz"), now in `/usr/bin` of the disk with the sources (270). A disk made before needs both by hand.
    ZEUS, `make -e`: the native make hands the macros of its command line down only with `-e` (GNU make always does); without it VARIANT and VDEF are lost below and the build stops in `learn` ("Directory ../../../wega/cmd/learn/").
    Both systems, names over 14 characters: the kernel cuts them without an error, so `crt0-backgammon.s` and `.o` were one file on the disk (also learntee, learncount, learnfetch, icpcntrl of ZEUS); now short names in
    `mkcrt0.sh`, and `z8k-emu-native` cuts names as the kernel does.
    WEGA, found in MAME 2026-12-27: 131 Makefiles had no `SHELL = /bin/sh`; make took csh from the environment, `test -d build || mkdir build` ran mkdir because build was there. The runs below had SHELL=/bin/sh and could not
    see it; `nativebuild.sh` has csh in the environment now.
    WEGA, `src/wega/cmd/learn`, `make install`: `chmod 644 /z/install/z/learn/editor/*`: "arg list too long" (the kernel takes 5120 bytes, owner, in MAME 2026-12-27). The disk was older than
    `fc98d5a20`, which had taken the glob out; the emulator did not know the limit, it does now (`sout.c`, `tests/ncargs.c`): `make install` of both systems goes through with it, no fault.
    ZEUS, in MAME: the clock of the first boot was 5 hours before the time of the sources, make built things again and again; `date 0601120089` before make, the next images have the sources a day earlier (`mkzeusdisk.py`).
    With csh in the environment (`24c37e8dc`), 2026-12-27: both systems through from nothing and once more, no fault.
    The release anew 2026-12-29 from `a62ab089b` (18 ZIPs, the tape with the checksum of the original, both install trees as in the lists): the disks with the sources have every file of `src` and `old` as in git (4086 ZEUS, 5280 WEGA; not the
    `.md` of `old`), the SHELL lines, and on ZEUS the sources a day older than the disk. These last images were not booted in MAME.
    Both systems under the emulator 2026-12-27, from nothing, names cut to 14 characters: `make all install` through and once more, no fault (WEGA 1810 of 1817, ZEUS 1844 of 1847 files as in the lists; the rest is what a
    native build cannot have alike, `host/release/nativecmp.py`: dates, the saved memory of adventure). About 31 min each. The disks of `make release` before `64f6bb108` do not have the corrections.
12. [x] Their install trees out of the images, against `expected-wega321.csv` and `expected-zeus321.csv` (`host/release/nativecmp.py`). A fault found here: repaired, then 8 and 9 again.
    WEGA done 2026-12-27: the image of the owner's disk, all 1817 files there, no fault: 1810 as in the list, 7 what a native build cannot have alike (the heads of 5 archives, the memory of adventure, the
    kernel: 7 bytes, all in its date, against the one built under the emulator). The modes differ by the umask only. The disk was older than the repository (before `fc98d5a20`), what stopped it was repaired there by hand.
    ZEUS done 2026-12-29: the image of the owner's disk, all 1847 files there, none too many, no fault: 1845 as in the list, 2 what a native build cannot have alike (the memory of adventure, the date in `cmp.n.d.m`). The links as in
    the list, the modes differ by the umask only (and `/usr/sys/h/sysparm.h` 644 as on the original, 444 in the tree of checkall). The sources on the disk are those of `08b2f4354` without a repair by hand; since then only the SHELL lines
    of 109 Makefiles came, which the call of make had on its command line.

The end:

13. [x] The one squashed merge of `zeus321` into `master` (`git merge --squash`, one commit); `git diff zeus321 master` is empty. `zeus321` stays as it is, with the whole history.
14. [x] The tag `v3.21` on that commit of `master`.
15. [x] The push (`master`, `zeus321`, the tag) and the release on GitHub with the ZIPs and `SHA256SUMS` (the push: the owner).

## Known: the floppies of WEGA 3.21

- Moved: `cparse` (167 blocks) from root4 to root1, `acctcom` from usr8 to root1 (it is in `/bin` now), `L-cmds` for `L-cmd`.
- New in 3.21: 104 lines of `host/floppies/manifest.csv`, modes and owners of the ZEUS tape. Every file of the install tree is on a floppy or in a package.
- The names on one floppy must differ. Its CONTENTS takes 15 blocks at most (usr6, usr7 nearly full: the new manual pages are on usr9). A page whose name begins with `~` stays unpacked (new.install unpacks by letter).
- Packages: each a tar written straight onto a floppy with README and INSTALL (`host/floppies/README.md`, "The packages for /z"): learn1 1157 blocks, learn2 (eqn, ftuser, macros: only in English) 403, games 587. WEGA has the paths
  /z/learn, /z/bin, /z/games, ZEUS its own (identical). INSTALL and the programs were tried in the emulator, also as a normal user, and in MAME (step 6).
- Blocks on the disk: / 6360 of 6718, /usr 11769 of 12478 (3.1: 11278), measured before `cmp.*` and `ucmp.*` went. /usr stays at 13000 blocks, because the printed manuals name the partitions.
- Free on /usr (hard links once): 3.1 1200, 3.21 without learn and games 344, also without the four `/usr/lib/macros/cmp.*` 782; a new kernel takes 191. In reserve: packed manual pages (300, step 10).
- Without `cmp.*` and `ucmp.*` (nroff/troff `-cm`) `-cm` takes mmn and mmt by itself: same output, measured; mm and mmt call it so; 3.1 had none either.

## Decisions

- 2026-12-26 (owner): WEGA gets no program of `src/zeus` (crash, frec, volcopy) and keeps its own tar, dump, dumpdir, restor.
- 2026-12-26 (owner): the tag is set on `master`, after a single squashed merge of `zeus321`; the branch `zeus321` is kept for the whole history of the commits.

## Log

- 2026-12-25: planned.
- 2026-12-26 (owner): `make release`, the expected lists, the two disks of ZEUS and `OPEN_ZEUS` moved to 270.
- 2026-12-26: steps 5 to 9 done; what is left is the owner's: the native builds (10 to 12), then the merge, the tag, the push.
- 2026-12-26 (owner): the kernel of WEGA said Release 3.2, Version 3.1 4/5; now 3.21 and SYS III, as ZEUS. Steps 8 and 9 again, without MAME (the owner boots the disks himself).
- 2026-12-27: the native build of WEGA through in MAME (owner), its install tree without a fault (10, and 12 for WEGA); ZEUS (11) is running.
