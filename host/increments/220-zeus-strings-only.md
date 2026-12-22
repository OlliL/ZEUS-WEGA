# 220 ZEUS 3.21: the packages that differ only in the copyright and crt0 strings

## Status

open (after 210). Planned 2026-12-22 (increment 200, stage 2 of the owner).

## Goal

Every package of stage 2 of `host/ZEUSPKG.md` (142 packages, 158 files: byte-identical, or only the copyright and the crt0 strings
differ) byte-identical with ZEUS 3.21 from the sources of WEGA with the strings of ZEUS: the sources take ZEUS's SCCS lines, crt0
stamps and copyright, for both systems (owner 2026-12-22: no distinction between WEGA and ZEUS in strings the user does not see).

## Done when

- Every file of stage 2 exact against ZEUS 3.21 (checkall of ZEUS); the WEGA build of the same packages carries the same strings and
  differs from WEGA 3.1 only in them (its corpora as before).
- `VERSION` of their corpora `'3.21'`; the changelog has their entry (no change of function: one line for all of them).

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 2); `old/OLDCC.md` (the compiler of each program: ZEUS's binaries keep the compiler of
  their time, `datemap.py` on `tmp/zeus321_root`).

## Known

- The strings: the SCCS lines `... 87wega3.2` of WEGA against ZEUS's, the crt0 stamp (`crt0.s Rev : 3.21`), the Zilog copyright
  (`wegarootcmp.py`, `COPYRIGHT`). They are written into the sources as ZEUS has them; no variable, no `#ifdef` by system for them.

## Steps

1. [ ] The strings of ZEUS into the sources (the SCCS lines, the crt0 list); how the WEGA build is checked without the strings of 3.1 (207).
2. [ ] The packages, in batches by compiler (the same old compiler: one batch); each with its corpus.

## Decisions

## Log

- 2026-12-22: planned.
