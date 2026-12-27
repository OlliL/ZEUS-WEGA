# 288 ZEUS 3.21 UPDATE: SCCS, the backends, -me

## Status

active since 2026-12-27. Planned 2026-12-26 (owner).

## Goal

get, delta, prs, val, `lp_nf`, `text_nf` and the 12 macro files of `/usr/lib/me`.

## Done when

- Every file byte-identical with the tape, the corpora of the programs green.

## Read first

- `280-zeus-update.md`, Known; HOWTO_reconstruct.md, chapters 3, 4 and 7.

## Known

- The files of SCCS, `lp_nf` and `text_nf` carry their symbols.
- `lp`, `lp_ban` and `text` stay those of 3.21 (`backend.c` 2.10), `lp_nf` and `text_nf` are of 2.8: two revisions of one source.
- `/usr/lib/me/revisions` (WEGA) is not on the tape.

## Steps

1. [ ] get, prs, val, delta: compiler and libc measured, their Makefile.
2. [ ] `backend.c` 2.8 for `lp_nf`, `text_nf`; the issue for `lp_nf`.
3. [x] `-me` for ZEUS too (`src/common/cmd/me/Makefile`), without `revisions`.
4. [ ] `CHANGELOG.md`.

## Decisions

- WEGA gets them with `src/common` (280); what goes to `src/zeus` instead: the owner decides about WEGA.

## Not part of it

- The kernel: 290.

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-27: `-me`: the 12 files of ZEUS are those of WEGA byte for byte, installed for both.
- 2026-12-27: measured, trial builds with `cmp`: get, delta, prs, val are ccvw, `comobj.a` with `rdmod.c` 5.5 (its own what string, help numbers co25, co26), `ld -X`, the start-up with the field `old`. Their libc is the one of 3.21 with four other
  modules: data and filbuf with `_NFILE` 20, the gets of `libc-v22.a`, ctime without `daylight = tb.dstflag` in `tzset`. Their libPW is the one of 3.21 by ccvw with `_NFILE` 20. The code and data of val are identical, those of the others but for the help numbers and fdfopen (both explained).
- 2026-12-27: `text_nf` is `backend.c` 2.8 by ccvw: `pr1`, `pr2` also with `-DNF`, one word more in the frame of `bsopt`; `lp_nf` of the tape is the same file.
