# 308 ZEUS/WEGA 3.3: the manual pages stay packed

## Status

open; after 306.

## Goal

The manual pages stay packed on the disk, `man` unpacks them itself.

## Done when

- `man` reads packed and unpacked pages on both systems, its corpus holds; `new.install` unpacks none.
- The time of the first call is measured in MAME and told to the owner.

## Steps

1. [ ] The manual pages stay packed on the disk (owner 2026-12-25): `new.install` unpacks them no more, `man` unpacks a page itself before it formats it (`.z`, as `pcat` does). It saves about 1060 blocks in /usr
   (measured with 3.21; the partitions stay as they are). Measure how much longer the first call of a page takes (short, middle, long page; on the P8000 in MAME, not only in the emulator); later calls take the formatted page in
   `/tmp/man`. See who else reads `/usr/man`: makewhatis, whereis, the script `text`. ZEUS delivers its pages unpacked: the same `man` must read both.

## Decisions

- 2026-12-28 (owner): already fixed on the branch `zeus40`; the solution is taken over from there (not checked yet).
- 2026-12-28 (owner): an increment of its own, until then step 10 of 300.

## Log
