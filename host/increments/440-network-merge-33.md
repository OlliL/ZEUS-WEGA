# 440 ZEUS/WEGA 4.0: together with 3.3, and the release

## Status

open, the next one on `zeus40`; begins when 302 (`old/` deleted) is done on `zeus33` and the owner says so, ends after 350. 420, 430 and the real card of 450 come after it (owner 2026-12-27).

## Goal

4.0 is 3.3 plus the network: one tree, one tool chain, a release that is made by script.

## Done when

- `zeus33` with the finished 3.3 (350) is merged into `zeus40`; the full run is green.
- The local help is gone: `netcpp`, the `sed` for `mch.s`.
- The names of 2.11BSD stand in the sources again (the list under Known), except where our kernel has another function of that name.
- `make release` makes tape, disks and floppies of 4.0 with their expected lists and checksums.
- The issues with the label `version:4.0` are closed (`gh issue list --label version:4.0`).

## Read first

- `400-network.md`, "Room for the network on the disk" and "Local help"; `270-zeus-release.md`; `concepts/network.md` 9.2.

## Known

- The release scripts lack: `packman.sh` after `make install`, `mktape.py --changed --net`, the floppies net1 and net2, the lists (`expected-zeus321.csv`, `images-zeus321.sha256`, `expected-wega321.csv` are those of 3.21).
- `adb` reads core files and registers at the wrong place on a kernel with the network: issue #758.
- Names shortened for the tools that see only 8 characters (the linker 7 and the underscore), to be taken back:
  `uts/bsd/machine/names.h`, second part (22 names; the first part, `copyin`, `copyout`, `bcopy`, `bzero`, `mfree`, `time`, stays: our kernel has its own),
  `head/bsd/netnames.h`, `inetd.c` (`chargen_dg` ...), `telnetd.c` (`getterminaltype`, `terminalname`), `uts/net/tty_pty.c` (`PK_DATA` ... for `TIOCPKT_DATA` ...).
  `tcp_kdle`, `tcp_kntv` (`tcp_timer.h`): look whether they are ours or of 2.11BSD.
- Measured 2026-12-27 with the original binaries: `cc` and `scc` of 3.21 and of its update keep `gethostbyname` and `gethostbyaddr` apart, in the object, in the link and as locals.
  What still holds the kernel back is `sld -Ns` (names of 8 characters) and the old compilers (`sccvl`, `sccvk`) of its edge; these go with 3.3 (300: `old/` is deleted).
- The Makefiles of the network name old compilers (`ccvz`, `sccvz` in `lib/libnet` and `cmd/net`, `sccvl`, `sccvk` in `uts/net` and `uts/inet`): they take `cc` and `scc` when `old/` goes.

## Steps

1. [ ] The merges of `zeus33`, each with a `checkall.sh -b` (`NAME=z40`):
   - [ ] after 302 (its checkall green), before the fixes of 310: the large one. The Makefiles of the network take `cc` and `scc`. A fault of `cc`, `scc`, `ld` or `sld` that shows is reported at once, so that 3.3 can still mend it.
   - [ ] after 306
   - [ ] in 310, after the libraries and the kernel
   - [ ] in 310, after the tool chain
   - [ ] in 310, after the commands
   - [ ] after 350: the last one; then steps 3 to 5
2. [ ] After the first merge: the compiler takes the sources of the network; the local help goes. The names of 2.11BSD come back, when the compiler of the update (286) is in the tree and builds the kernel and the network; how the kernel is linked without `-Ns` is to be tried (size of the symbol table, `ps`, `adb`, `nlist`).
3. [ ] Issue #758.
4. [ ] The release scripts; the disks md and zd.
5. [ ] A `checkall` with a name of its own, then the full run.

## Decisions

- 2026-12-26 (owner): the release scripts wait, as 3.21 and 3.3 still change them. `adb` is mended only with 4.0.
- 2026-12-27 (owner): the names shortened for the network are taken back, when the compiler of the update is there; not now.
- 2026-12-27 (owner): after 3.3 everything is built with the shipped compiler, linker and libc only. A fault of `ld` or `sld` that shows then is mended there, not gone around in the network.
- 2026-12-27 (owner): first 3.3, then 440, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.
- 2026-12-28 (owner): the parent of `zeus40` becomes `zeus33`, with the first merge after 302: not before, as 302 changes the same Makefiles and scripts; not only after 3.3, as 306 and 310 change many sources and a fault of the tools found by the network can still be mended in 3.3. `zeus33` holds all of `zeus321update`, which is merged directly no more.

## Not part of it

New functions of the network.

## Log

- 2026-12-28: a merge of `zeus33` (`99343be5c`, 302 just begun) tried without touching the tree: 14 conflicts, all in Makefiles, scripts, lists and documents, none in a C source.
