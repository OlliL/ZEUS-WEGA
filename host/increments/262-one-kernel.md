# 262 One source of `sys` for the kernels of ZEUS and WEGA

## Status

done (2026-12-26): the full run of 2026-12-26 (05:51, `885bfb7a0`) green. Planned 2026-12-24 (owner) as 290, taken out of 250; 262 since 2026-12-25 (owner).

## Goal

`sys` (the library LIB1) of the kernels of ZEUS and WEGA from one source; what belongs to the hardware stays per system (`dev`, `conf` with `mch.s`; ZEUS also `fpe`, `icp`).
ZEUS leads and stays byte-identical; the kernel of WEGA needs no byte identity.

## Done when

- One `sys` serves both kernels; `/zeus` and `usr/sys` are still exact against ZEUS 3.21.
- The WEGA kernel made from it boots in MAME (p8000_16; the machine `p8000` is the 8-bit board alone, with UDOS, and cannot run it), the corpora of WEGA pass.
- The kernel headers per system hold only what really differs by hardware.

## Read first

- `250-zeus-kernel.md` (the kernel of ZEUS in `src/zeus/uts`, what WEGA got added); `src/wega/uts/README.md`.

## Known

- Whole packages (the rule of 178): `sys` moves as one package, no file of it is kept twice because the WEGA version differs; WEGA's `dev` and `conf` are adapted to it.
- A real difference of the systems inside `sys` (the MMU of the P8000 against the S8000's, the floppy, `SHOWFD`) goes to `dev` or `conf` where it can; an `#ifdef WEGA/ZEUS` in `sys`
  only where it cannot.
- `sgtty.h` (SHOWFD of WEGA's floppy driver) common where the drivers allow it.

## Steps

1. [x] The differences of `src/zeus/uts/sys` and `src/wega/uts/sys`, file by file: newer in ZEUS, hardware, WEGA's own ("The differences" below; read from the sources, nothing built or tried).
2. [x] One `sys` at its common place, ZEUS byte-identical.
3. [x] WEGA's `dev` and `conf` on it; MAME, the corpora.

## The differences (step 1)

Read with `diff -bB`, the head comments left out. The kernel of WEGA is ZEUS of 08/83 to 10/83 (Rev 4.1, 4.2), the one of ZEUS 3.21 is of 06/84 to 10/84. **N** newer in ZEUS (WEGA can take it),
**H** hardware, **W** WEGA's own. Every file of ZEUS also includes `<sys/signal.h>` itself (NSIG no longer in `param.h`) and has its own SCCS line: not repeated below.

**Nothing but N, small** (17 files; none of them needs an `#ifdef`)

| File | What ZEUS changed |
|---|---|
| alloc.c, break.c, pipe.c, sys3.c, text.c | nothing but the include and the SCCS line |
| acct.c | the elapsed time from `lifetime`, not from `lbolt` (which goes back every second); with `u.u_ticks = lifetime` in sys1.c (fork) |
| fio.c | the last close of the root, pipe or swap device does not call the driver's close |
| iget.c | a local renamed (`dev` to `d`) |
| lock.c | other includes |
| malloc.c | new `mcf()`: the largest free block there would be if a piece were freed; used by `sched` (slp.c) |
| mkseg.c | `sestabur(size, segno, j, 0)`, WEGA has `j` twice |
| nami.c | `becopy` for `bcopy` (copy of an even address, `mch.s`) |
| sig.c | `psignal` locked against interrupts; ptrace single step remembers `TBIT` in `u.u_trace` |
| sys2.c, sysent.c, srdwr.c (new) | system calls 65 `sread` and 66 `swrite` with the count `f_smcnt` in `struct file` and `u.u_lastfp` |
| sys4.c | `setpgrp` gives the group a run queue of its own; `getsw` stands in subr.c (WEGA's here is ours, a stand-in of 3.21) |
| ureg.c | parentheses, an include |

**N, large**

| File | What ZEUS changed |
|---|---|
| slp.c, sys1.c | the scheduler: a run queue per process group (`run_q`, `<sys/sched.h>`, `p_rqh`, `p_rlink`), its share of the CPU in `rq_cpu`; `sched` swaps out what frees the largest block. sys1.c also: segment number of a text above 0x3f gives ETSN2BIG, the bss of a segmented program rounded, the floating point registers of a new program are 0 (WEGA: 1.0), `u_trace` cleared at the exit |
| rdwri.c | the same function, the FIFO taken out of the loop of the files; the read and write of a character device get `minor(dev)`, not `dev`: WEGA's drivers must be read for it (step 3) |
| debug.c | new commands `m p` and `m s` (modify port, modify special I/O port: read and write an I/O address); `m m` writes the low byte with `lobyte` (WEGA: the high byte twice) |

**N and H mixed** (the only files where a separation is work)

| File | N | H (ZEUS) | W |
|---|---|---|---|
| main.c | the run queues (`schedinit`), `binit` with five loops, the time of day from the super block | SCR switches name the boot device, `fppinit`, `eccinit`, HPCPU and cache in the start messages; root, swap and pipe device come from block 0 of the disk (`b0rd`) | the list of the file systems at the start (`md_sizes`), `gettime()` of the clock module |
| machdep.c | `backup()` also for the data MMU, warnings kept in `u_trace` | `clkstart` for CTC or CIO (HPCPU), `setscr` with the cache bit, `eccinit`, `chkecc` (they read and write the I/O addresses 0 and 1: on the P8000 not to be called, or proved harmless) | `clkstart` in event.s; `sendsig`, `sysiret`, `suword`, `fuword` with offset and segment as two arguments (ZEUS: one long) |
| subr.c | the overflow of `timeout` is seen before the table is written | `b0rd` (block 0: `<sys/block0.h>`), `getsw` | |
| trap.c | `clokint` in one piece with a guard against itself (`inclock`), run queues aged, `segvint` with `u_trace` | FPP interrupt, CIO interrupts (`ct1int`, `ct3int`, `cerrint`), single step by NMI (HPCPU), ECC error | NMI of the second CPU (`cpu2_pproc`), a parity error in user mode kills only the process (ZEUS: panic), `prtmmu`, other names of the entries (`evntentry`, `uniminstr`, `privinstr`) |
| prf.c | other texts of a panic | SCC and CIO of the HPCPU, zd, smd, ct in the list | fd, ud, koppel, cpu2 in the list, `prtmmu`; `prseg` for `pr_seg` |

timer.c is W: the clock module of the P8000 (`gettime`), it belongs to WEGA's `dev`.

**The headers** (`src/zeus/head/sys` against `src/wega/head/sys`)

| Header | Difference |
|---|---|
| file.h, proc.h, user.h | N, and the layout changes: `f_smcnt`; `p_rlink`, `p_rqh`; `u_trace`, `u_lastfp`, ETSN2BIG. ps, pstat and killall (`src/common/cmd`) read these: they are built per system today and must be built with the new header of WEGA together with the kernel |
| buf.h, conf.h, ioctl.h | N: `b_pblkno`, B_SEQ; `struct vd_size` (WEGA: with the unit, ZEUS: with a name); the MT, SMD and MD calls. W: SHOWFD |
| param.h | N: NOFILE 40 (WEGA 20), NCALL 100 (WEGA 20). NOFILE makes `struct user` larger and is used by pr, pstat, csh and lint |
| sysparm.h | values of the configuration (buffers, mounts, time zone, names): per system, stays |
| systm.h | N: `boot`; `icode` an int. H/W: the numbers of the interrupts (ZDINT, CTINT, SMDINT against FDINT, UDINT, KPINT) |
| tty.h | N: CHERROR. W: OVERRUN, FRERROR, the LP flag, T_XOUTPUT |
| mmu.h, state.h | H: WEGA's segments of the disk drivers; the bits of the FPP |
| only ZEUS | block0.h, cio.h, scc.h, sched.h, kcore.h, icp/ (sched.h is needed by the common `sys`) |
| only WEGA | koppel.h, sio.h, sioconst.h, z.out.h |

**What `sys` calls in `mch.s`, `event.s` and WEGA's do not have:** `becopy`, `Cbupcseg`, `Dbupcseg`, `Sbupcseg`, `pwwarn2`, `reti0`, `reti1`, `ffppsyscon`, `sfppsyscon`, `sinir`, `sinirb`, `sotir`, `sotirb` (debug.c); the variables `hpcpu`, `cache`, `fpp`, `numterms`, and `fpe`
(main.c panics when `fpp` and `fpe` are both 0: WEGA has the emulator, so `fpe` is 1 there; `hpcpu`, `cache`, `fpp` are 0 on the P8000: the code of the HPCPU, the FPP and the ECC memory is then only dead weight, no `#ifdef` needed). `suword`, `fuword`: WEGA's machdep.c passes offset and segment, ZEUS one long: the same registers, WEGA's `mch.s` stays as it is.

**What follows (the proposal before the decisions; where they differ, the decisions below hold)**

- 17 files go over as they are. slp.c, sys1.c, rdwri.c and debug.c too, with the headers file.h, proc.h, user.h, sched.h.
- machdep.c and trap.c can serve both when WEGA's `mch.s` and `event.s` get ZEUS's interface; the variables above are defined in WEGA's `conf`. Two spots remain for an `#ifdef`: the NMI of the second CPU, and the parity error.
- main.c: the boot device. `b0rd` needs a block 0 with the layout on the disk; WEGA has the table `md_sizes` in the kernel. An `#ifdef` here, or WEGA's `md` opened with a table that looks like block 0: the owner's choice.
- The start messages of WEGA (the file systems) and `gettime()`: `#ifdef WEGA`, or a function of `dev` called from there.
- The size: WEGA's kernel must keep its place (segment 0 text, the data below `u`); to be measured in step 2.
- What WEGA's drivers have to follow: `d_read` and `d_write` get the minor number; `struct vd_size`.

**Block 0** (looked up 2026-12-25 in the firmware sources of the repositories P8000 and S8000). It cannot be taken over as it is:

- P8000: MON16 3.1 (`p.boot.s`, DSK_BOOT) reads block 0 of drive 0, 512 bytes, to %8000 and jumps there: block 0 is the program `boot0.md`. Ours (`pb.image`) has 464 bytes, 48 are free;
  the layout of ZEUS (`struct b0_info`) needs 290 (34 and 16 entries of 16 bytes). Block 1 is the super block of the first file system (/usr, offset 0).
- S8000: the monitor (1.2 and 2.2, `p.disk.s`) looks up the file `boot` in the first file system itself (inode, directory, blocks) and does not use block 0; so ZEUS has it free for the layout.
- The WDC keeps the parameters of the drive and the table of bad tracks in the sector 0/0/1, outside the numbered blocks (block 0 is cylinder 1): not concerned.
- So WEGA keeps `md_sizes` in the kernel, written by its sysgen; `b0rd` and what main.c does with the boot device are ZEUS's only.

**The parity error** is one of the main memory: the memory board gives a nonmaskable interrupt when a word is read with a wrong parity; it has nothing to do with the disk. Its handler is in trap.c
because all interrupts of the CPU itself come in there, in ZEUS as in WEGA. It is hardware: each system keeps what it does (the P8000 kills the process with SIGBUS, and clears the error by a bit of the SCR).

**The start messages** differ in:

| ZEUS 3.21 | WEGA |
|---|---|
| `fpp = ` always; `hpcpu = `, `cache = ` with an HPCPU | - |
| `type of memory = ecc` or `parity` | - |
| `default boot device = smd`, `md` or `zd` | - |
| - | five lines: offset and size of `/usr`, swap, `/`, `/tmp`, `/z` |
| `System:%s` without a space behind the colon, also Node, Release, Version | with a space |

**Decisions** (owner; every difference is laid before him one by one, from 2026-12-25)

- NOFILE is 40 for WEGA too (2026-12-25).
- The start messages: WEGA keeps its own (the file systems) and gets none of ZEUS's lines; only the line System, Node, Release, Version becomes the same: that of ZEUS, without a space behind the colon, as ZEUS stays byte-identical (2026-12-25).
- No question, as the program does the same: alloc.c, break.c, pipe.c, sys3.c, text.c, iget.c, lock.c, ureg.c and `becopy` in nami.c are taken from ZEUS (WEGA's `mch.s` gets `becopy`).
- 1, acct.c and the fork in sys1.c: ZEUS leads, `u.u_ticks = lifetime`, `lifetime - u.u_ticks`. WEGA 3.1 records an elapsed time below one second always (issue #727); a line in the changelog when it is built (2026-12-25).
- 2, fio.c: ZEUS leads, the last close of the root, pipe or swap device does not call the driver. No effect on WEGA: its `md` has no close routine (2026-12-25).
- 3, mkseg.c: ZEUS leads, `sestabur` gets the segment number. WEGA 3.1 gives the index in the table: the 64th segment of a program of the old format is taken for the stack (a line in the changelog). The gap both have, the number of the stack is not refused: issue #728 (2026-12-25).
- 4, the scheduler (slp.c, `mcf()` in malloc.c, the parts of sys1.c, sys4.c `setpgrp`, trap.c, main.c `schedinit`; `sched.h`, `p_rlink` and `p_rqh` in `proc.h`): ZEUS leads, the run queue per process group and the
  choice of what is swapped out. With it the programs that read `struct proc` as ZEUS has them (ps, pstat, killall; `struct proc` 36 -> 44 bytes, `mklayout.py`), delivered together with the kernel.
  For the changelog: the CPU is shared between the groups (terminals), `nice` acts mostly within a group. To be shown in MAME under load and with swapping (2026-12-25).
- 5, sig.c: ZEUS leads. `psignal` locked against interrupts (needed by 4, whose queues do not look for a double entry; the panic "proc on q" of WEGA 3.1: issue #729, a line in the changelog); the single step kept in
  `u.u_trace` (acts only with trap.c and machdep.c, 13 and 16). `u_trace` makes `struct user` larger: adb and the readers of `user.h` are built again with it (2026-12-25).
- 6, `sread` (65) and `swrite` (66), srdwr.c, sys2.c, sysent.c, `f_smcnt` in `struct file`, `u_lastfp` in `struct user`: ZEUS leads, WEGA gets them (New Features). bio.c of WEGA's `dev` stays as it is for now: without the
  early release by B_SEQ the calls work, the processes overlap less (2026-12-25).
- 7, the rest of sys1.c: ZEUS leads. The memory of a segmented program rounded per segment (issue #730, a line in the changelog); code above segment 63 refused with ETSN2BIG (Changed Behaviour; its text is
  missing in the libc, issue #731, not fixed for now); the floating point registers of a new program 0 instead of 1.0 (the emulator starts with 1.0: 255) (2026-12-25).
- 8, rdwri.c: ZEUS leads, the driver gets `minor(dev)` in d_read and d_write. All drivers of WEGA read for it: none needs a change (md, mt, cpu2, mem, sio, usr1..6 take the minor, fd_disk and lp the low bits). A sentence in the
  changelog for drivers of one's own. In MAME: disk, floppy and terminals as raw devices (2026-12-25).
- 9, debug.c: ZEUS leads, the commands `m p` and `m s` (New Features) and the right low byte of `m m` (issue #732), with the macro `lobyte` of ZEUS's `param.h`, which also puts fsdb right on WEGA (issue #610). WEGA's `mch.s`
  gets `sinir`, `sinirb`, `sotir`, `sotirb` of ZEUS. In MAME: `m m` and `m p` (2026-12-25).
- 10, main.c: `binit` with the five loops of ZEUS, no `#ifdef`; the version of WEGA (`binit1`) comes back for both systems with 3.3 (issue #733, with its source). The time of day in `iinit`: WEGA asks the clock module first
  (`gettime()`) under `#ifdef WEGA`, else the super block as ZEUS (2026-12-25).
- 11, the boot device and the layout of the disk (main.c, subr.c): WEGA keeps `md_sizes` and its fixed root, swap and pipe device (block 0 is its boot program). The switches of the SCR and `b0rd` stand under `#ifdef ZEUS`; the order
  (the swap map after the disk is open) and the open of the swap and pipe device are ZEUS's for both. A fault of ZEUS found: `b0rd` hangs after a read error (issue #734) (2026-12-25).
- 12, timer.c: moves unchanged from `sys` (LIB1) to WEGA's `dev`. Its faults (unreadable digits taken as valid, a wait without end at second 59, midnight between date and time) stay until 3.3 (issue #735). In MAME: the start with the
  clock module (U130) (2026-12-25).
- 13, `backup()` of machdep.c: ZEUS leads (the program counter of the data MMU, the segment, the warning of the data MMU, USWARN; the faults of WEGA: issue #737). One `#ifdef WEGA`: the instruction in system mode is read as whole
  words (ZEUS's fault, issue #709; 3.3 takes WEGA's reading for both). `mch.s` of WEGA gets `Cbupcseg`, `Dbupcseg`, `Sbupcseg`, `pwwarn2`. In MAME: a growing stack, segmented and not (2026-12-25).
- 14, the rest of machdep.c: `clkstart`, `setscr`, `eccinit` and `chkecc` of ZEUS under `#ifdef ZEUS`; WEGA keeps its clock (event.s, vector 8) and the byte written to the SCR, and never touches the I/O addresses 0 and 1.
  `sendsig`, `sysiret` and `icode` as ZEUS, no `#ifdef`, no change of `mch.s`. In MAME: the start, a program with a signal routine (2026-12-25).
- 15, subr.c: `timeout()` as ZEUS with NCALL 100 (WEGA writes behind the full table: issue #738, Fixed Bugs). `getsw` of ZEUS takes the place of the stand-in in sys4.c, `c_switch` stays 0 under `#ifdef WEGA`. New for WEGA (owner):
  `getsw` tells whether the clock module and the card of the second CPU are there, as bits of `c_spare1` (0x01, 0x02; ZEUS sets the field to 0, the free bits beside `c_fpp` it leaves unset). Clock module: `inb(0xfef1) == 0xbf`;
  card: one byte of its RAM (0x700000) written, read and put back, once at the start. MAME has the clock module, not the card: that one needs a real machine (2026-12-25).
- 16, `clokint` and `segvint` of trap.c: ZEUS leads, no `#ifdef` in `clokint` (WEGA counts idle and kernel time the wrong way round: issue #739, Fixed Bugs); WEGA's event.s gets `reti0` (its `reti`) and an empty `reti1`, `cpu2clk` stays
  there behind `clokint`. `segvint`: the way of ZEUS, WEGA keeps its output (state and MMU, "User seg. violation" on the console) under `#ifdef WEGA`. In MAME: `timex` before and after (2026-12-25).
- 17, the hardware in trap.c and main.c: `fppeint`, `fppinit`, the check for FPP or emulator, `ct1int`, `ct3int`, `cerrint` under `#ifdef ZEUS`. `resctc` is common: the same CTC, channel and values, only the address differs, a constant
  of each `sys/param.h` (STEPCTC: ZEUS 0xffa7, WEGA 0xffaf; 0xffa7 is the control port of the disk's PIO on the P8000); `resstep` of WEGA's event.s goes. `nmint`: WEGA keeps its own under `#ifdef WEGA` (a memory error in user mode ends
  only the program, the second CPU) and gets the line "INTERRUPTED IN ..." of ZEUS for the NMI key. The names of ZEUS (`evntent`, `unimins`, `privins`: the same 7 characters, event.s stays). In MAME: the NMI key, single step with adb (2026-12-25).
- 18, prf.c and the texts of trap.c: ZEUS leads, also the texts of a panic (Changed Behaviour: the WEGA-Systemhandbuch 6.2 names the old ones); `pr_seg` with the right size. Under `#ifdef WEGA`: the bell (`\007`) of `panic` and
  `deverror`, the warning of `spurint`, `proc_disp` with its device names, `prtmmu`. A fault of ZEUS found: `proc_disp` leaves out the first segment (issue #741). In MAME: the NMI key (2026-12-25).
- 19, the headers: USIZE 12 and UBASE 0x3E00F400 for WEGA too (measured: `struct user` 1394 -> 1500 bytes, which would leave 1060 of 1166 bytes for the kernel stack; now 1572). WEGA's `mch.s` (USIZE, limit and comment of the
  segment 0x3E) and `u.s` (BASE, size) follow; adb, ps, pstat are built with it. The new fields and names `sys` needs as ZEUS (`f_smcnt`, `u_trace`, `u_lastfp`, ETSN2BIG, `sched.h`, `boot`, `icode`, SREAD, SWRITE, `ulong`). WEGA's
  `sys/param.h` includes `sys/signal.h` in place of its list (the same numbers; tried with cc and scc of WEGA). Per system: buffers, mounts, time zone, names, `struct vd_size`, the bits of the terminals, the ioctls of floppy, tape and
  disk, the interrupt numbers, `b_pblkno` and B_SEQ. In MAME: start, swapping, a core file read by adb (2026-12-25).

All differences of `sys` are decided (2026-12-25); what is built from them is step 2.

## Log

- 2026-12-24: planned.
- 2026-12-25: moved from 290 (the very end) to 262, before the release 270 (owner).
- 2026-12-25: step 1, the differences file by file.
- 2026-12-26: `sys` stands in `src/common/uts/sys` (made with VARIANT=zeus or wega, LIB1), with `mkar.sh` in `src/common/uts`; `src/wega/uts/sys` and `src/zeus/uts/sys` are gone. `timer.c` and the new `hwprobe.c`
  (the clock module and the card of the second CPU) in WEGA's `dev`. Common headers now: `file.h`, `proc.h`, `sched.h`, `state.h`, `user.h`.
  - Other than decision 17: STEPCTC is a macro in trap.c, not in `sys/param.h`, whose ZEUS version is a byte-identical original.
  - `conf/wpar30` (the `wpar.o` of WEGA 3.1, for byte identity only) is gone; the `wpar.o` installed is that of `conf`. It has the sizes of the structures of 3.21 and `run_q`.
  - The layouts for the emulator's machine (`mkmachine.py`): `kernel_layout.json` is WEGA 3.1; the kernel with `run_q` (WEGA 3.21) has the layout of ZEUS for every structure.
  - The kernel did not come past the check of `/usr` at first (raw disk I/O slept for ever): objects of `dev` were left from the old headers. Made from a clean tree it runs. After a change of a header: `make clean` in `src/wega/uts`.
  - `dev/sys.c` includes `sys/state.h`: without it cparse says "state undefined" (issue #754).
  - `checkall.sh -b`: LIB1 and `/zeus` identical; only `etc/ttyconfig` differed: its frames depend on the number of names in the headers, one more with `ulong`; <pwd.h> and <time.h> instead of <sgtty.h> and <utmp.h>: identical.
  - MAME (p8000_16), the kernel of that run: multi-user start with the clock module, deep stack and signals (cc, scc), 40 files, floating point, core file, breakpoint and single step with adb, NMI key, `m m` and `m p` of the kernel
    debugger, timex, ps and pstat, raw disk, terminal. Swapping: 24 processes of 40000 bytes end with right data; 88 s, the kernel of WEGA 3.1 547 s (one run each), up to 21 processes both the same.
    Raw floppy (`rfd196ds9`, read, written, read back; the block device read): only after a start from the start disk (180), after `X` the open fails, as in 3.1.
    Not tested: the card of the second CPU (needs a real machine).
  - The corpora of ps, pstat, killall, whodo, who, ff, kdb, fsdb, timex, ttyconfig, adb, sysgen, icheck, fsck, dcheck, ncheck, df, quot alone, shipped build: pass; marks for pstat, adb (the new structures and addresses, the registers 0) and fsdb (`lobyte`, #610).
- 2026-12-26: the first full run (`6530533b1` and before) failed in two corpora, neither by a program of ours: `uucico` (case `debug` of ZEUS: the corpus knew the rest of an old packet by its first character, which changes with the
  stack; repaired, 67 of 67 on both systems) and `sdiff` (case `interrupt` of WEGA: the original against itself was unstable once; 61 repeats alone, 53 of them under load, all the same: cause not found, nothing changed).
  The repeated run (`885bfb7a0`): ALL OK, ZEUS 1847 identical, 0 open, 0 failed. Issues #727, #729, #730, #732, #737, #738, #739 closed.
