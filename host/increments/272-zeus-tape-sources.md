# 272 ZEUS 3.21: the sources of what the installation tape still takes from the original

## Status

active (since 2026-12-25, beside 270). Planned 2026-12-25 (owner).

## Goal

Every file of the tape comes from the sources of the tree. `host/tapes/missing/` (24 files, 270) keeps only the three old versions of `crontab`, `tmac.m` and `tmac.v` that the level 0 dump has.

## Done when

- `host/tapes/missing/` has only those three and `make -C host zeus-images` still makes the tape byte-identical.
- The files are installed by `make install VARIANT=zeus` and out of `host/OPEN_ZEUS`, but the programs of the tape, which are on no disk.

## Read first

- `host/tapes/README.md`; `src/zeus/uts/boot/Makefile` (the boot program: the same devices); chapter 3 of `host/HOWTO_reconstruct.md`.

## The list (2026-12-25): what is missing, the order, the place in the tree

Bytes: the code of the module, for the others the file. Compiler: ccvq is the candidate (the boot program of 06/84 to 08/84 is built with it), to be measured (CC-4).

| Step | What | Bytes | Place | Starts from |
|---|---|---|---|---|
| 1, done | `boot0.ct`: the primary boot program (file 0) | 148 | `src/zeus/cmd/BOOT0/boot0.ct.s` | `src/wega/cmd/BOOT0/boot0.*.s`; disassembly |
| 2, done | `srt0.o`: start-up of the three programs (start, _ret, otirb, outb, inb, out, in, printf, get_sys) | 208 | `src/zeus/cmd/standalone/srt0.s` | `src/zeus/uts/boot/M.s` |
| 3, done | `samkfs.o` 4.6 (07/27/84) with its older line 4.2 (file 3) | 3510 | `src/zeus/cmd/standalone/samkfs.c` | `src/common/cmd/mkfs.c`, `src/wega/cmd/standalone/sa.mkfs.c` |
| 4, done | `sawbz.o` 1.8 (07/05/84) (file 2) | 3744 | `src/zeus/cmd/standalone/sawbz.c` | `src/zeus/cmd/wbz.c` |
| 5, done | `sarestor.o` 4.12 (07/27/84) (file 4) | 6256 | `src/zeus/cmd/standalone/sarestor.c` | `src/zeus/cmd/restor.c` |
| 6, done | `usr/src/local.c`, `remote.c`, `getfile.c`, `putfile.c` | 47739 | `src/common/cmd/remote/usr.src/`: files of their own, only copied (owner 2026-12-25); the programs are built from `src/common/cmd/remote/*.c` | the original (text) |
| 6, done | `usr/src/Makefile` | 2271 | `src/common/cmd/remote/usr.src/Makefile` | the original (text) |
| 7, done | `etc/motd`, `etc/termcap`, `etc/ttytype`; `etc/mnttab` (empty) | 11474 | `src/zeus/etc`: WEGA has its own in `src/wega/etc` (SRC-3, 3.) | the original (text) |
| 7, done | `.cshrc` | 653 | `src/common/etc/dot.cshrc`, one source with `@WEGA@`/`@ZEUS@` lines (owner 2026-12-25; `src/wega/etc/dot.cshrc` is gone) | WEGA's and the original |
| 7, done | `.login`, `.logout`, `.profile`, `etc/utmp`, `usr/adm/wtmp`, `usr/lib/cronlog` | 0 | the list `src/common/etc/empty`, for both systems | |
| 8, done | the lists `.contents` (80) of upkeep | | no file: made for the tape (`Z.contents` of `host/tapes`), not installed (owner) | |
| 9, done | `fpp.u.code`: the microcode of the floating point processor, which `boot` loads | 24398 | `src/zeus/uts/boot/fpp.u.code` | binary; a source is not known kept as data (owner 2026-12-25) |
| 10 | `usr/lib/crontab`, `usr/lib/tmac/tmac.m`, `tmac.v` as in the level 0 dump: older than 3.21, on no installed disk | 235 | stay in `host/tapes` as data of the tape (owner 2026-12-25) | |

Not missing: SYS, cvt, conf, misc, str, sio, zd, ct, smd, mt, md. Their code in the three programs has the size of those of `src/zeus/uts/boot`, module by module; proved by samkfs (byte-identical). So `standalone` compiles them from `../../uts/boot`, as WEGA's takes `../../uts/conf/bmisc.c`; no copy. samkfs links without cvt and str.

How WEGA has it, the pattern:

| | WEGA | ZEUS |
|---|---|---|
| primary boot programs | `src/wega/cmd/BOOT0`: `boot0.md` (disk, `/pb.image`), `.fd` (WEGA floppy), `.ud` (UDOS floppy), `.rm` (serial line) | `src/zeus/cmd/BOOT0`: `boot0.ct` (tape); none for the disk: the monitor finds `boot` in the file system |
| secondary boot program | `src/wega/uts/conf/boot.c`, `make.boot` | `src/zeus/uts/boot`, done (250); one program for disk and tape |
| stand-alone programs | `src/wega/cmd/standalone`: `sa.*`; an own loader in `sa.diags/p8000*/boot.s` | `src/zeus/cmd/standalone`: sawbz, samkfs, sarestor |
| what goes on the medium only | `make floppies FLOPPIES=DIR`, read by `mkfloppies.py` | the same way: `make tape TAPE=DIR`, read by `mktape.py` (they are on no disk of ZEUS) |

