# 440 ZEUS/WEGA 4.0: together with 3.3, and the release

## Status

open; waits for 3.3 (300 and 310 on `zeus321`).

## Goal

4.0 is 3.3 plus the network: one tree, one tool chain, a release that is made by script.

## Done when

- `zeus321` with 3.3 is merged into `zeus40`; the full run is green.
- The local help is gone: `netcpp`, `scc321` (`scc.sh`), the `sed` for `mch.s`.
- `make release` makes tape, disks and floppies of 4.0 with their expected lists and checksums.
- The issues with the label `version:4.0` are closed (`gh issue list --label version:4.0`).

## Read first

- `400-network.md`, "Room for the network on the disk" and "Local help"; `270-zeus-release.md`; `concepts/network.md` 9.2.

## Known

- The release scripts lack: `packman.sh` after `make install`, `mktape.py --changed --net`, the floppies net1 and net2, the lists (`expected-zeus321.csv`, `images-zeus321.sha256`, `expected-wega321.csv` are those of 3.21).
- `adb` reads core files and registers at the wrong place on a kernel with the network: issue #758.

## Steps

1. [ ] The merge.
2. [ ] The compiler takes the sources of the network; the local help goes.
3. [ ] Issue #758.
4. [ ] The release scripts; the disks md and zd.
5. [ ] A `checkall` with a name of its own, then the full run.

## Decisions

- 2026-12-26 (owner): the release scripts wait, as 3.21 and 3.3 still change them. `adb` is mended only with 4.0.

## Not part of it

New functions of the network.

## Log
