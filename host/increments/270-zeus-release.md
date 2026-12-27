# 270 ZEUS and WEGA 3.21: `make release` (the tape, the disks, the expected lists)

## Status

done 2026-12-26 (opened again that day by the owner: the release is made here, 275 holds the tag). Done 2026-12-25: the tape (byte-identical), the disk, the installation and the boot in MAME (steps 1 to 3). Planned 2026-12-22 (increment 200).

## Goal

The installation tape and the hard disk of ZEUS 3.21, as the floppies and disks of WEGA 3.1 in 180, from the install tree of the ZEUS build. What has no source yet is
taken from a directory, `host/tapes/missing/` (24 files at first), 1:1 from the original, as `host/floppies/start/files` for the start disk of WEGA (owner 2026-12-25). Its sources: 272.

## Done when

- `make -C host zeus-images TREE=INSTALL.zeus` makes `build/out/zeus/`: the installation tape as SIMH `.tap`, byte-identical with `tapes/images/zeus-3.21-install.tap` of github.com/tpaxia/Zilog_S8000
  (`$MAME_S8000`), and the disk, raw and `.chd`.
- `make -C host zeus-images-test`: ZEUS installs from that tape in MAME (tape controller of Mattis Lind, `MAME_ZEUS`); ours boots to the login. The comparison of the installed disk with ours only helps to find
  faults in our parts: no disk of ZEUS was ever delivered, there is no original, and the same bytes are no goal (GEN-14).

- `make release` builds ZEUS 3.21 and WEGA 3.21 in one call, as 180 did for WEGA 3.1: without `tmp/`, each install tree against its expected list (a file missing, one too many, another size or checksum: it stops),
  the media, a ZIP per kind, `SHA256SUMS`. ZEUS: the tape and the two disks; WEGA: the floppies, the start disk and the two disks of 180.
- `host/OPEN_ZEUS` is empty (done 2026-12-26).
- The end check is `checkall.sh -b`, not the full run (owner 2026-12-26): no code of a program changed since the full run of 262, the next one is that of 275.

## Read first

- `host/tapes/README.md`; `180-release.md` (how WEGA 3.1 was released); `host/mame/README.md`.

## Steps

1. [x] `host/tapes/extract_tape.py` (one time: the tables `install/`, the files `missing/`), `mktape.py`: the tape, `cmp` with the original.
2. [x] `host/release/mkzeusdisk.py`: the disk, from the tape; `zeusdiskcmp.py` checks it.
3. [x] MAME with the tape controller, `~/git/mame`; the installation (`host/mame/zeus_install.py`), the comparison, the boot.
4. [x] `host/release/expected-zeus321.csv`, the columns of `expected-wega31.csv` (path, type, mode, uid, gid, links, major, minor, size, sha256), written once by `mkexpected.py --zeus write`: all from the original tape (dumps and
   packages), every file held against `tmp/zeus321_root`. The SHA-256 of the original tape: `images-zeus321.sha256`. `zeus-images.sh` stops on a tree unlike the list and on another tape, with or without the original at hand.
   Done 2026-12-26: 1847 of 1847 files of the install tree as expected; the list made from our tape is the same.
5. [x] `host/release/expected-wega321.csv` (that of 3.1 is in the tag): written 2026-12-26 by `mkexpected.py write TREE` from the install tree of the full run, `host/floppies/manifest.csv` and `packages.csv`: 1966 entries, 1817 of
   1817 files. The manifest has the modes and owners of the tape of ZEUS for every path both have (26 modes, 543 owners, nearly all the manual pages: `doc`), and `sys/sched.h` (new since 262; it was on no floppy). The packages
   are in the list as their INSTALL leaves them, and on /z of the disk. All floppies and the disk hold it (`mkfloppies.py`, `mkpkg.py`, `mkdisk.py`).
6. [x] Two disks of ZEUS, as for WEGA (180): `zeus-3.21` without and `zeus-3.21-src` with the sources (owner 2026-12-26), raw and `.chd`, made by `make -C host zeus-images`; both smd (128 MB) with the package plzasm. Made
   2026-12-26 (`mkzeusdisk.py --src`): `src` and `old` on /z without `src/wega` but for its `head` (`old/` and lint read it); `zeusdiskcmp.py`: 0 errors. Room (blocks): the sources 23383 and 7645, both after a whole
   build with all objects about 111000 (11000 files); free on /z 226742 (65509 i-nodes). The 16 bits of the block number are a limit of `zd` only (65536 blocks), `smd` counts in long. Boots in MAME, the sources are there. The native build on it: 275 (owner 2026-12-26).
7. [x] `release.sh` for both systems, written 2026-12-26: after the images of WEGA `make install VARIANT=zeus` in the same tree with the same tools (as checkall), `zeus-images.sh` on it, then a ZIP per kind and one `SHA256SUMS` for all in
   `build/out/release` (`wega321-*.zip`, `zeus321-*.zip`). Run 2026-12-26: 18 ZIPs, WEGA 1817 of 1817 files, ZEUS 1847 of 1847, the tape with the checksum of the original; a second run gives the same ZIPs.