## Steps

As the numbers of the list. Between 1 to 5 and the rest there is no order; 3 before 4 and 5, because it proves `srt0.s` and the link with the modules of `uts/boot` at the source nearest to ours.
After each: `cmp` with the file in `host/tapes/missing`, delete it there, `make -C host zeus-images` (the tape identical), findings (END-1), commit. The programs run without a system, the emulator cannot run them: no corpus; their test is the installation in MAME (`make -C host zeus-images-test`, 270).

## TODO (2026-12-25)

All parts of the list are made and committed.

- [ ] 270: its full run (dd94d97ef) was stopped by the owner on 2026-12-25; one new full run takes 270 and 272 together. Through and green by then: make, install (1811 files, 1195 expected, 0 missing), directories,
      ZEUS (1830 identical, 192 open, 0 failed), both shipped trees, the emulator tests, the corpora popt, spopt, mkmenu, and cas on ZEUS. Not green, by reasons of the run: `as` [host] (a variant has no submodule
      `host/PLZ`), 3 of 64 cases of `uucico` on ZEUS (the original at the time limit, load 20). cas on WEGA, gopt, cchain, scchain were running, no other corpus had begun.
- [x] `host/tools/zeuscmp.py` leaves out `.contents` (with the reason in its head comment); out of `host/OPEN_ZEUS`: the 80 `.contents` and the 17 files of 6, 7, 9 (`.cshrc`, `.login`, `.logout`, `.profile`, `fpp.u.code`,
      `etc/{mnttab,motd,termcap,ttytype,utmp}`, `usr/adm/wtmp`, `usr/lib/cronlog`, the 5 of `usr/src`). Tried on a copy: 1847 identical, 95 open, 0 failed.
- [x] The corpora that read `utmp`, `wtmp`, `cronlog`, alone (CHECK-3), above all on WEGA, which did not have these files: who, whodo, login, last, cron, getty, uusetty, wall, write, mail, acct, acctcon1, acctwtmp, fwtmp, wtmpfix ...
      Done 2026-12-25: 32 corpora on both systems; 10 differ on WEGA only by the empty files 3.1 did not have (cron, ct, getty, mail, UGETT1, UGETTY, users, uusetty, who, whodo): marked with the reason.
- [ ] `checkall.sh -b` (CHECK-2), then `make -C host zeus-images TREE=INSTALL.zeus` from its tree: the tape identical.
- [x] Commit 6, 7, 9 (`src/common/etc`, `src/common/cmd/remote`, `src/zeus/etc`, `src/wega/etc`, `src/zeus/uts/boot`, `host/tapes`, `host/tools/{placement,zeuscmp}.py`, `CHANGELOG.md`).
- [ ] The tables of END-2 (`COVERAGE_ZEUS.md` ...).
- [ ] The full run of 272 (END-3), without `PATCH=`, so that `host/PLZ` is there.

## Decisions

- 2026-12-25 (owner): `fpp.u.code` stays as binary data in the tree; the three old versions stay as data in `host/tapes`.
- 2026-12-25 (owner): `/usr/src` and the empty files go to `src/common` (SRC-3), `.cshrc` becomes one source: ZEUS's text for both, WEGA has its mailbox and the alias `ll` of its own. The sources in `/usr/src` are files of their own beside those the programs are built from.
- 2026-12-25 (owner): only official media are byte-identical, no disk (GEN-14).
- 2026-12-25 (owner): the lists `.contents` of upkeep(M) are not installed by `make install`: they hold the owners, and ours are made from the tables of the tape; the comparison of the tape proves them.

## Log

- 2026-12-25: planned.
- 2026-12-25: 1: `boot0.ct` byte-identical; `make tape TAPE=DIR` in `src/zeus/cmd`, `mktape.py --built DIR`, called by `zeus-images.sh`.
- 2026-12-25: 2: `srt0.s`: against the start of all three programs only the 11 addresses of the link differ, each the one of its symbol; the symbols in the same order. The Makefile of `standalone` comes with 3.
- 2026-12-25: 3: `samkfs` byte-identical with its symbols (issue #736). The symbols of the tape programs gave the names of the modules of `uts/boot`: 25 guessed ones replaced, `physbase` in `saio.h` in place of
  `segflag` and of an unused variable that had been put into `boot.c` for 2 bytes; `boot` stays identical.
- 2026-12-25: 4: `sawbz` byte-identical with its symbols (issue #740). Two forms gave the last bytes: `(!strcmp(a, b) != 0)` in the question of the drive type, and `?:` in the arguments of printf.
- 2026-12-25: 5: `sarestor` byte-identical with its symbols (issue #742): from getfile on it is `restor.c`. One loop of main stands as a goto form (S-ODD-FORM).
- 2026-12-25: 6, 7, 9: the places of the list above, `src/common` where only ZEUS had the file (SRC-3, 2.), so WEGA gets them too; the 17 files leave the install as the original. 8: the lists `.contents` are made for the
  tape only (owner); `zeuscmp.py` leaves them out. The tape stays identical; `missing/` has only the three files of 10.
