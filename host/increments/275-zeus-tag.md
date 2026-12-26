# 275 ZEUS and WEGA 3.21: the release and the tag v3.21

## Status

open (after 255, 262, 272). Planned 2026-12-25 (owner; until then part of 270).

## Goal

The release 3.21 of both systems, the tag `v3.21` (one version number, 178). It is delivered without -DSHIPPED (HOWTO_reconstruct.md, SRC-12).

## Done when

- `make release` builds ZEUS 3.21 (the install tree against a list made from `tmp/zeus321_root`; tape and disk of 270) and WEGA 3.21 (its own list; floppies and disks of 180).
- `host/OPEN_ZEUS` is empty (done 2026-12-26).
- The full run (CHECK-4) is green; both systems boot in MAME.
- The changelog for `v3.21` is complete, checked against all commits; the tag; the release on GitHub with the artifacts (the push: the owner).

## Read first

- `180-release.md`, `195-wega31-tag.md` (how WEGA 3.1 was released and tagged); `270-zeus-release.md`.

## Steps

1. [ ] The list of modes and owners for both systems (Known), `release.sh` for two systems.
2. [ ] The decisions of the owner (below).
3. [ ] The installation floppies of WEGA 3.21 (`host/floppies/manifest.csv`). Done 2026-12-25: `cparse` (167 blocks) from root4 to root1, `acctcom` from usr8 to root1 (it is in `/bin` now), `L-cmds` for `L-cmd`: every
   file of 3.1 has its place. The files new in 3.21 have their place too (103 lines; modes and owners of the ZEUS tape): every file of
   the install tree is on a floppy or in a package. The names on one floppy must differ, its CONTENTS takes 15 blocks at most (usr6, usr7 nearly full: the new manual pages are on usr9), a page whose name
   begins with `~` stays unpacked (new.install unpacks by letter). On the disk: / 6360 of 6718 blocks, /usr 11769 of 12478 (3.1: 11278).
   Done 2026-12-25 (owner): learn and the games are packages below /z, each a tar written straight onto a floppy with README and INSTALL (`host/floppies/README.md`, "The packages for /z"): learn1 1157 blocks, learn2
   (eqn, ftuser, macros: only in English) 403, games 587. WEGA has the paths /z/learn, /z/bin, /z/games, ZEUS its own (identical). INSTALL and the programs tried in the emulator, also as a normal user; not in MAME yet.
   /usr stays at 13000 blocks, all partitions as in 3.1 (owner 2026-12-25: the printed manuals name them). 12478 blocks are for files; free (measured, hard links once): 3.1 1200, 3.21 without learn and games 344,
   also without the four `/usr/lib/macros/cmp.*` (nroff/troff -cm) 782; a new kernel takes 191. Done 2026-12-25 (owner): WEGA does
   not install `cmp.*` and `ucmp.*`; without them `-cm` takes mmn and mmt by itself (same output, measured; mm and mmt call it so; 3.1 had none either). In reserve: packed manual pages (300, step 10).
   Then the installation from them in MAME (`host/release/installtest.py`): the floppies without the tables of 3.1 are not tested yet.
4. [ ] Two disks of ZEUS, as for WEGA (180): one without and one with the sources (owner 2026-12-26), raw and `.chd`, made by `make -C host zeus-images`. Both smd (128 MB) with the package plzasm; the second has `src` (`common`, `zeus`) and
   `old` on /z. Room (measured 2026-12-26, blocks): the sources 23383 and 7645, both after a whole build with all objects about 111000 (11000 files); free on /z 226742 (65509 i-nodes). The 16 bits of the block number are a limit
   of `zd` only (65536 blocks), `smd` counts in long. Then the native build on ZEUS in MAME: **the owner starts it himself**; prepare the disk, the way to boot it and the commands (for WEGA: 180, step 5).
5. [ ] The changelog, the full run, the tag, the release.

## Known

- Found by the corpora (2026-12-23): the modes and owners of a release come from a list (`host/release/expected-wega31.csv` for 3.1), not from `make install`, which
  leaves them to cp and the umask. ZEUS has modes of its own (755, 754, 4755 where WEGA has 751, 750, 4751): one list for both systems, ZEUS's (owner
  2026-12-23), with entries of its own for the 158 paths only WEGA has. Compared on the 1119 common paths: 332 modes differ, nearly all by the read bit for others
  (751/755, 4751/4755); nothing gets writable for all. The uucp programs must have ZEUS's 4115 (they are ZEUS's now, WEGA had 555). setuid new: kdb, dumpdir.
  No exception for WEGA, also not for L.sys and USERFILE (604; owner 2026-12-23; CHANGELOG.md). `make install` gives the uucp programs 4555 so far, ZEUS has 4115.
  With the list, one line for the changelog: programs can be read by all users (755 for 751), kdb and dumpdir are setuid.

## Decisions

- 2026-12-26 (owner): WEGA gets no program of `src/zeus` (crash, frec, volcopy) and keeps its own tar, dump, dumpdir, restor.
- 2026-12-26 (owner): the disk of ZEUS has the package plzasm (`mkzeusdisk.py --package`); the other eight stay on the tape (`/etc/package`). `/` has 89 blocks free with it.
- 2026-12-26 (owner): `host/OPEN_ZEUS` is empty. It held no program of ZEUS: 30 files only WEGA has (UGETTY, crypt, plz, plzcg, plzsys, `usr/lib/me`, `usr/lib/termv7`), which the ZEUS build does not install any
  more, and the 65 devices, which `zeuscmp.py` leaves out (made for the tape and the disk from `host/tapes/install`).

## Log

- 2026-12-25: planned.
