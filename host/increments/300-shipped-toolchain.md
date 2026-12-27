# 300 ZEUS/WEGA 3.3: everything with the shipped compiler, libraries and headers; `old/` goes

## Status

active since 2026-12-27 on the branch `zeus33`, before 275, 280 and 292 are closed (owner); they go on in their own checkouts. Planned 2026-12-25 (owner). 310 follows. The rules: HOWTO_reconstruct.md, chapter 13.

## Background (owner 2026-12-25)

Until 3.21 every program is built with the compiler, the libc and the headers of its time (`old/`), because the proof was the byte identity with the original. For 3.3 that ends: everything is built only
with what the system itself ships: its compiler, its libraries, its headers. So the system can build itself, and `old/` is not needed any more.

## Goal

It begins with the change to the shipped tools: the only build of `src/` is the one of `make shipped` today, and all bugs that come up only because of that are fixed. It ends with the deletion of the
whole directory `old/`: every old compiler (`ccvN`, `sccvN`, vw, their passes and switches), every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...), the headers of `old/head`.
3.21 stays buildable from its tag `v3.21`.

## Done when

- `make` in `src/` uses no tool, library or header of `old/`, on both systems; `make install` takes the shipped build.
- Every bug that appears only with the shipped compilers is fixed (the second reason of SRC-7: a variable not set, another layout), in the source without `#ifdef SHIPPED`, its issue closed (ISS-3), its line in the changelog.
- No original binary is needed to build (to test: 305).
- checkall: one build per system, then the corpora on it; no shipped build, no `cmp`.
- All corpora pass on both systems; both boot in MAME and build themselves there.
- `old/` is gone; nothing in `src/`, `host/` and the Makefiles names it, `OLDROOT` or an old version; checkall without them is green.
- `/usr/src` gets the sources remote, local, getfile and putfile are built from, no copies.
- The `#ifdef OLD_*` are out of the passes of the shipped compiler; the passes stay byte-identical with those before.

## Steps

The change to the shipped tools:

1. [x] (2026-12-27, `300-inventory.md`) The list: what still builds with `old/` (compiler, libc, crt0, headers such as `old/head/oldv7`), and every `#ifdef SHIPPED` with its reason.
2. [x] (2026-12-27, `300-inventory.md`) The proof that replaces `cmp`: the corpora against the originals; which program has none or a thin one (`255-emulator-and-corpora.md`).
3. [ ] The change of the build (order of the owner, 2026-12-27; the numbers 3a to 3f are the order of the work):
   - 3a. [x] The Makefiles: only cc, scc, cas, ld, sld, as and the libraries of `/lib` and `/usr/lib`; no name of an old compiler, library or header; no SHIPCC. `-DSHIPPED` is set for all, the sources stay as they are. The kernels too, by scc.
   - 3b. [x] checkall: one build per system, the corpora on that very build; no `cmp` with an original, no second tree (V33-4).
   - 3c. [x] `checkall.sh -b` until it runs through. Its trees against those of `make shipinstall` of `f7f26cc74`: the same but for dates and the kernels. Both kernels booted in MAME (done 2026-12-27; Claude may do it, owner).
   - 3d. [x] The make process simpler: stage1, stage2, vw, vx, OLDROOT, the stamped crt0, codesz, symcut and the like out. `checkall.sh -b` again.
   - 3e. [x] (2026-12-27) The full checkall, still against the originals, when the owner releases it: the state everything later is compared with.
   - 3f. [ ] `#ifdef SHIPPED` resolved (done 2026-12-27); host against native directly in the compiler corpora, also in cchain and scchain, with the sources of `src/wega`, `src/zeus` and the kernels; test programs for the functions of the libraries no program uses; a corpus for taper.
