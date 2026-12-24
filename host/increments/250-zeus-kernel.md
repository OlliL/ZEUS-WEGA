# 250 ZEUS 3.21: the kernel, one source for both systems

## Status

open (after 240, or earlier when a package needs it). Planned 2026-12-22 (increment 200); rewritten 2026-12-22 (owner): one kernel
for both systems instead of a comparison file by file.

## Goal

The kernel of ZEUS 3.21 (`/zeus`, `usr/sys`: 35 files) and the ICP (`usr/sys/icp`, `etc/icpcntrl`, `etc/icpload`: 13 files)
byte-identical, from one source of both systems: what is not bound to the machine (`uts/sys`, the library LIB1, and the kernel
headers) is ZEUS's and lies in `src/common`; only what belongs to the hardware stays per system: `dev` and `conf` (with `mch.s`,
the start, the configuration) of the P8000 in `src/wega/uts`, of the System 8000 (with `fpe`, `icp`) in `src/zeus/uts`. ZEUS leads;
the WEGA kernel needs no byte identity: it is built from the common `sys` and its own `dev` and `conf`.

## Done when

- `/zeus` and the objects and libraries of `usr/sys` (conf, dev, fpe, h, sys, icp) exact against ZEUS 3.21.
- `src/common/uts/sys` and the kernel headers in `src/common/head/sys` serve both kernels; `src/wega/head/sys` and `src/zeus/head/sys`
  hold only what really differs by hardware (each with its reason in the Makefile's head comment).
- The WEGA kernel from the common `sys`: WEGA boots in MAME (p8000, p8000_16), the corpora of WEGA pass.
- `usr/stand/boot` exact (package standalone, from 240; owner 2026-12-24).
- ZEUS boots in MAME (the S8000; the Lua scripts of 270), or as far as MAME's S8000 goes.

## Rules

- Whole packages move (the rule of 178): `uts/sys` as one package to `src/common/uts/sys`; `dev` and `conf` stay per system. Not
  file by file: a file of `sys` is not kept twice because the WEGA version differs; WEGA's `dev` and `conf` are adapted to the
  common `sys` and its headers instead.
- A difference of the systems inside `sys` that is real (the MMU of the P8000 against the S8000's, the floppy, `SHOWFD`) goes to `dev`
  or `conf` where it can; an `#ifdef WEGA/ZEUS` in `sys` only where it cannot, and only for content.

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
  (byte), flags (0x80 hpcpu, 0x40 cache, 0x20 eccmem, 0x10 fpp; WEGA 0), a long 0. The full one is made from ZEUS's here (step 1).
  A new system call also needs MAXSCID (param.h) and, for an address argument, its case in both switches of `scfunc` (machdep.c): without them EINVAL.
  Tested in MAME (2026-12-23, disk 1 of the release with the new /wega): boottest.py 12 of 12; ulimit and syscon, non-segmented and segmented,
  give what the kernel prints at its start (172288, 876288, 8).
- `ulimit` (64): the function of both kernels is the same; neither sets the 5000 blocks of ulimit(2) at the start nor checks a write (#637).
- WEGA's LIB1, LIB2 and BOOTLIB are made by `ar` (no fixed member headers since 2026-12-23).

## Steps

1. [ ] `sys` (LIB1) of ZEUS from WEGA's `sys` and the binary, in `src/common/uts/sys`, byte-identical with ZEUS's LIB1.
2. [ ] The kernel headers of ZEUS to `src/common/head/sys` (and `src/common/uts/h`); what stays per system, with its reason.
3. [ ] `dev`, `conf`, `fpe`, `icp` of ZEUS in `src/zeus/uts`; `/zeus` and `usr/sys` byte-identical; uname.
4. [ ] WEGA's `dev` and `conf` on the common `sys` and headers; the WEGA kernel boots in MAME, the corpora of WEGA pass; sgtty.h common
   where the drivers allow it.
5. [ ] The emulator: the system calls and ftime of ZEUS (as `sys` shows them); ZEUS in MAME as far as it goes.

## Decisions

- 2026-12-22 (owner): one kernel source for both systems, whole packages: `sys` common (ZEUS's), `dev`/`conf` per system; no
  comparison file by file.

## Log

- 2026-12-22: planned; rewritten to one kernel source for both systems.
