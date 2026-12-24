# 250 ZEUS 3.21: the kernel of ZEUS, in src/zeus/uts

## Status

open (after 240). Planned 2026-12-22 (increment 200). Changed 2026-12-24 (owner): the kernels of ZEUS and WEGA stay apart; bringing `sys` of both together is
[290](290-one-kernel.md), at the very end.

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
- WEGA's kernel is changed only for what does not work otherwise (as `getsw` was), each addition with its reason.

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

## Steps

1. [ ] `sys` (LIB1) in `src/zeus/uts/sys`, from WEGA's `sys` and the binary, byte-identical with ZEUS's LIB1.
2. [ ] The kernel headers of ZEUS: common where they are the same, else per system with the reason.
3. [ ] `dev`, `conf`, `fpe`, `icp` in `src/zeus/uts`; `/zeus` and `usr/sys` byte-identical; uname; `etc/icpcntrl`, `etc/icpload`, `etc/sysgen`, `usr/stand/boot`.
4. [ ] WEGA: what does not work without it is added to its kernel (the full `getsw`); then MAME and the corpora of WEGA.
5. [ ] The emulator: the system calls and ftime of ZEUS (as `sys` shows them); ZEUS in MAME as far as it goes.

## Decisions

- 2026-12-24 (owner), in place of the decision of 2026-12-22 (one kernel source, `sys` common): the kernels stay apart in this increment, only the headers are common, WEGA gets additions
  only where something does not work otherwise. Bringing `sys` together: 290, at the very end.

## Log

- 2026-12-22: planned; rewritten to one kernel source for both systems.
- 2026-12-24: changed to a kernel per system (owner); the common `sys` moved to 290.
