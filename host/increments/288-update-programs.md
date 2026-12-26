# 288 ZEUS 3.21 UPDATE: SCCS, the backends, -me

## Status

open (after 286). Planned 2026-12-26 (owner).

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
3. [ ] `-me` for ZEUS too (`src/common/cmd/me/Makefile`), without `revisions`.
4. [ ] `CHANGELOG.md`.

## Decisions

- WEGA gets them with `src/common` (280); what goes to `src/zeus` instead: the owner decides about WEGA.

## Not part of it

- The kernel: 290.

## Log

- 2026-12-26: planned (280 divided, owner).
