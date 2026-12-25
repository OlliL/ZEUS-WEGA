# 275 ZEUS and WEGA 3.21: the release and the tag v3.21

## Status

open (after 255, 262, 272). Planned 2026-12-25 (owner; until then part of 270).

## Goal

The release 3.21 of both systems, the tag `v3.21` (one version number, 178). It is delivered without -DSHIPPED (HOWTO_reconstruct.md, SRC-12).

## Done when

- `make release` builds ZEUS 3.21 (the install tree against a list made from `tmp/zeus321_root`; tape and disk of 270) and WEGA 3.21 (its own list; floppies and disks of 180).
- No program is left in `host/OPEN_ZEUS` without a decision of the owner.
- The full run (CHECK-4) is green; both systems boot in MAME.
- The changelog for `v3.21` is complete, checked against all commits; the tag; the release on GitHub with the artifacts (the push: the owner).

## Read first

- `180-release.md`, `195-wega31-tag.md` (how WEGA 3.1 was released and tagged); `270-zeus-release.md`.

## Steps

1. [ ] The list of modes and owners for both systems (Known), `release.sh` for two systems.
2. [ ] The decisions of the owner (below).
3. [ ] The installation floppies of WEGA 3.21 (`host/floppies/manifest.csv`). Done 2026-12-25: `cparse` (167 blocks) from root4 to root1, `acctcom` from usr8 to root1 (it is in `/bin` now), `L-cmds` for `L-cmd`: every
   file of 3.1 has its place. Open: 616 files new in 3.21 are on no floppy (about 2850 blocks): learn (463 files in `/usr/lib/learn`, 1026 blocks, with its program and manual) and the games (504) go to floppies of
   their own (owner 2026-12-25), the rest (commands, libraries, manuals; about 860) into the free space or on another one; a floppy holds 456 i-nodes at most, its CONTENTS 15 blocks.
   Learn and the games are packages below /z (owner 2026-12-25), as the software for WEGA was delivered (pattern `tmp/emscp`): a tar written straight onto a floppy, with README and INSTALL (csh: asks, shows `df`, unpacks);
   not in new.install. Sizes as tar: the German courses C, editor, files, morefiles 1071 blocks, the English ones eqn, ftuser, macros 395 (together more than a floppy), the games 577. Fixed paths to move for WEGA: `/usr/lib/learn`
   (`lrndef`), `/usr/games` (adventure, lib/adventure, advsaver, fortune, quiz).
   /usr stays at 13000 blocks, all partitions as in 3.1 (owner 2026-12-25: the printed manuals name them). 12478 blocks are for files; free (measured, hard links once): 3.1 1200, 3.21 without learn and games 344,
   also without the four `/usr/lib/macros/cmp.*` (nroff/troff -cm) 782; a new kernel takes 191. Done 2026-12-25 (owner): WEGA does
   not install `cmp.*` and `ucmp.*`; without them `-cm` takes mmn and mmt by itself (same output, measured; mm and mmt call it so; 3.1 had none either). In reserve: packed manual pages (300, step 10).
   Then the installation from them in MAME (`host/release/installtest.py`): the floppies without the tables of 3.1 are not tested yet.
4. [ ] The changelog, the full run, the tag, the release.

## Known

- Found by the corpora (2026-12-23): the modes and owners of a release come from a list (`host/release/expected-wega31.csv` for 3.1), not from `make install`, which
  leaves them to cp and the umask. ZEUS has modes of its own (755, 754, 4755 where WEGA has 751, 750, 4751): one list for both systems, ZEUS's (owner
  2026-12-23), with entries of its own for the 158 paths only WEGA has. Compared on the 1119 common paths: 332 modes differ, nearly all by the read bit for others
  (751/755, 4751/4755); nothing gets writable for all. The uucp programs must have ZEUS's 4115 (they are ZEUS's now, WEGA had 555). setuid new: kdb, dumpdir.
  No exception for WEGA, also not for L.sys and USERFILE (604; owner 2026-12-23; CHANGELOG.md). `make install` gives the uucp programs 4555 so far, ZEUS has 4115.
  With the list, one line for the changelog: programs can be read by all users (755 for 751), kdb and dumpdir are setuid.

## Decisions still to be made (owner)

- `src/zeus/cmd` holds dump, dumpdir, restor, tar (WEGA has its own) and crash, frec, volcopy: does WEGA get them?
- Which packages of the tape the disk of ZEUS gets: `/usr` has 725 blocks free after the installation, not all fit (learn alone needs 1337). Now: none.

## Log

- 2026-12-25: planned.
