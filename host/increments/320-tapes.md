# 320 ZEUS/WEGA 3.3: how the tapes are handled

## Status

open; at the end, to be talked over with the owner first (2026-12-27).

## Goal

Decide what the tapes of ZEUS are for 3.3 and how they are made. Nothing has to be byte-identical with an original any more.

## Known

- The update tape is not built any more (300, 2026-12-27).
- `host/tapes/mktape.py` lays the update over the tables of the original installation tape of 3.21 (`install/*.csv`, `*.dir`, `missing/`, `update/update.csv`): i-nodes, dates, block addresses, what was left in the buffers. All that
  served only the identity with the original.
- The disks of ZEUS are made from the installation tape (`host/release/mkzeusdisk.py`), so what changes here reaches them. `images-zeus321.sha256` holds the checksum of the tape of 3.21.

## Steps

1. [ ] With the owner: which tapes there are for 3.3, which form (dump and tar as before, or simpler), what they hold; whether the disks still come from the tape or directly from the install tree.
2. [ ] A simple mktape without the tables of the original; `missing/`, `update/` and what else serves only the old tape goes.
3. [ ] The installation from the tape, tried in MAME.

## Decisions

## Log
