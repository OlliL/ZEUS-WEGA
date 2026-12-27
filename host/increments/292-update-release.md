# 292 ZEUS 3.21 UPDATE: the tapes, the full release, the tag

## Status

active since 2026-12-27. Planned 2026-12-26 (owner).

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
2. [ ] Its installation on ZEUS 3.21 in MAME.
3. [ ] The full installation tape and the hard disks with the update; the expected lists of both systems.
4. [ ] `make release` for all; the boots in MAME.
5. [ ] The full run, the head of the changelog, the tag.

## Decisions

- 2026-12-26 (owner): the full release carries a new kernel, generated with `sys1.o` and `md.o` of the update. It is the one meant difference to "3.21 with the update installed", where the kernel is the old one until a sysgen: the list of
  files left out of the comparison holds the kernel and nothing else.
- 2026-12-27 (Claude, for the owner to confirm): the release still names itself 3.21. The full tape is the file `zeus-3.21-update-install.tap`, not to be taken for the original; the labels of its dumps are the old ones, their dates
  are moved by whole days behind the last file of the update; the kernel has the date of `md.o`. Modes, owners and dates of the files are those of the update tape; `/usr/lib/me` is 755, root.
- Open (the owner): how the branch gets into `master`, the tag.

## Not part of it

- The native build in MAME: the owner alone.

## Log

- 2026-12-26: planned (280 divided, owner).
