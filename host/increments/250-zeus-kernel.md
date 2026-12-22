# 250 ZEUS 3.21: the kernel

## Status

open (after 240, or earlier when a package needs it). Planned 2026-12-22 (increment 200).

## Goal

The kernel of ZEUS 3.21 (`/zeus`, `usr/sys`: 35 files) and the ICP (`usr/sys/icp`, `etc/icpcntrl`, `etc/icpload`: 13 files)
byte-identical from `src/zeus/uts` (or `src/common/uts` for what both kernels share).

## Done when

- `/zeus` and the objects and libraries of `usr/sys` (conf, dev, fpe, h, sys, icp) exact against ZEUS 3.21; the WEGA kernel as before.
- ZEUS boots in MAME (the S8000; the Lua scripts of 270).

## Read first

- `200-zeus-321.md`; `src/wega/uts` (the WEGA kernel, how it was rebuilt); `tmp/zeus321_root/usr/sys`.

## Known

- ZEUS ships the kernel as objects and libraries (`usr/sys/conf/*.o` in icp and nicp variants, `usr/sys/dev/LIB2`, `ver.c`, `z.c`)
  with a few sources (`dev/udev1.c` ... `udev6.c`, `lpr.c`), as WEGA does for sysgen.

## Steps

1. [ ] What of the WEGA kernel ZEUS shares (`src/common`), what is ZEUS's own.
2. [ ] The objects, the libraries, `/zeus`; the ICP.

## Decisions

## Log

- 2026-12-22: planned.
