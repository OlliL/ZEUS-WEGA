# 286 ZEUS 3.21 UPDATE: the compiler, cas and sld

## Status

done 2026-12-27 (branch `zeus321update`). Planned 2026-12-26 (owner).

## Goal

cc, scc, cpp, cparse, scparse, codgen, scodgen, cas, sld of the update in `src/common`, and their host ports.

## Done when

- The nine files byte-identical with the tape; popt and spopt still are.
- The host ports follow (SRC-11), without warnings with gcc and clang; the corpora of the passes are green.
- `src/wega`, always built with the compiler of the system, is built with the new one; `host/release/expected-wega321.csv` follows (GEN-2).

## Read first

- `280-zeus-update.md`, Known; HOWTO_reconstruct.md, chapters 3, 5 and 7.

## Known

- What each change does: `host/KNOWLEDGE.md`, "The compiler, cas and sld of the update".

## Steps

1. [x] cc, scc (`driver.c` 1.5), cas, sld.
2. [x] cpp.
3. [x] codgen, scodgen.
4. [x] cparse, scparse.
5. [x] The host ports, the corpora, WEGA with the new compiler; `CHANGELOG.md`, the issues the new passes close.

## Decisions

- cparse and scparse are built by the scc of the system (SRC-9): `sym1.o` of the update comes from the update's own scodgen and from no version of `old/`; no new version of a compiler for it. The other 11 modules are the same by sccvz.
- The workarounds under SHIPPED for issues #755 (five sources) and #555 (ex/exrecover.c) are gone: the compiler of the system no longer has the faults (SRC-7 b).
- `old/sld` (the sld of vw, sldo) is built by sccvz, no more by the scc of the system: that of the update cannot compile its ld.c (issue #760); all eight objects are those of the scc of 3.21 byte for byte. The rest of stage 1 stays as 282 decided.
- (owner, 2026-12-27) Issue #760 is worked around only under SHIPPED, in `src/common/cmd/sld/ld.c`; codgen stays as ZEUS delivers it in 3.21, for WEGA too.
- Issue #761 (cparse hangs) the same way: worked around under SHIPPED in `text/roffv7.d/t6.c`.
- Issues #555 and #755 are closed when this branch is merged; until then `zeus321` still has them.

## Not part of it

- vx: it stays the compiler of 3.21 (282).

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-27: the nine files byte-identical by single builds; the host ports of cpp, cparse, codgen and sld follow (no new warning with gcc and clang).
- 2026-12-27: the first `checkall.sh -b` failed in `make lib` (issue #760, `old/sld`); corrected as in Decisions.
- 2026-12-27: `checkall.sh -b` (NAME=update): 1840 identical, 21 open, 0 failed, ALL OK. WEGA: the nine files, dumpdir and restor changed (other registers at the copy of a structure); `expected-wega321.csv` renewed.
- 2026-12-27: the host corpora on ZEUS: cc, scc, cpp, cparse, scparse, codgen, scodgen, sld, cas green (cparse, scparse without `t6.c`: the original never ends on it, issue #761).
- 2026-12-27: everything built once by the shipped compilers, both systems: found #761, nothing else. On that build make, csh, xq, adb, ex2.13recover, sld, cpp green on both systems; all other corpora on it: the full run of 292.
