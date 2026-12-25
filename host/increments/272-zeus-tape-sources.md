# 272 ZEUS 3.21: the sources of what the installation tape still takes from the original

## Status

active (since 2026-12-25, beside 270). Planned 2026-12-25 (owner).

## Goal

`host/tapes/missing/` (24 files, 270) becomes empty: every file of the tape comes from the sources of the tree.

## Done when

- `host/tapes/missing/` is gone and `make -C host zeus-images` still makes the tape byte-identical.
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
| 6 | `usr/src/local.c`, `remote.c`, `getfile.c`, `putfile.c`: only line 1 (SCCS) differs from ours | 47739 | no new file: `src/common/cmd/remote/*.c`, line 1 changed by its install | there already |
| 6 | `usr/src/Makefile` | 2271 | `src/zeus/etc/usr.src.Makefile` | the original (text) |
| 7 | `.cshrc`, `etc/motd`, `etc/termcap`, `etc/ttytype` | 12127 | `src/zeus/etc/`: `dot.cshrc`, `motd`, `termcap`, `ttytype`, as `src/wega/etc` | the original (text; WEGA's differ in content) |
| 7 | `.login`, `.logout`, `.profile`, `etc/mnttab`, `etc/utmp`, `usr/adm/wtmp`, `usr/lib/cronlog` | 0 | no file: the install of `src/zeus/etc/Makefile` makes them empty | |
| 8 | the lists `.contents` (80) in the install tree | | no file: made (`Z.contents` of `host/tapes`) | done for the tape |
| 9 | `fpp.u.code`: the microcode of the floating point processor, which `boot` loads | 24398 | `src/zeus/uts/boot/fpp.u.code` | binary; a source is not known kept as data (owner 2026-12-25) |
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
After each: `cmp` with the file in `host/tapes/missing`, delete it there, `make -C host zeus-images` (the tape identical), findings (END-1), commit. The programs run in MAME (270): no corpus (owner?).

## Decisions

## Log

- 2026-12-25: planned.
- 2026-12-25: 1: `boot0.ct` byte-identical; `make tape TAPE=DIR` in `src/zeus/cmd`, `mktape.py --built DIR`, called by `zeus-images.sh`.
- 2026-12-25: 2: `srt0.s`: against the start of all three programs only the 11 addresses of the link differ, each the one of its symbol; the symbols in the same order. The Makefile of `standalone` comes with 3.
- 2026-12-25: 3: `samkfs` byte-identical with its symbols (issue #736). The symbols of the tape programs gave the names of the modules of `uts/boot`: 25 guessed ones replaced, `physbase` in `saio.h` in place of
  `segflag` and of an unused variable that had been put into `boot.c` for 2 bytes; `boot` stays identical.
- 2026-12-25: 4: `sawbz` byte-identical with its symbols (issue #740). Two forms gave the last bytes: `(!strcmp(a, b) != 0)` in the question of the drive type, and `?:` in the arguments of printf.
- 2026-12-25: 5: `sarestor` byte-identical with its symbols (issue #742): from getfile on it is `restor.c`. One loop of main stands as a goto form (S-ODD-FORM).