4. [ ] The programs written in odd forms only for an old compiler (S-ODD-FORM): which are written plainly again (owner decides).
5. [ ] remote, local, getfile, putfile: one source again (owner 2026-12-25). For 3.21 `src/common/cmd/remote/usr.src/` holds copies of the four `.c` for `/usr/src`, because ZEUS delivers there another SCCS line
   than its programs have. In 3.3 byte identity no longer matters: the programs are built from the same files that `make install` puts into `/usr/src`; the copies go. The `Makefile` of `/usr/src` stays, no other file has it.
6. [x] (2026-12-27, as chapter 13; into the other chapters at the end) HOWTO_reconstruct.md for 3.3: GEN-1, GEN-3, SRC-5, SRC-7 to SRC-9, SRC-12, SRC-13, CHECK-1, CHECK-2 speak of byte identity and of the old compilers.

The end, only when 1 to 6 are done:

7. [ ] Who still uses `old/` (nobody any more): Makefiles, `host/tools` (oldroot.sh, wbin.sh, checkall.sh), `host/recon` (oldcc.sh, matrix, libc.py).
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them (`old/OLDCC_LOG.md`, 2026-12-23).
8. [ ] The deletion: `old/`, the tools that serve only it, `make oldroot`, the targets of checkall.
9. [ ] The documents: `old/OLDCC.md` and its log go with it (they stay in the history, tag `v3.21`); chapter 6 of HOWTO_reconstruct.md, `CLAUDE.md`, `host/KNOWLEDGE.md`.

Beside it, at any time:

10. [ ] The manual pages stay packed on the disk (owner 2026-12-25): `new.install` unpacks them no more, `man` unpacks a page itself before it formats it (`.z`, as `pcat` does). It saves about 1060 blocks in /usr
    (measured with 3.21; the partitions stay as they are). Measure how much longer the first call of a page takes (short, middle, long page; on the P8000 in MAME, not only in the emulator); later calls take the formatted page in
    `/tmp/man`. See who else reads `/usr/man`: makewhatis, whereis, the script `text`. ZEUS delivers its pages unpacked: the same `man` must read both.

## Decisions

- 2026-12-27 (owner): begins before 275 and 292 are closed. Order: steps 1 and 2 as an inventory, then the owner's word before step 3; `old/` is deleted at the very end.
- 2026-12-27 (owner): checkall compares no bytes any more and builds nothing twice; no `SHIPPED` builds; `-b` only builds.
- 2026-12-27 (owner): the aim is to need no original binaries. `tmp/zeus321update_root` was made here for the transition only.
- 2026-12-27 (owner): the expectations of the corpora go into git in an increment of their own (305); the tapes are talked over at the end (320).
- 2026-12-27 (owner): the libraries need no proof of their own beside the programs that use them.

## Log

