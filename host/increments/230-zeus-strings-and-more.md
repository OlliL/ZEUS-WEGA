# 230 ZEUS 3.21: the packages with changes beyond the strings

## Status

open (after 220). Planned 2026-12-22 (increment 200, stage 3 of the owner).

## Goal

The packages of stage 3 of `host/ZEUSPKG.md` (31 packages, 64 files: other content without a newer SCCS revision) byte-identical with
ZEUS 3.21: what changed besides the strings is found and rebuilt.

## Done when

- Every file of stage 3 exact against ZEUS 3.21; the WEGA build of the same packages as before (or the difference of WEGA kept where
  WEGA changed the program itself: `src/wega` beside `src/zeus`, 178).
- The changelog names what each package changes in function; a bug that ZEUS fixes closes its issue.

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 3); `host/SYMPTOMS.md` (a difference to the original).

## Known

- Stage 3 (2026-12-22): plz 11, spell 9, lint 8, pub 5, comm.d, mmt, units, whatis 2 each; adduser, atrun, bcheck, bd, crontab,
  cxref, dump, dumpdir, fsdb, kdb, killall, m4, make, makekey, makewhatis, mvt, quot, ranlib, restor, rmuser, sysgen, tar, timex 1 each.
- "Other content" can be a newer compiler or libc (210) rather than a change of the source: that is measured first (`datemap.py`).

## Steps

1. [ ] Per package: what differs (code, data, the libc members, the compiler); the cause.
2. [ ] The packages, each with its corpus.

## Decisions

## Log

- 2026-12-22: planned.
