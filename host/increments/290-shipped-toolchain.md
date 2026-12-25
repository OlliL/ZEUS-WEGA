# 290 ZEUS/WEGA 3.3: everything with the shipped compiler, libraries and headers

## Status

open (after 280). Planned 2026-12-25 (owner). With this the work on ZEUS/WEGA 3.3 begins; 300 and 310 follow.

## Background (owner 2026-12-25)

Until 3.21 every program is built with the compiler, the libc and the headers of its time (`old/`), because the proof was the byte identity with the original. For 3.3 that ends: everything is built only
with what the system itself ships: its compiler, its libraries, its headers. So the system can build itself, and `old/` is not needed any more (300).

## Goal

The only build of `src/` is the one of `make shipped` today. All bugs that come up only because of that are fixed.

## Done when

- `make` in `src/` uses no tool, library or header of `old/`, on both systems; `make install` takes the shipped build.
- Every bug that appears only with the shipped compilers is fixed (the second reason of SRC-7: a variable not set, another layout), in the source without `#ifdef SHIPPED`, its issue closed (ISS-3), its line in the changelog.
- All corpora pass on both systems; both boot in MAME and build themselves there.

## Steps

1. [ ] The list: what still builds with `old/` (compiler, libc, crt0, headers such as `old/head/oldv7`), and every `#ifdef SHIPPED` with its reason.
2. [ ] The proof that replaces `cmp`: the corpora against the originals; which program has none or a thin one (`255-emulator-and-corpora.md`).
3. [ ] The Makefiles to the shipped tools, the fixes under SHIPPED made the only text, package by package.
4. [ ] The programs written in odd forms only for an old compiler (S-ODD-FORM): which are written plainly again (owner decides).
5. [ ] HOWTO_reconstruct.md for 3.3: GEN-1, GEN-3, SRC-5, SRC-7 to SRC-9, SRC-12, SRC-13, CHECK-1, CHECK-2 speak of byte identity and of the old compilers.

## Log

- 2026-12-25: planned.
