# 286 ZEUS 3.21 UPDATE: the compiler, cas and sld

## Status

open (after 284). Planned 2026-12-26 (owner).

## Goal

cc, scc, cpp, cparse, scparse, codgen, scodgen, cas, sld of the update in `src/common`, and their host ports.

## Done when

- The nine files byte-identical with the tape; popt and spopt still are.
- The host ports follow (SRC-11), without warnings with gcc and clang; the corpora of the passes are green.
- `src/wega`, always built with the compiler of the system, is built with the new one; `host/release/expected-wega321.csv` follows (GEN-2).

## Read first

- `280-zeus-update.md`, Known; HOWTO_reconstruct.md, chapters 3, 5 and 7.

## Known

- See the table of 280. What each change of a pass does (the bug it repairs) is not known yet.

## Steps

1. [ ] cc, scc (`driver.c` 1.5), cas, sld.
2. [ ] cpp.
3. [ ] codgen, scodgen.
4. [ ] cparse, scparse.
5. [ ] The host ports, the corpora, WEGA with the new compiler; `CHANGELOG.md`, the issues the new passes close.

## Decisions

- None yet.

## Not part of it

- vx: it stays the compiler of 3.21 (282).

## Log

- 2026-12-26: planned (280 divided, owner).
