# 300 ZEUS/WEGA 3.3: the old compilers go

## Status

open (after 290). Planned 2026-12-25 (owner).

## Goal

`old/` is deleted: every old compiler (`ccvN`, `sccvN`, vw, their passes and switches), every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...) and every header directory of `old/head`. 3.21 stays
buildable from its tag `v3.21`.

## Done when

- Nothing in `src/`, `host/` and the Makefiles names `old/`, `OLDROOT` or an old version; checkall without them is green.
- The `#ifdef OLD_*` are out of the passes of the shipped compiler; they stay byte-identical with those before.

## Steps

1. [ ] Who still uses `old/` (after 290: nobody): Makefiles, `host/tools` (oldroot.sh, wbin.sh, checkall.sh), `host/recon` (oldcc.sh, matrix, libc.py).
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them (`old/OLDCC_LOG.md`, 2026-12-23).
2. [ ] The deletion: `old/`, the tools that serve only it, `make oldroot`, the targets of checkall.
3. [ ] The documents: `old/OLDCC.md` and its log go with it (they stay in the history, tag `v3.21`); chapter 6 of HOWTO_reconstruct.md, `CLAUDE.md`, `host/KNOWLEDGE.md`.

## Log

- 2026-12-22 (owner, from 270): old versions without users are deleted. 2026-12-25 (owner): all of them, as an increment of 3.3.
