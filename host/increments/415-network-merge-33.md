# 415 ZEUS/WEGA 4.0: together with 3.3, and the release scripts

## Status

done 2027-01-01 on `zeus40` (begun 2026-12-28); all merges of `zeus33` are made, the last with the released 3.3; the parent of `zeus40` is `master` (`v3.3`) since 2027-01-01. 420, 425, 430, 435 and the release (440) come after it; the card (450) is for 4.1 (owner 2027-01-01).

## Goal

4.0 is 3.3 plus the network: one tree, one tool chain, a release that is made by script.

## Done when

- `zeus33` with the finished 3.3 (350) is merged into `zeus40`; the full run is green.
- The local help is gone: `netcpp` (done 2026-12-28), the `sed` for `mch.s`; the two places of issue #760 under `#ifdef Z8000` (`in.c`, `tcp_subr.c`; done 2026-12-28).
- The names of 2.11BSD stand in the sources again (the list under Known), except where our kernel has another function of that name.
- `make release` makes tape, disks and floppies of 4.0 with their expected lists and checksums.
- The issues #758, #759 and #909 are closed. The others with the label `version:4.0` belong to 425 and 430, all are closed with the release (440).

## Read first

- `400-network.md`, "Room for the network on the disk" and "Local help"; `270-zeus-release.md`; `concepts/network.md` 9.2.

## Known

- Names shortened for the tools that see only 8 characters (the linker 7 and the underscore), taken back 2026-12-28:
  `uts/bsd/machine/names.h`, second part (22 names; the first part, `copyin`, `copyout`, `bcopy`, `bzero`, `mfree`, `time`, stays: our kernel has its own),
  `head/bsd/netnames.h`, `inetd.c` (`chargen_dg` ...), `telnetd.c` (`getterminaltype`, `terminalname`), `uts/net/tty_pty.c` (`PK_DATA` ... for `TIOCPKT_DATA` ...).
  `tcp_kdle`, `tcp_kntv` (`tcp_timer.h`) are of 2.11BSD and stay.
- Measured 2026-12-27 with the original binaries: `cc` and `scc` of 3.21 and of its update keep `gethostbyname` and `gethostbyaddr` apart, in the object, in the link and as locals.
  What still holds the kernel back is `sld -Ns` (names of 8 characters) and the old compilers of its edge; these are gone since the merge of 302.

## Steps