- 2026-12-27: begun; the rules (HOWTO chapter 13, GIT-2).
- 2026-12-27: steps 1 and 2: `300-inventory.md`. The shipped build needs `old/` only for the two kernels.
- 2026-12-27: step 3a. The commands of the new build are those of the old `make shipinstall` (`make -n`, both systems); really built so far: all libraries and both kernels, by scc. The archives are made by `ar`:
  every `mkar.sh`, `shipar.sh` and `arhdr*.s` of `src/` is gone (owner). For LIB1 and LIB2 of ZEUS that was needed: with the member headers of the originals their sizes were wrong and the kernel did not link.
  scc stops at `canon` in `tty.c` of both kernels (issue #760): written with a pointer that is no register variable.
  The update tape is not built on this branch any more (owner): `mkupdate.py`, `make tape` of libc and `host/mame/zeus_update.py` are gone; the installation tape stays and still takes `update/update.csv`. `/lib/malloc.o` and `/usr/sys/sys/sys1.o`, which the update left beside their libraries, are not installed any more (owner).
  `expected-zeus321.csv` and `images-zeus321.sha256` still hold 3.21: to be written anew with the first build of 3.3.
  Not adapted yet, so broken until 3b: checkall, selfbuild.sh, nativebuild.sh, release.sh, `old/`. Comments in the C sources still name old compilers (3f).
- 2026-12-27: step 3b. checkall builds each system once in a tree of its own, side by side (`selfbuild.sh tools`, `boot`, `make`), and checks only the names of what is installed (`mkexpected.py names`); the corpora of
  the full run take that build. selfbuild.sh, hbin.sh (now with `wrun` and `emu`; wbin.sh is only for `old/`), release.sh, zeus-images.sh, nativebuild.sh and the disk with the sources follow; of these only selfbuild.sh and hbin.sh have run.
  The first `checkall.sh -b` was green: 1817 and 1859 files, no name missing, none too many; 3.5 minutes for both systems.
- 2026-12-27: step 3c, both systems of that checkall booted in MAME from disks made of its install trees (mkdisk.py; mktape.py and mkzeusdisk.py), multi-user, login, commands, cc and scc with a program each: WEGA
  `boottest.py` 11 of 11, ZEUS `zeus_boot.py` all commands and halt. zeus_boot.py: `-q` now holds for the boot too (on a busy host fsck of /z was silent for longer than 90 s).
- 2026-12-27: step 3c, the trees of the checkall against `make shipinstall` of `f7f26cc74`: byte for byte the same, WEGA 1785 files, ZEUS 1811, the libraries too, but for one: `/usr/src/Makefile` had got `-DSHIPPED` for `-s` in
  step 3a (put back). `make shipinstall` was run without the kernels there (they needed the old compilers): against the lists of 3.21 only compiled objects, the boot programs and the kernels differ, no text and no header.
- 2026-12-27: zeus321update merged (owner asked for it). Step 3d: every program is linked with `$(CRT0)` or `$(SCRT0)`, the start-up file of the system: `crt0.list`, `mkcrt0.sh`, the templates and the copies `crt0-NAME.o`
  are gone from src (`old/lib/libc/nonseg/crt` has its own), the PLZ programs share `plz/crt0.s`; codesz, symcut, the patch of LOAD, the scratch names of cc (cc.651.o), `orig/cmp.t.d.m` and the branches without -DSHIPPED in the
  Makefiles are out. `checkall.sh -b` green; its trees against those before: the same, the kernels too, but for the name of an object in the symbol table of delta, get, prs, val and (ZEUS) clear. `make clean` leaves some made
  files (vdef, egrep.c, expr.c and others; all in .gitignore): open.
- 2026-12-27: step 3f, `SHIPPED` is gone from src and host: 101 places, the text under it is the only one; `-DSHIPPED`, `SHIP` and `NOOPT` out of 98 Makefiles; the `.s` of plz/asm go to as directly, not
  through cpp. Built beside the full run of 3e (`NAME=33f`, both green), its install trees against those of that run: 1816 of 1817 and 1858 of 1859 files byte for byte the same, the kernels too. The one:
  `learn/ftuser/count`, whose rule never passed `-DSHIPPED`; it now ends with status 0 (before: 6, what printf left). Open: comments naming old compilers where they explain an odd form (step 4), the
  words "shipped build" in `compare/README.md` (305).
- 2026-12-27: step 3e, the full checkall against the originals: both systems built, the installed files as expected, all 382 corpora run, 379 of them without a difference. Five cases differed: csh tty-mail, cu debug-session and
  no-answer, uucico called-debug (the original itself not the same twice) and called-callback. The machine was under a load of 40 then. Each run alone three times on the same build, without the store: identical on both systems
  every time. So all corpora hold; the run itself ended as FAILED.

- 2026-12-22 (owner, from 270): old versions without users are deleted. 2026-12-25 (owner): all of `old/`, as the end of this increment, which begins with the change to the shipped tools (planned as 290 and
  300, made one the same day).
- 2026-12-25 (owner): the copies of the sources of remote for `/usr/src` (272) are taken back here (step 5).
