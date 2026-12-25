# 250 ZEUS 3.21: the kernel of ZEUS, in src/zeus/uts

## Status

done 2026-12-25. Planned 2026-12-22 (increment 200). Changed 2026-12-24 (owner): the kernels of ZEUS and WEGA stay apart; bringing `sys` of both together is
[262](262-one-kernel.md), before the release.

## Goal

The kernel of ZEUS 3.21 (`/zeus`, `usr/sys`: 35 files) and the ICP (`usr/sys/icp`, `etc/icpcntrl`, `etc/icpload`: 13 files) byte-identical, the whole of it from `src/zeus/uts`
(`sys`, `dev`, `conf`, `fpe`, `icp`, `h`). The kernel of WEGA (`src/wega/uts`) stays as it is and for itself; it gets additions only where something does not work without them.
Only the headers are common (`src/common/head/sys`).

## Done when

- `/zeus` and the objects and libraries of `usr/sys` (conf, dev, fpe, h, sys, icp) exact against ZEUS 3.21.
- The kernel headers: common in `src/common/head/sys` where they are the same; what differs stays in `src/zeus/head/sys` and `src/wega/head/sys`, with its reason.
- The WEGA kernel is built as before with these headers; when they or an addition changed it: it boots in MAME, the corpora of WEGA pass.
- `usr/stand/boot` exact (package standalone, from 240; owner 2026-12-24).
- ZEUS boots in MAME (the S8000; the Lua scripts of 270), or as far as MAME's S8000 goes.

## Rules

- Nothing moves from `src/wega/uts` to another place, there is no `src/common/uts`; the source of WEGA is the start for that of ZEUS (SRC-1), copied to `src/zeus/uts`.
- The sources of ZEUS are kept so that their diff against `src/wega/uts` is as small as possible (owner 2026-12-24): the file of WEGA with its comments and forms, changed only where the
  bytes of ZEUS ask for it; byte identity with ZEUS goes first. Of two forms that give the bytes, the one nearer to WEGA.
- WEGA's kernel is not changed (owner 2026-12-24), unless it must be: e.g. for a system call that a new program needs (as `getsw` was); each addition with its reason.

## Read first

- `200-zeus-321.md`; `src/wega/uts/README.md` (the WEGA kernel, how it was rebuilt); `tmp/zeus321_root/usr/sys`.

## Known

- ZEUS ships the kernel as objects and libraries (`usr/sys/sys/LIB1`, `usr/sys/dev/LIB2` and driver objects, `usr/sys/conf/*.o` in
  icp and nicp variants, `mch.o`, `fpe/fpe.o`, `ver.c`, `z.c`, `h/sysparm.h`) with a few sources (`dev/udev1.c` ... `udev6.c`,
  `lpr.c`), as WEGA does for sysgen; the ICP drivers in `usr/sys/icp/zpd` (acu, apt, bs3, bsc, ilp, itty, oly, sna, icp.o, ...).
- `etc/sysgen` (from 230; owner 2026-12-24): in ZEUS a C program (sysgen.c 4.16, 08/20/84, no source found in tmp/sys3, tmp/plexus, tmp/sysv), in WEGA a script
  (`src/wega/cmd/sysgen.sh`); it links the objects of the kernel and of the ICP.
- WEGA's kernel (`src/wega/uts`): `sys` (LIB1, 29 files), `dev` (LIB2 and drivers), `conf`, `h`.
- The kernel headers of both systems (`src/wega/head/sys`, `src/zeus/head/sys`, increment 210): buf.h, conf.h, file.h, ioctl.h,
  mmu.h, param.h, proc.h, state.h, sysparm.h, systm.h, tty.h, user.h differ in content; `sgtty.h` (SHOWFD of WEGA's floppy driver) belongs to the kernel interface too (termio.h is common, 210).
- uname (207): the emulator answers with the utsname of the WEGA kernel; the kernel /zeus holds "SYS 8000", "ZEUS", "SYS III",
  "3.21" at 10 bytes from each other: what ZEUS's uname gives is known only with its source (here) or a run on the machine.
- The emulator speaks the system calls of the WEGA kernel; ZEUS's new ones (64 ulimit, 67 syscon, ftime's zone) as `sys` shows them.
- `getsw` (67, `syscon` of libc; called by /etc/model and /etc/wbz): WEGA has a provisional one in `sys4.c` (2026-12-23, owner): 16 bytes as ZEUS's:
  the word read from port FFC1 (switches of the CPU board; WEGA 0: there it is the SCR), `kclicks` and `umemory` in bytes (longs), `numterm`
  (byte), flags (0x80 hpcpu, 0x40 cache, 0x20 eccmem, 0x10 fpp; WEGA 0), a long 0. The full one is made from ZEUS's here (step 4).
  A new system call also needs MAXSCID (param.h) and, for an address argument, its case in both switches of `scfunc` (machdep.c): without them EINVAL.
  Tested in MAME (2026-12-23, disk 1 of the release with the new /wega): boottest.py 12 of 12; ulimit and syscon, non-segmented and segmented,
  give what the kernel prints at its start (172288, 876288, 8).