1. [ ] The merges of `zeus33`, each with a `checkall.sh -b` (`NAME=z40`):
   - [x] 2026-12-28: after 302 (its checkall green), before the fixes of 310: the large one. The Makefiles of the network take `cc` and `scc`. A fault of `cc`, `scc`, `ld` or `sld` that shows is reported at once, so that 3.3 can still mend it.
   - [x] (2026-12-28) after 304, 308 and 306 without its step 1 (`0d3fdb624`); that step, the odd forms, comes with a merge of its own
   - [x] (2026-12-28) 306 finished (its step 1; `1baa7c59a`)
   - [x] (2026-12-28) in 310, the first part of its step 2a: #760 and #785 (`9f7db804f`); the two ways around #760 in the network are gone
   - [x] (2026-12-28, `e80f127cc`) in 310, after its step 2 (compiler, `cas`, `ld`, `sld`, the other tools): the network is built by the mended compiler
   - [x] (2026-12-28, `c687a7bdf`) in 310, after its step 3 (libraries): `setpgrp` of `slibnet` is gone, that of `slibc` works (#475)
   - [x] (2026-12-29, `48989da4e`) in 310, after its step 4 (kernel): `u_arg` has 8 words (#753); both kernels with the network ran in MAME, one after the other
   - [x] (2026-12-29, `e19a22b83`) in 310, after its step 5 (file systems, backups, packages, SCCS): no conflict
   - [x] (2026-12-29, `1f307b93e`) in 310, after its step 6 (the other commands): conflicts in `su`, `killall`, `sysgen` of ZEUS
   - [x] (2026-12-30, `8bf485009`) 310 to 319
   - [x] (2027-01-01, `6851f551f`) after 350, the last one; behind it `master` (`e3b52a284`, `v3.3`) as a parent
2. [x] (2026-12-28; the `sed` for `mch.s` stays: the assemblers know no `#ifdef`) After the first merge: the compiler takes the sources of the network; the local help goes. The names of 2.11BSD come back, when the compiler of the update (286) is in the tree and builds the kernel and the network; how the kernel is linked without `-Ns` is to be tried (size of the symbol table, `ps`, `adb`, `nlist`).
3. [x] (2027-01-01, `f7dc07b44`) Issue #758.
4. [x] (2027-01-01, `b8798296d`) The release scripts; the disks md and zd (md not tried: MAME lacks the ROMs of its controller).
5. [x] (2027-01-01, `d8e8e2552`) After the last merge of 3.3: the changes against lost characters of the serial lines also for the kernels without the network, their `#ifdef INET` goes (they help every fast line, not only SLIP; #906, #759):
   `clokint` (`uts/sys/trap.c`), `mdstrategy` and `mdint` (`md.c`), `bqflush` (`bio.c`, with the `bflush` of ZEUS), the counters and messages of `siok.c` (without `slqlost`, which is of SLIP; tty(4) and the changelog say "a kernel with the network").
   The kernels without the network then differ from 3.3; their corpora and a boot in MAME.
6. [x] (2027-01-01) A `checkall` with a name of its own, then the full run.

## Decisions

- 2026-12-26 (owner): the release scripts wait, as 3.21 and 3.3 still change them. `adb` is mended only with 4.0.
- 2026-12-27 (owner): the names shortened for the network are taken back, when the compiler of the update is there; not now.
- 2026-12-27 (owner): after 3.3 everything is built with the shipped compiler, linker and libc only. A fault of `ld` or `sld` that shows then is mended there, not gone around in the network.
- 2026-12-27 (owner): first 3.3, then 415, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.
- 2026-12-28 (owner): the parent of `zeus40` becomes `zeus33`, with the first merge after 302: not before, as 302 changes the same Makefiles and scripts; not only after 3.3, as 306 and 310 change many sources and a fault of the tools found by the network can still be mended in 3.3. `zeus33` holds all of `zeus321update`, which is merged directly no more.
- 2027-01-01 (owner): the number is 415 now (was 440), so that the numbers follow the order.
- 2027-01-01 (owner): with 3.3 released the parent of `zeus40` becomes `master`, so that the squashed merge of 4.0 into it has no conflicts.
- 2026-12-31 (owner): the changes of #906 become common to all kernels only after the last merge of 3.3 (step 5); 3.3 itself does not get them.

## Not part of it

New functions of the network.
- 2026-12-28 (owner): 310 on `zeus33` goes compiler and tools, libraries, kernel, commands that can lose data, the other commands (its steps 2 to 6); after each a merge into `zeus40`. #758, #759 and #834 (`version:4.0`) are not for 310: #834 does no harm in 3.3, whose kernels are all linked with `-Ns`.

## Log

- 2026-12-28: a merge of `zeus33` (`99343be5c`, 302 just begun) tried without touching the tree: 14 conflicts, all in Makefiles, scripts, lists and documents, none in a C source.
- 2026-12-28: the first merge (`zeus33` at `ae8f04ec2`: 302 done). The network is built by `cc` and `scc` of the system; `netcpp` is gone, as the `cpp` of the update has room for 32000 bytes (`SBSIZE`; the network needed 28000). `scc` stops at two files of the network
  with issue #760 (`in_control()`, `tcp_respond()`: a structure assigned through a register pointer): the pointers are no register variables there now, as `zeus33` does it in `tty.c`. The lists `expected-*321.csv` hold the files of 4.0 (WEGA 109, ZEUS 114 more;
  the lists of 3.3 lose nothing), `mkexpected.py` knows the package net; `images-zeus321.sha256` is still that of 3.3 (step 4). The package net takes 660 blocks of /usr (590): its pages are not packed before 308.
  `usr/lib/net` is gone (empty, from the first draft). The time `ps` shows for itself is now rounded to 0:01 in its corpus, not 0:00: it also looks for `_netoff`, which a kernel without the network does not have (a guess, not measured: so it reads the whole symbol table).
  308 (packed manual pages) is done here already (`man`, `getNAME`, `whereis`, `packman.sh`, `new.install`, commit `6fa937510`): `zeus33` can take it from here, else the two will conflict.
  Checked: `checkall.sh -b`, `compare/uts/netstack` on both systems, the corpora man, getNAME, whereis, su, ps, pstat, login, killall, crash. Not yet: the native build.
- 2026-12-28: both kernels with the network, compiled by the new `scc`, booted in MAME to multi-user, one after the other (disk1 of 3.3 with `netdisk.py`; tty2, CSLIP, 9600 baud). On each: `ps`, `pstat`, `ifconfig`, `netstat`; `ping` to lo0 and in both directions
  over the line without loss; telnet from Linux with login, commands and logout; ftp from Linux and from the machine, put and get, the files equal. No bad checksum, no mbuf refused. Not tried: a kernel linked by sysgen on the machine, a line of 19200 baud.
- 2026-12-28: the second merge (`zeus33` at `0d3fdb624`, owner: 306 is not quite finished, the state is worth it). Ten conflicts, all from the packed manual pages both sides have (308 was taken from here): the sources are the same, for comments the side of `zeus33` is taken;
  `CHANGELOG.md` has a chapter 4.0 against 3.3 and the chapter 3.3, where the packed pages now stand. `checkall.sh -b` (z40): ALL OK, all files as in the lists (WEGA 1926, ZEUS 1966). As recorded: man, getNAME, whereis, login, su, ps, pstat and the thirteen new corpora of the libraries
  (the emulator must be built anew first: `lock`); the test of the stack on both systems. A tape with packed pages and the package net (`mktape.py --update --changed --net`) holds exactly the files of the tree (`mkexpected.py --zeus holds`).
  `images-zeus321.sha256` is that of 3.3 and wrong for 4.0: `zeus-images.sh` does not give `--net` yet; both with step 4.
- 2026-12-28: the first merge had brought 145 made files below `old/` into git (ignored before, until 302 took their lines out of `.gitignore`): deleted.
- 2026-12-28: the third merge (`zeus33` at `1baa7c59a`: 306 done). Four conflicts: `ps.c`, `sysgen.c` (an unused variable beside one of the network) and the two lists. The kernel sources both sides changed merged by themselves, `zeus33` had only taken out unused variables.
  `checkall.sh -b` (z40): ALL OK; the lists written anew, against 3.3 only the programs, headers and kernels of the network differ. As recorded: ps, pstat, login, su, killall, crash, man, whereis, getNAME, libc, ld, sld, codgen, scodgen; the test of the stack on both systems. Not booted in MAME.
- 2026-12-28: the fourth merge (`zeus33` at `9f7db804f`: codgen mended, #760 and #785). One conflict (`.gitignore`). `in_control()` and `tcp_respond()` are those of 2.11BSD again. `checkall.sh -b` (z40): ALL OK; 18 files of each system changed in their contents (the passes, `adb`, `sld`, `awk`, `dump`, `restor`, programs and modules of the network,
  the kernels), the lists written anew. As recorded: codgen, scodgen, gopt, sld, adb, awk, dump, dumpdir, restor, dumpzeus, restorzeus, ps, pstat, crash, login, su; the test of the stack on both systems. Not booted in MAME.
- 2026-12-28: the fifth merge (`zeus33` at `e80f127cc`: step 2 of 310, compiler, `cas`, `ld`, `sld` and the other tools mended). No conflict. `checkall.sh -b` (z40): ALL OK; 365 files of WEGA and 350 of ZEUS changed in their contents, the lists written anew; what does not belong to the network is byte for byte as in the last build of `zeus33` (33m), so its full run holds here (CHECK-14).
  As recorded: login, su, crash, ps, pstat, killall, adb, man, whereis, getNAME; the test of the stack on both systems. That test crashed first: its `reorder.py` made up for a fault of `z8k-emu`, which is mended (#822); it is deleted. Both kernels with the network linked by the old and the new `sld`: 2 and 16 bytes differ, all in the symbol table (#81).
  `CHANGELOG.md`: the chapter 4.0 in the form of 3.3; its line "written and checked up to" stands in the chapter, not at the head, where that of 3.3 changes with every commit. Not booted in MAME.
  Step 2 can begin: nothing of 310 is awaited for it any more but what the kernel step brings.
- 2026-12-28: step 2. The names of 2.11BSD are back: `netnames.h` is deleted (also from /usr/include/bsd), `names.h` has only the names our kernel uses itself. The kernels with the network are linked without `-Ns` (`sysgen` of ZEUS, `make.net` of WEGA); the others keep it. Without `-Ns` drivers of WEGA were missing and ZEUS had two variables
  `numterm` and `numterms`: written in full now (issue #834; in `src/wega/uts`, `src/*/head/sys/systm.h`). Proof: code and data of all four kernels are byte for byte as before, only the symbols grow (266 bytes); ZEUS links with every answer of `sysgen` tried (8 sets of drivers, with and without ICP); the test of the stack is ok on both systems.
  Found by the way: the corpora `sysgen`, `sysgenzeus`, `package`, `whodo` and `which` were still those of 3.3 and failed since the first merge. The cases answer the new question of `sysgen` for the network (n: the lines of 3.3), there are new ones with y and `-n`; `package` has ten packages; `ps` under `whodo` takes 0:01, as already recorded for `ps`; the path under `which` has /z/bin. Recorded again.
  The full run behind it (below) found one more.
- 2026-12-28: the full run (owner; `4557e4400`, NAME=z40): 395 of 396 corpora as recorded; `mfs` lists `/z`, where `net` and `bin` are new: meant, its case `umount` recorded again. All installed files as in the lists. With it `zeus40` is the green state the next merge is held against (CHECK-14). Not in it: a corpus of the network programs (420), MAME, `nativebuild`.
- 2026-12-28: the sixth merge (`zeus33` at `c687a7bdf`: step 3 of 310, the libraries mended). No conflict. `checkall.sh -b` (z40): ALL OK, the lists written anew; both kernels with the network are byte for byte as before. What does not belong to the network is byte for byte as in the last build of `zeus33` (33p), so its corpora hold here too (CHECK-14); as recorded are also those of the programs that differ (`login`, `su`, `ps`, `pstat`, `killall`, `whodo`, `which`, `mfs`, `crash`, `sysgen`, `sysgenzeus`, `package`, `adb`, `kdb`, `timex`, `init`) and `wump`, `prof`, `fc`. The test of the stack is ok on both systems.
  `setpgrp` of our own in `libnet/netseg.s` is deleted; a segmented program linked with `-lnet` makes its own process group on both systems. The next merge is after step 4 (kernel), with both kernels in MAME.
- 2026-12-29: the seventh merge (`zeus33` at `48989da4e`: step 4 of 310, the kernel mended). One conflict, `compare/sysgen/expected.txt`: recorded again, what changes is what 3.3 changed there. `u_arg` has 8 words now; the calls of the network keep `u_narg`, they need up to 10.
  `struct user` is 1710 bytes with the network (1504 without), 1874 are left for the stack: the table of `concepts/network.md` says so; the layout table and `ulayout.h` are those of 3.3, as measured. `dev/wega` was not used by the network.
  `checkall.sh -b` (z40): ALL OK, the lists written anew. Against the last build of `zeus33` (33) only the files differ that differed before the merge, all of the network, so its corpora hold here (CHECK-14); as recorded: `kern`, `adb`, `login`, `su`, `ps`, `pstat`, `killall`, `whodo`, `which`, `crash`, `kdb`, `sysgenzeus`, `package`, `mfs`, `timex`, `init`, `sysgen`.
  The test of the stack is ok on both systems. The kernels with the network are 470 (ZEUS) and 228 (WEGA) bytes smaller.
- 2026-12-29: both kernels with the network of the seventh merge in MAME, one after the other (disk1 of 3.3 with `netdisk.py`; tty2, CSLIP, 9600 baud): multi-user, `ps`, `pstat`, `ifconfig`, `netstat`; `ping` to lo0 and in both directions without loss; telnet from Linux;
  ftp from Linux and from the machine, put and get, the files equal. No bad checksum, no mbuf refused, no error on the line. Not tried: a kernel linked by sysgen on the machine, 19200 baud, the new boot of ZEUS (#721; the disk has the one of 3.21). The next merge is after step 5 of 310.
- 2026-12-29: the eighth merge (`zeus33` at `e19a22b83`: step 5 of 310). No conflict; `sarestor.c` and `sawbz.c` have the new checks of 3.3 and the sizes of 4.0. checkall -b: only files of the network differ from the build of 3.3 (67 WEGA, 82 ZEUS); the stack test and 17 corpora hold; the lists of the release written anew. No corpus covers `sarestor` and `sawbz`, and neither has run since the merge. - 2026-12-29: the ninth merge (`zeus33` at `30564d485`: #393, the kernel counts the commands, blocks and busy ticks of the disks). One conflict, `compare/sysgen/expected.txt`: recorded again, the archives of the kernel have other sizes. The stack test and the same corpora hold; only files of the network differ from the build of 3.3.
- 2026-12-29: the tenth merge (`zeus33` at `1f307b93e`: step 6 of 310, all other commands). Conflicts in `su.c` (`/z/bin` in the PATH), `killall.c` (the long entries of the process table), `sysgen.c` of ZEUS (the network), the corpus sysgenzeus and the lists. The question of `sysgen` for the network ends at the end of the input too (#720), `killall` reports a read error also with the network. checkall -b: only files of the network differ from the build of 3.3 (67 WEGA, 82 ZEUS); the stack test and 17 corpora hold, sysgenzeus and one case of su recorded again. Not run in MAME: the kernel is that of the ninth merge.
- 2026-12-29: the eleventh merge (`zeus33` at `d47877d4f`: #393 mended, `clokint` looks once whether a disk is at work). No conflict. checkall -b: ALL OK; only the kernels, the drivers of the disks and `sys/iobuf.h` changed. Against the full build of `zeus33` only the files of the network
  and those of this change differ; the stack test and 17 corpora hold, the case `user` of `sysgen` recorded again: `md.o` in its result has changed. The lists of the release written anew.
- 2026-12-30: the twelfth merge (`zeus33` at `8bf485009`: 310 to 319, the clock modules). Conflicts only in the recorded results of `sysgen` and the two lists of the release. `uts/inet/Makefile` of WEGA follows 3.3: the drivers of `dev/clock`
  in place of `timer.c`, `u.o` by `cas`. WEGA is built and a disk made of it for the real P8000 (owner: no checks, 430 begins early); its list is written anew. **Still to do:** build ZEUS (and write its list), `checkall -b`, the stack test and the corpora,
  record `sysgen` again (its result is that of 3.3 where both had changed), a boot in MAME. `host/PLZ` is at `d5e69425`.
- 2027-01-01: the thirteenth and last merge (`zeus33` at `6851f551f`: 320, 350, the released 3.3). Nine conflicts, in documents, lists and the makers of the tape and the disks: these are those of 3.3 (`manifest.csv`, `zeusfiles.py`), with the package net as the tenth package,
  file 18 of the tape, and a root of 8000 blocks. `checkall.sh -b` (z40): both systems built; what differs from the lists of the released 3.3 is of the network only, with the same modes, owners and links; the lists written anew. The stack test is ok on both systems (it lacked `sioerrt` of `siok.c`);
  17 corpora as recorded, `su` (the case of 3.3 with the PATH) and `sysgen` recorded again. The tape of ZEUS with the package net read back without a fault, two disks of ZEUS (one with net) checked by `zeusdiskcmp.py`. That also does what the twelfth merge had left open, but for MAME:
  the kernels of ZEUS have not run there since `clokint` was changed (#906).
- 2027-01-01: steps 3, 5 and 4. `adb` (`f7dc07b44`) finds the registers by `u_ap`, for both kernels. What keeps the interrupts on (#906, #759) is in all kernels (`d8e8e2552`); `md`, `smd` and `zd` of ZEUS look from the end of the queue too.
  The release is 4.0 (`b8798296d`; `uipc_syscall.c`, #909): `make -C host release` makes all 18 ZIPs (1 minute), net1 and net2 and the disks with the sources among them. `checkall.sh -b` (z40): all files as in the lists, written anew; the stack test and 17 corpora as recorded
  (`sysgen` and four cases of `pstat` recorded again: the version, tables of WEGA 84 bytes higher). In MAME, one after the other, WEGA and ZEUS, each with and without the network: multi-user, files copied side by side and compared, `fsck` without a fault, `ping` to lo0;
  `adb` on a core file and on a running program with a breakpoint, `$r` and `>r5`, nonsegmented and segmented, right on both kernels with the network. Not tried in MAME: 19200 baud with the new kernels.
  `:s` of `adb` on ZEUS stays at the breakpoint, in both MAMEs, with and without the network, and the same with the original 3.21 (`MAME_S8000`); on WEGA it goes on. What is known stands in `MAME_BUGS.md`, chapter 2.
  The disk zd: `zeus_install.py -d zd` installs ZEUS from the tape of 4.0 in MAME (605/4/24, model 21); it boots with the layout of 4.0 (free: / 2350, /usr 1435, /z 29171 blocks), copies equal, `fsck` without a fault.
- 2027-01-01: the full run (owner; `96b2c4190`, NAME=z40): ALL OK, 399 corpora, 16426 of 16426 cases as recorded, 15 minutes. With it `zeus40` is the green state the next change is held against (CHECK-14).
