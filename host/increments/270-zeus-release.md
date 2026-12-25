# 270 ZEUS 3.21: the frame and the release v3.21

## Status

open (last of 3.21). Planned 2026-12-22 (increment 200).

## Goal

The release of ZEUS 3.21 as of WEGA 3.1 in 180: the install tree against a list, the tape images, the boot in MAME; WEGA built
beside it; the tag `v3.21` (both systems under one version number, 178). What it makes (owner 2026-12-25): the disk images of ZEUS and the installation tape.

## Done when

- `make release` builds ZEUS 3.21 (the install tree against a list made from `tmp/zeus321_root`) and WEGA (its own list).
- The installation tape of ZEUS as SIMH `.tap`, byte-identical with `tapes/images/zeus-3.21-install.tap` of github.com/tpaxia/Zilog_S8000 (`$MAME_S8000`); a disk image raw and `.chd`.
- The device nodes (`dev`: 65), the lists `.contents` (80), the data files, `.profile`,
  `.login`, `.logout`, `usr/src` (5 files ZEUS ships as sources).
- ZEUS boots in MAME (the S8000, Lua scripts in `host/mame/`) and installs from the tapes.
- The changelog for `v3.21` complete; the tag; the release on GitHub with the artifacts.
- 230 and 240 are done, with the programs put aside there (owner 2026-12-24); no program is left in `host/OPEN_ZEUS` without a decision of the owner.

## Read first

- `180-release.md` (how WEGA 3.1 was released); `200-zeus-321.md`.

## Steps

1. [ ] The list of ZEUS, the frame files.
   - [ ] The programs of the tape that are on no disk: file 0 (`boot0`, 148 bytes), `sawbz`, `samkfs`, `sarestor` (files 2 to 4) with the devices of `src/zeus/uts/boot`.
   - [ ] The table of the tape (inodes, times, block addresses, directories) and its writer, then `cmp`.
   - [ ] The disk image (as `host/release/mkdisk.py`, the layout of `sawbz`).
2. [ ] MAME: the S8000, the boot and installation tests. Needs a MAME with the tape controller (branch `s8000-development`).
3. [ ] The old versions without users (owner 2026-12-22): every old compiler (`ccvN`, `sccvN`, vw, their passes and switches)
   and every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...) and header directory of `old/head` that no Makefile of the
   tree uses any more since the packages went to ZEUS 3.21 is deleted from `old/` (with its switches in `old/OLDCC.md` and the
   generated `old/OLDCC_SWITCHES*.md`; `host/recon/oldcc.sh matrix check`); then checkall.
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them
   (`old/OLDCC_LOG.md`, 2026-12-23): build and compare them before a switch or a version is deleted.
4. [ ] The release, the tag.

## Known: the installation tape (measured 2026-12-25)

- 18 files, 1280 records, 11415116 bytes as `.tap`. Files 0 to 4 have records of 512 bytes, 5 to 17 of 10240.

  | File | Records | Content |
  |---|---|---|
  | 0 | 1 | primary boot program, 148 bytes and zeros; the monitor (`Z T`) loads it to address 0 |
  | 1 | 45 | `/usr/boot` without its header of 40 bytes, zeros at the end |
  | 2, 3, 4 | 42, 35, 52 | `sawbz` 1.8, `samkfs` 4.6, `sarestor` 4.12: complete E707 files with their symbols, zeros at the end |
  | 5, 6 | 274, 5 | dump of the root: level 0 (262 inodes), level 1 (14) |
  | 7, 8 | 258, 344 | dump of `/usr`: level 0 (414 inodes), level 1 (715) |
  | 9 to 17 | 20, 15, 93, 28, 6, 9, 20, 28, 5 | tar, blocking 20: acct, gopt, learn, sccs, zmenu, voldump, plzasm, games, crash (the order of `/etc/package`) |

- `sawbz`, `samkfs` and `sarestor` name the same SCCS revisions of SYS.c, conf.c, misc.c, sio.c, zd.c, ct.c, smd.c, mt.c, md.c as `src/zeus/uts/boot`; only their own main sources are missing.
- The dumps can be made again byte by byte: every record is parsed, `c_tapea` is always the number of the record, and the bytes of a header behind `c_count` are those of the header before it
  (0 exceptions in 1821 headers). What `make install` cannot give comes from a table: inode numbers, times, block addresses, the raw directories, and the few files whose level 0 version differs.
- The tar files: what stands behind the end of the archive is the buffer of the record before (all 9 files, 0 exceptions).
- The update tape was written with records of 4096 bytes: the rest at its end is the buffer 4096 bytes before (6 of 6), and the README of the images says so. The `.tap` there has 10240: for 280.
- The format of the medium (`TCC.md` there): four tracks, MFM, not QIC. A record is a preamble (4 zeros), 01, the length + 1 (16 bits), the data, CRC-16 (8005); a file mark is the length 1. The controller adds and
  removes all that. So `.tap` keeps what the software can see: the length of each record, file marks, bad records, and the tracks with the private markers 0x70000000 + track (SADIE).
  Not in it: gaps, preamble, CRC, and where the installation tape goes from one track to the next (the capture does not name the track).
- MAME: `mame s8000 -slot_tape tcc -tape1 X.tap`, only in the branch `s8000-development` of the fork (commit d9cf926ff0b of Mattis Lind; not in MAME upstream 2026-12-25). It reads and writes `.tap` only, at the level of
  records. According to `docs/research/s8000-tcc.md` there, ZEUS was installed from the original `.tap` (`Z T`) onto an MWDC disk; not repeated by us, and not known for the SMD disk.

## Decisions

## Log

- 2026-12-22: planned.
- Found by the corpora (2026-12-23): the modes and owners of a release come from a list (`host/release/expected-wega31.csv` for 3.1), not from `make install`, which
  leaves them to cp and the umask. ZEUS has modes of its own (755, 754, 4755 where WEGA has 751, 750, 4751): one list for both systems, ZEUS's (owner
  2026-12-23), with entries of its own for the 158 paths only WEGA has. Compared on the 1119 common paths: 332 modes differ, nearly all by the read bit for others
  (751/755, 4751/4755); nothing gets writable for all. The uucp programs must have ZEUS's 4115 (they are ZEUS's now, WEGA had 555). setuid new: kdb, dumpdir.
  No exception for WEGA, also not for L.sys and USERFILE (604; owner 2026-12-23; CHANGELOG.md). `make install` gives the uucp programs 4555 so far, ZEUS has 4115.
  With the list, one line for the changelog: programs can be read by all users (755 for 751), kdb and dumpdir are setuid.
- 2026-12-24: for the decision at the end (owner): `src/zeus/cmd` holds dump, dumpdir, restor, tar (WEGA has its own) and crash, frec, volcopy
  (does WEGA get them?).
