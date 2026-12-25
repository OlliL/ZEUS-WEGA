# 270 ZEUS 3.21: the installation tape and the disk

## Status

done (2026-12-25): the tape (byte-identical, made from the tree of the full run too), the disk, the installation and the boot in MAME; the full run is green. Planned 2026-12-22 (increment 200).

## Goal

The installation tape and the hard disk of ZEUS 3.21, as the floppies and disks of WEGA 3.1 in 180, from the install tree of the ZEUS build. What has no source yet is
taken from a directory, `host/tapes/missing/` (24 files at first), 1:1 from the original, as `host/floppies/start/files` for the start disk of WEGA (owner 2026-12-25). Its sources: 272.

## Done when

- `make -C host zeus-images TREE=INSTALL.zeus` makes `build/out/zeus/`: the installation tape as SIMH `.tap`, byte-identical with `tapes/images/zeus-3.21-install.tap` of github.com/tpaxia/Zilog_S8000
  (`$MAME_S8000`), and the disk, raw and `.chd`.
- `make -C host zeus-images-test`: ZEUS installs from that tape in MAME (tape controller of Mattis Lind, `MAME_ZEUS`); ours boots to the login. The comparison of the installed disk with ours only helps to find
  faults in our parts: no disk of ZEUS was ever delivered, there is no original, and the same bytes are no goal (GEN-14).

## Read first

- `host/tapes/README.md`; `180-release.md` (how WEGA 3.1 was released); `host/mame/README.md`.

## Steps

1. [x] `host/tapes/extract_tape.py` (one time: the tables `install/`, the files `missing/`), `mktape.py`: the tape, `cmp` with the original.
2. [x] `host/release/mkzeusdisk.py`: the disk, from the tape; `zeusdiskcmp.py` checks it.
3. [x] MAME with the tape controller, `~/git/mame`; the installation (`host/mame/zeus_install.py`), the comparison, the boot.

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
  records. According to `docs/research/s8000-tcc.md` there, ZEUS was installed from the original `.tap` (`Z T`) onto an MWDC disk; by us from our tape onto an SMD disk (log).

## Decisions

## Log

- 2026-12-22: planned.
- 2026-12-25: divided (owner): the release and the tag are 275, the old compilers 300. The lists `.contents` are not kept but made (owner): `mktape.py`, all 94 as in the original.
- 2026-12-25: installed from our tape in MAME onto an empty SMD disk (`zeus_install.py`, 5 minutes). Against our disk: 1396 paths and block 0 the same (found by it: the type of the root drive in block 0 is 1);
  what differs is what the running system writes: times of used devices, mnttab, utmp, wtmp, and the label of the root (labelit writes it to the mounted disk, the next sync writes the super block of the
  kernel over it; ours has it). Our disk boots: fsck without errors, login, the 4 file systems mounted, `/etc/halt`.
- 2026-12-25: the full run of 2026-12-25 (22:24, `beb799b08`): make, install, directories, ZEUS 1847 identical, 95 open, 0 failed; 53 emulator tests; all corpora green; `zeus-images` from its tree: the tape identical with the original.
