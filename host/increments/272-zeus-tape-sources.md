# 272 ZEUS 3.21: the sources of what the installation tape still takes from the original

## Status

open (after 270). Planned 2026-12-25 (owner).

## Goal

`host/tapes/missing/` (24 files, 270) becomes empty: every file of the tape comes from the sources of the tree.

## Done when

- `host/tapes/missing/` is gone and `make -C host zeus-images` still makes the tape byte-identical.
- The files are installed by `make install VARIANT=zeus` and out of `host/OPEN_ZEUS`, but the programs of the tape, which are on no disk.

## Read first

- `host/tapes/README.md`; `src/zeus/uts/boot/Makefile` (the boot program: the same devices); chapter 3 of `host/HOWTO_reconstruct.md`.

## Steps

1. [ ] The programs of the tape:
   - [ ] `boot0`: 148 bytes of assembler, loads file 1 of the tape.
   - [ ] `sawbz` 1.8 (07/05/84), `samkfs` 4.6 (07/27/84), `sarestor` 4.12 (07/27/84): E707, nonsegmented, with their symbols (so the names are the real ones). They name the revisions of SYS.c, conf.c, misc.c,
     sio.c, zd.c, ct.c, smd.c, mt.c, md.c that `src/zeus/uts/boot` has; `sawbz` and `sarestor` also cvt.c and str.c. Missing are their own main sources, perhaps a start-up file. To start from: `src/zeus/cmd/wbz.c`,
     `src/common/cmd/mkfs.c`, `src/zeus/cmd/restor.c`, `src/wega/cmd/standalone/sa.mkfs.c`.
   - [ ] Where they are installed, for `mktape.py` (kind `file`, a path of the tree) but not on the disk.
2. [ ] The frame files: `.cshrc`, `.login`, `.logout`, `.profile`, `etc/motd`, `etc/termcap`, `etc/ttytype`, `etc/mnttab`, `etc/utmp`, `usr/adm/wtmp`, `usr/lib/cronlog`, `fpp.u.code`, `usr/src/*` (5).
3. [ ] The lists `.contents` (80) in the install tree and out of `host/OPEN_ZEUS`: not as files but made (owner 2026-12-25). `mktape.py` makes those of the tape already (`Z.contents`: every entry of a directory in
   its order with mode, uid, gid, as `upkeep -i`; `host/tapes/contents.csv` has the 3 of learn that differ). The tree has no modes and no order: from the tables of `host/tapes/install`, by the same function.
4. [ ] The older versions only the level 0 dump has (`usr/lib/crontab`, `usr/lib/tmac/tmac.m`, `tmac.v`): they are no files of 3.21. The owner decides whether they stay as data of the tape.

## Decisions

## Log

- 2026-12-25: planned.
