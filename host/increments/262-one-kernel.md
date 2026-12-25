# 262 One source of `sys` for the kernels of ZEUS and WEGA

## Status

open (after 255, before the release 270). Planned 2026-12-24 (owner) as 290, taken out of 250; 262 since 2026-12-25 (owner).

## Goal

`sys` (the library LIB1) of the kernels of ZEUS and WEGA from one source; what belongs to the hardware stays per system (`dev`, `conf` with `mch.s`; ZEUS also `fpe`, `icp`).
ZEUS leads and stays byte-identical; the kernel of WEGA needs no byte identity.

## Done when

- One `sys` serves both kernels; `/zeus` and `usr/sys` are still exact against ZEUS 3.21.
- The WEGA kernel made from it boots in MAME (p8000, p8000_16), the corpora of WEGA pass.
- The kernel headers per system hold only what really differs by hardware.

## Read first

- `250-zeus-kernel.md` (the kernel of ZEUS in `src/zeus/uts`, what WEGA got added); `src/wega/uts/README.md`.

## Known

- Whole packages (the rule of 178): `sys` moves as one package, no file of it is kept twice because the WEGA version differs; WEGA's `dev` and `conf` are adapted to it.
- A real difference of the systems inside `sys` (the MMU of the P8000 against the S8000's, the floppy, `SHOWFD`) goes to `dev` or `conf` where it can; an `#ifdef WEGA/ZEUS` in `sys`
  only where it cannot.
- `sgtty.h` (SHOWFD of WEGA's floppy driver) common where the drivers allow it.

## Steps

1. [ ] The differences of `src/zeus/uts/sys` and `src/wega/uts/sys`, file by file: newer in ZEUS, hardware, WEGA's own.
2. [ ] One `sys` at its common place, ZEUS byte-identical.
3. [ ] WEGA's `dev` and `conf` on it; MAME, the corpora.

## Log

- 2026-12-24: planned.
- 2026-12-25: moved from 290 (the very end) to 262, before the release 270 (owner).