8. [x] The test: `make release` on Linux, the images of both systems boot in MAME, ZEUS installs from the tape. Done 2026-12-26: WEGA disk 1 and 2 (10 of 10 commands each), ZEUS from the tape (`zeusdiskcmp.py`: 0 errors), its two disks.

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

## Known: modes and owners

- The modes and owners of a release come from a list (`expected-wega31.csv`, `expected-zeus321.csv`), not from `make install`, which leaves them to cp and the umask (found by the corpora, 2026-12-23).
- **Corrected 2026-12-26**: the modes in `tmp/zeus321_root` are not those of ZEUS. It was unpacked with the right to read for all: 366 files have 4 more there than on the tape (0751 is 0755, 4111 is 4115, 0600 is 0604), no other
  difference. The tape counts. So ZEUS has nearly the modes of WEGA 3.1: of 1064 common files 14 differ: `etc/kdb` 4700 (WEGA 0700), `etc/dumpdir` 4751 (0750), `etc/killall` 0700 (0744), `uucico` 4111 (6111), `uuclean` 0700 (0100),
  `L.sys` 0600 (0400), `L-devices` 0644 (0400), ... The decision of 2026-12-23 (one list for both systems, ZEUS's, with entries of its own for what only WEGA has) was made on the numbers of the root ("332 modes differ, 755 for 751, 4115,
  604"): the rule stays, applied with the right numbers it changes 26 modes of WEGA; the L.sys and USERFILE stay unreadable for others (0600), and the programs too (0751). The `chmod` of the Makefiles that had the modes of the root are those of the tape now. Owners: 476 common files are of uid 5 in ZEUS, 0 in WEGA.
- `make install` gives the uucp programs 4555; the tape has 4111.

## Decisions

- 2026-12-26 (owner): the disk of ZEUS has the package plzasm (`mkzeusdisk.py --package`); the other eight stay on the tape (`/etc/package`). `/` has 89 blocks free with it.
- 2026-12-27 (owner): the disk with the sources has plz, plzsys and plzcg in `/usr/bin` (`mkzeusdisk.py --plz`): ZEUS 3.21 has no PLZ/SYS compiler, and `libp.a`, `plzcg2`, `plzcg3` are written in PLZ/SYS.
  The disk without sources and the tape stay as they are.
- 2026-12-26 (owner): `host/OPEN_ZEUS` is empty. It held no program of ZEUS: 30 files only WEGA has (UGETTY, crypt, plz, plzcg, plzsys, `usr/lib/me`, `usr/lib/termv7`), which the ZEUS build does not install any
  more, and the 65 devices, which `zeuscmp.py` leaves out (made for the tape and the disk from `host/tapes/install`).

## Log

- 2026-12-22: planned.
- 2026-12-25: divided (owner): the release and the tag are 275, the old compilers 300. The lists `.contents` are not kept but made (owner): `mktape.py`, all 94 as in the original.
- 2026-12-25: installed from our tape in MAME onto an empty SMD disk (`zeus_install.py`, 5 minutes). Against our disk: 1396 paths and block 0 the same (found by it: the type of the root drive in block 0 is 1);
  what differs is what the running system writes: times of used devices, mnttab, utmp, wtmp, and the label of the root (labelit writes it to the mounted disk, the next sync writes the super block of the
  kernel over it; ours has it). Our disk boots: fsck without errors, login, the 4 file systems mounted, `/etc/halt`.
- 2026-12-25: the full run of 2026-12-25 (22:24, `beb799b08`): make, install, directories, ZEUS 1847 identical, 95 open, 0 failed; 53 emulator tests; all corpora green; `zeus-images` from its tree: the tape identical with the original.
- 2026-12-26 (owner): `make release` with all that belongs to it moved here from 275; steps 4 to 8.
- 2026-12-26: found by the disk with the sources: `inline.wega.sed` and `inline.zeus.sed` of 262 had 15 characters, more than a name can have on both systems: now `inl.wega.sed`, `inl.zeus.sed` (LIB1 of ZEUS identical, LIB1 of WEGA the same members).
- 2026-12-26: found by `make release` and its test, repaired: `mkstart.py` took the lengths of built files from `start.csv` (the kernel of 262 did not fit its entry); the CopyQM images had the time of the conversion in
  their head (`mkfloppies.py`, `fixtime()`); `zeus_boot.py` ran a new disk with the old `diff/disk.dif` of MAME.
- 2026-12-26: `sa.mkfs` of WEGA counted the 0 at the end of the free list as a free block, so the first start after an installation stopped at fsck: repaired (owner, #757). Then installed from the floppies in MAME
  (1431 of 1431 entries, the first start without a repair) and the three packages (533 of 533; learn and the games start).
- 2026-12-26: the closing check `checkall.sh -b` on `0495851a8`: ALL OK. 270 done.
