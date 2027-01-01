# 320 ZEUS/WEGA 3.3: how the tapes are handled

## Status

done 2026-12-31.

## Goal

Decide what the tapes of ZEUS are for 3.3 and how they are made. Nothing has to be byte-identical with an original any more.

## Known

- The update tape is not built any more (300, 2026-12-27).
- `host/tapes/mktape.py` lays the update over the tables of the original installation tape of 3.21 (`install/*.csv`, `*.dir`, `missing/`, `update/update.csv`): i-nodes, dates, block addresses, what was left in the buffers. All that
  served only the identity with the original.
- The disks of ZEUS are made from the installation tape (`host/release/mkzeusdisk.py`), so what changes here reaches them. `images-zeus321.sha256` holds the checksum of the tape of 3.21.

## Steps

1. [x] With the owner: which tapes there are for 3.3, which form (dump and tar as before, or simpler), what they hold; whether the disks still come from the tape or directly from the install tree.
2. [x] A simple mktape without the tables of the original; `missing/`, `update/` and what else serves only the old tape goes.
3. [x] The installation from the tape, tried in MAME.

## Decisions

- 2026-12-31 (owner): one installation tape for 3.3 with the 18 files in the order of 3.21. The dumps of level 0 have the whole system, those of level 1 are empty (sarestor reads two for each file system).
- 2026-12-31 (owner): the disks of ZEUS come from the install tree, as those of WEGA, not from the tape any more; the tape is proven by the installation in MAME, whose disk is compared with the one made on the host.
- The times on the tape and the disks: `src/RELEASE_DATE` (#905). No checksum of the tape is kept: it is read back and compared with the tree each time (`mktape.py`).

## Log

- 2026-12-31: `host/tapes/manifest.csv` (written once from the tape as it was until now, then compared: the same names, modes, owners, links, devices), `zeusfiles.py`, `mktape.py` new; `install/`, `missing/`, `update/`, `extract_tape.py`,
  `images-zeus321.sha256` gone. The lists are `expected-wega.csv`, `expected-zeus.csv` now, the files of the release `wega33-*`, `zeus33-*`, `zeus-3.3*`. `/` of the disk has 41 blocks free, as before.