- `ulimit` (64): the function of both kernels is the same; neither sets the 5000 blocks of ulimit(2) at the start nor checks a write (#637).
- WEGA's LIB1, LIB2 and BOOTLIB are made by `ar` (no fixed member headers since 2026-12-23).

### Measured on LIB1 (2026-12-24)

- 27 modules (WEGA: 27; `timer.o` is gone, `srdwr.o` is new: sread, swrite, the system calls 65 and 66). The dates of the members: 06/15/84 (most, in one run) to 10/16/84 (sig).
- Compiler: `sccvl` (scparse and scodgen of vl, the shipped spopt); sccvz differs in the code of nami, iget, sys3, fio; sccvk fits fewer.
- The functions dvi, evi, rvi, in, inb, out, outb are put in line on the assembler text (`src/zeus/uts/sys/inline.sed`): dvi `ldctl r2,fcw; di vi`, evi `ldctl r2,fcw; ei vi`, rvi `ldctl fcw,r7`.
- NSIG is in `<sys/signal.h>`, which each module that needs `<sys/user.h>` includes itself. The undefined symbols of a module name the headers with externals it includes, in their order.
- Unused words of a frame are those of OLD_D1S (`old/OLDCC_REGSLOTS.md`): they depend on the headers without externals too (ureg: `<sys/stat.h>` gives the 6 bytes of ldsdr), not on spare locals.
- The run queue: `run_q`, an array of `struct rq` (`<sys/sched.h>`), one entry per process group (sleep, setrq, runable, swtch of slp.c, setpgrp of sys4.c), in place of `runq` of WEGA.
- otirb and sotirb are in line too (clkstart of machdep, the port commands of debug); sinir, sinirb and sotir are called.
- trap, the profile count in clokint and evntret: `((unsigned char)u.u_pr_segno[i] | 0) == seg` gives the scratch register of ZEUS (r3); an odd form, some 50 plainer ones do not. slp, swtch: `rq` as
  the condition of the loop, not `rq != NULL` (rr2 is free behind it).
- The frame words were found by scparse alone (0.4 s a run: `scparse -E q < q.p` writes `q.I`, the number behind `[` is the frame in bits) over K dummy declarations behind the headers; K names the
  number of entries that are missing (period about 37), then the header set with that sum. The entries a header makes: param 21, systm 67, user 86, proc 36, sysinfo 31, buf 26, inode 25, filsys 18, acct 17,
  ttold 13, stat 12, ino 10, text 8, file 8, termio 7, state 6, mount 6, callo 5, map 5, times 5, timeb 5, sched 5, mmu 4, fblk 3.
  sys4: without file.h; lock: times.h for callo.h, without ino.h; sys2: ino.h and stat.h more; subr: in getsw the structure is declared before the register pointer. More than one set fits (sys2: text.h
  and filsys.h; lock: timeb.h): which one ZEUS had is not known.
- The names of locals and parameters count too: a freed entry goes back along the hash chains, so a name in a function in front decides which entry gets a used block. iget: `d` for `dev` in itrunc (the
  headers stay as in WEGA). sig: `i` for `s` in psignal, `s` for `i` in grow. slp: `x` for `i` in wakeup, `a` for `size` in sched, with stat.h, lockblk.h, acct.h more. Many other names fit as well: which
  ones ZEUS had is not known.
- sys1, exit: an unused `struct rq *rqp` (a guess); no name, header or order gives its 4 bytes. More than about 21 declarations overflow the symbol table of scparse in sys1: check that every function is
  still there when frames are compared.
- What ZEUS's kernel does wrong: issues #709 (backup), #710 (fppeint), #711 (proc_disp).
- srdwr needed OLD_D24 narrowed to vc (owner 2026-12-24; `old/OLDCC_LOG.md`): the mask of the frame address in a structure copy.

## Steps

1. [x] `sys` (LIB1) in `src/zeus/uts/sys`, from WEGA's `sys` and the binary, byte-identical with ZEUS's LIB1.
2. [x] The kernel headers of ZEUS: common where they are the same, else per system with the reason.
3. [x] `dev`, `conf`, `fpe`, `icp` in `src/zeus/uts`; `/zeus` and `usr/sys` byte-identical; uname; `etc/icpcntrl`, `etc/icpload`, `etc/sysgen`, `usr/stand/boot`.
4. [x] WEGA: what does not work without it is added to its kernel (the full `getsw`); then MAME and the corpora of WEGA.
5. [x] The emulator: the system calls and ftime of ZEUS (as `sys` shows them); ZEUS in MAME as far as it goes.

## Decisions

- 2026-12-24 (owner), in place of the decision of 2026-12-22 (one kernel source, `sys` common): the kernels stay apart in this increment, only the headers are common, WEGA gets additions
  only where something does not work otherwise. Bringing `sys` together: 262.

## Log

- 2026-12-22: planned; rewritten to one kernel source for both systems.
- 2026-12-24: changed to a kernel per system (owner); the common `sys` moved to 262.
- 2026-12-24: step 1 begun: 12 of 27 modules of LIB1 byte-identical (`src/zeus/uts/sys`), 7 more differ in frames or one instruction.
- 2026-12-24: machdep, debug, prf, main and rdwri byte-identical (18 of 27 with srdwr, which waits for the narrowed OLD_D24); trap and sys1 written: every module has its source now.
- 2026-12-24: subr, sys2, sys4 and lock byte-identical (22 of 27 with srdwr); open: trap, slp, sys1, sig, iget.
- 2026-12-24: these five too: all 27 modules of LIB1 byte-identical (srdwr with the narrowed OLD_D24). The archive too: `arhdr.s` and
  `../mkar.sh` (no Library.SC in LIB1), `make install` of src/zeus/uts gives usr/sys/sys/LIB1 byte-identical; out of OPEN_ZEUS after the running checkall (CHECK-9).
- 2026-12-24, step 2 begun (`src/zeus/uts/dev`, `icp`): 14 of the 16 members of LIB2 byte-identical (cio, mem, sys, tty, tt0, clist, partab, udev1 .. udev6, ctdump), lpr and all 16 dummies `*.d.o`.
  sccvl; tty by sccvk (TCXONC, OLD_D29); the objects of icp without inline.sed (evi is called). tt0 has a short way in ttin for the usual modes of a terminal, which WEGA does not have. cio and ctdump
  are written from the listing. Open: bio (written; every instruction equal but the frame of physxfer: in ZEUS the register `seg` has an unused word in front of `cseg`, ours has two in front of `addr` instead, or none with `<sys/block0.h>` and `<sys/tty.h>`; names, headers and the order of the declarations tried), sio.
- Frames: the variables of an inner block (a `char` in physxfer) free their place only at the next `{`: braces around a single statement can decide where a temporary lies.
- 2026-12-24: sio written from the listing (Rev 4.18; the frame of WEGA's `siok.c`, the idioms `unit` and `sccflg` of `prf.c`): `src/zeus/uts/dev/sio.c`, 23 of 2463 instructions differ, the data and symbols are equal;
  not in the Makefile yet. sccvl (vw, vz 2 worse, v1, v1c, vk, vc much worse). What solved most: the ten tables of the register numbers and values are one array (S-REG-ARRAY); `!(x & C)` against
  `(x & C) == 0`; the order of the register variables. Open: (a) sioparam, scratch registers at three places: the stop bits (ZEUS sccflg in r3, ours r4), the second test of sioset (rr2, ours rr4), the last
  `tab[wr5] &=` (r4, ours r3); 13 forms tried (ternary, nested, `!= 0`, order, constant); (b) an unused frame word in sioctcinit, putchar and mdmchk: it hangs on the names of the locals in front
  (names searched: 1 of 9 functions left at best), to be done after (a). The names of the locals are guessed.
- 2026-12-24: the drivers zd (Rev 4.7), smd (Rev 4.13) and ct (Rev 4.13) written from the listing and byte-identical (sccvl): `src/zeus/uts/dev/zd.c`, `smd.c`, `ct.c`. zd and smd have the same frame (vd_NAME, NAMElayout, the queue in an
  iobuf, a direction flag for the queue); it is the pattern for md. Unused locals are marked in the source; the names of the static variables and of the locals are guessed. All drivers of `usr/sys/dev` are done.
- 2026-12-25: icp (Rev 4.4) written, byte-identical (sccvl, no function in line), `src/zeus/uts/icp/icp.c`; issues #716, #717. Two extern names that are not used stand in it only for the frames of
  icp_isdead and icpflush (the stale entries of the symbol table of cparse, `OLD_D1S`).
- 2026-12-25: bio of LIB2 byte-identical: two headers more (filsys.h, iobuf.h; block0.h with stat.h gives the same bytes, so which two is a guess), an unused local in physxfer, and bdwrite calls bwrite,
  not bawrite (the comparison by instructions had masked the target of the `calr`: only `cmp` counts).
- 2026-12-25: sio byte-identical and with it LIB2 (16 members). The last places in sioparam were remembered symbols of codgen (getreg takes a register again that still holds the same symbol): the
  tables of the write registers are ten arrays of their own, not one table, and their value is or-ed with 0 where it is an index (`tab[wr1[sccflg] | 0]`; what stood there is not known), which
  makes the index register free again.
- 2026-12-25: `checkall -b` over dev, icp, LIB2 and the change of fse: ALL OK. `src/zeus/uts/conf`: conf1.o, conf2.icp.o, conf2.nicp.o (sccvl; -DICP: 16 SIO channels, else 24), event.icp.o, event.nicp.o
  (cas, one source; with an ICP the vectors A0 to DF are its interrupts), z.c, ver.c+ and h/sysparm.h identical; issue #718. mch.o too (cas, from the listing). `src/zeus/uts/fpe`: fpe.o too (two modules of `as`, linked with sld -r).
  With that every object the sysgen of ZEUS links is there. **/zeus (and its link zeus2_3.21) byte-identical** from our objects: `src/zeus/uts/Makefile`, the link command and order of sysgen;
  ver.c with the time of the original. Next: etc/sysgen, etc/icpcntrl, etc/icpload, the boot programs, `compare/utszeus/findings.json`.
- 2026-12-24: md written, byte-identical (sccvl). In mdstrategy `bp->b_flags != B_ERROR;` (|= is meant): issue #714. mt (Rev 4.10) written, byte-identical; its two slips: issue #715.
- 2026-12-25: `checkall -b` over conf, fpe and /zeus: ALL OK. etc/sysgen (`src/zeus/cmd/sysgen.c`, ccvq) and etc/icpload (`src/zeus/cmd/icp`, ccvq) written from the binaries, byte-identical; corpora sysgenzeus,
  icpload; issues #719, #720. etc/icpcntrl (ccv1, 07/83) is written and byte-identical when libc-v9 also has strtok, strpbrk, strspn (the sources of libc, ccv1) behind strrchr: the owner agreed on 2026-12-25: libc-v9 has them, icpcntrl is out of OPEN_ZEUS.
  Next: the boot program (usr/boot = usr/stand/boot: M.s, event.s, boot.c, trap.c and the drivers, 08/84), `compare/utszeus/findings.json`. The lists `.contents` (also those of usr/sys) are of 270.
- 2026-12-25: `compare/utszeus/findings.json` (from the sources). The boot program (usr/boot = usr/stand/boot, one file; E707, ccvq,
  no symbols, no library) is byte-identical: `src/zeus/uts/boot`, 17 modules (M.s, event.s, fpp.s with cas); issue #721; `compare/bootzeus` (no corpus: it runs without a system).
- 2026-12-25: `checkall -b` over the boot program, libc-v9 and icpcntrl: ALL OK (1281 identical with ZEUS 3.21, 741 open). ZEUS 3.21 boots on the S8000 of MAME to the login and halts
  (`host/mame/zeus_boot.py`, `host/mame/README.md`), with a kernel made by sysgen (model 31 Plus) and the boot program whose sum is ours; our /zeus and /usr/boot are byte-identical with the originals, a boot of them
  would prove nothing more. The headers and the kernel of WEGA are unchanged since their test in MAME (2026-12-23). Tables renewed (END-2). Next: the full run (END-3).
- 2026-12-25: the full run (`fbd496bd`): 1281 identical with ZEUS 3.21, 0 failed; the corpora ALL but three cases, none of them a fault of the programs: crash `shell` and csh `exec-types` (the original itself
  stood still for its time limit, 0.0 s of time used), dqueuer `timed-out` on WEGA (asked for the state before the daemon had printed; the case waits for it now). Repeated alone all three pass. The next
  full run has to confirm it.
- 2026-12-25: the second full run (end253): 1830 identical with ZEUS 3.21, 192 open, 0 failed; the three cases above pass. It failed only in man, apropos and whatis on WEGA, whose results follow the new pages
  of 253: marked, and the three corpora pass alone. Not run in full again after that. **Closed.**
