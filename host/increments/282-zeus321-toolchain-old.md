# 282 The tool chain of ZEUS 3.21 as an old version (vx)

## Status

open (after 280). Planned 2026-12-26 (owner).

## Goal

As 205 for WEGA 3.1: the compiler, assembler, loaders and libc of ZEUS 3.21 become the version **vx** of `old/`, complete, before the update changes them in `src/`. What `src/common`, `src/zeus` and `old/` take from the system today they take from vx.

## Done when

- `ccvx`, `sccvx` with cpp, cparse, codgen, popt, cas, ld, sld in `/lib/vx`, each byte-identical with ZEUS 3.21; `libc-v26.a`, `slibc-v16.a` byte-identical with its `/lib/libc.a`, `/lib/slibc.a`.
- No Makefile of `src/common`, `src/zeus` and `old/` depends on a tool or libc of the system that the update changes.
- Every file is still byte-identical with ZEUS 3.21 **without** the update, proven by `checkall.sh -b` (no corpora, owner 2026-12-26).

## Read first

- `205-wega31-toolchain-old.md`; `old/OLDCC.md` sections 1 and 2; `old/cc/README.md`; `old/cc/cc.c`; HOWTO_reconstruct.md, chapters 4 and 6.

## Known

- 2026-12-26: no driver of `old/cc/cc.c` takes a pass of the system: what a version has not of its own comes from `/lib/vw` (cas of v0, v0a, v0z, v0p, vc: `/lib/old`). Of the system: `crt0.o`, `mcrt0.o`, `scrt0.o`, `smcrt0.o`, `clist`.
- ccvz, sccvz are only near to 3.21: the passes of WEGA 3.1 with a cparse and scodgen of that time.
- No Makefile of `src/common` and `src/zeus` defines `cc` or `scc` as its compiler. `cas`, `ld`, `sld` of the system: `src/zeus/cmd/BOOT0`, `src/zeus/cmd/standalone`, `src/zeus/uts` and its `boot`, `conf`, `dev`, `fpe`.
- `old/` itself (stage 1: the drivers and old passes) is built by the system's cc, cas, ld, sld.
- The libc of the system is linked by about 80 programs of `src/common` and `src/zeus`. The update changes only `crypt.o` in it: login, passwd, su, newgrp, gpasswd, makekey use it.
- `libc-v22.a` (`old/lib/oldlibc84`) is made from the libc of the system.

## Steps

1. [ ] What 3.21 has other than vw (cc, cpp, cparse, codgen, popt, cas, ld, sld in `src/common/cmd`) as switches of `OLD_VX` in `old/`, the other versions unchanged (CC-7, CC-9); `ccvx`, `sccvx`, `casvx`, `ldvx`, `sldvx`; `cmp` with ZEUS 3.21.
2. [ ] The libc of 3.21 into `old/lib`: `libc-v26.a`, `slibc-v16.a`; `libc-v22.a` from it. `cmp`.
3. [ ] The headers: whether the update needs others than 3.21 (none is on the tape).
4. [ ] The Makefiles of `src/common` and `src/zeus` to vx where they take `cas`, `ld`, `sld` or the libc of the system.
5. [ ] Stage 1 of `old/`: which tools build it when the system's change; measured, then with the owner.
6. [ ] `checkall.sh -b` with `NAME=update` against ZEUS 3.21 without the update; `old/OLDCC.md`, `old/cc/README.md`, `host/KNOWLEDGE.md`.

## Decisions

- 2026-12-26 (owner): the names vx, `libc-v26`, `slibc-v16`.
- 2026-12-26 (owner): popt and spopt go to `old/` too, although the update has the same: no special ways.
- 2026-12-26 (owner): the check is `checkall.sh -b` only, never with the corpora.
- 2026-12-26: gopt from `/lib/vw`, as all old versions take it (ZEUS 3.21 differs only in strings).
- 2026-12-26 (owner): switches, as everything in `old/`: vx is a version of `old/cc`, `old/cas`, `old/ld`, `old/sld`, no copy of the sources beside them.

## Not part of it

- Any source of the update. `src/wega`: it is always built with the tools of the system (SRC-9).

## Log

- 2026-12-26: planned (280 divided, owner).
