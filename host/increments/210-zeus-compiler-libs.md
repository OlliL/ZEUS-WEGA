# 210 ZEUS 3.21: the compiler and all libraries

## Status

open (after 205). Planned 2026-12-22 (increment 200, stage 1 of the owner).

## Goal

The compiler, the assembler, the loaders and every library of ZEUS 3.21 byte-identical from `src/` (stage 1 of `host/ZEUSPKG.md`:
23 packages, 147 files): first what all the other packages are built with. Before it, a frame that compares with ZEUS at all.

## Done when

- The frame: checkall and `host/tools/coverage.py` against `tmp/zeus321_root` (a ZEUS run beside the WEGA run); the field `system:`
  and `VERSION` in the corpora (the decision of 200: a program is at `'3.21'` when its corpus runs on 3.21 and checkall passes); the
  overview of the versions generated from the `corpus.py` files.
- Every file of stage 1 exact against ZEUS 3.21: the headers (`head`), `lib/libc` and the other libraries, `cmd/cc` (cc, scc, cpp, the
  passes), cas, ld, sld, ar, yacc, lex, the files of `lib`; the libraries only ZEUS has (libacu, libdm, libz8000) with their sources.
- The WEGA build still builds what it builds (its corpora; the old versions of 205 unchanged).

## Read first

- `200-zeus-321.md` (the plan, the decisions about versions and the changelog); `205-wega31-toolchain-old.md`; `host/ZEUSPKG.md`, stage 1.
- `178-final-structure.md`, "Known": what WEGA gives up when ZEUS starts (`libz8000` installed, `libu8000` a link on WEGA).

## Known

- Stage 1 (`host/ZEUSPKG.md`, 2026-12-22): head 92 (81 other, 11 only ZEUS), cmd/cc 10 (9 other: cc, scc, cpp, cparse, scparse,
  codgen, scodgen, popt, spopt; gopt only strings), lib 6, lib/libc 4, libl 3, libPW, libcisam, libcurses, libm, libmp, libscreen,
  libtermlib, liby, libu8000 (libz8000 in ZEUS) 2 each, libp 1; cas, ld, sld, ar newer; yacc, lex strings only; new: libacu (with
  `/usr/acu`), libdm.
- The ZEUS binaries of 1984 do not have the libc string of 09/83 (`datemap.py`): ZEUS's libc is a newer one. ld 05/26/84, sld 08/07/84.
- The update tape (280) brings yet another compiler and libc: the compiler of 3.21 becomes an old version then, as vw does in 205.

## Steps

1. [ ] The frame (see "Done when").
2. [ ] The headers: the ZEUS headers in `src/common/head` (or `src/zeus/head` where WEGA keeps its own; 178's rules of placement).
3. [ ] libc and slibc of ZEUS: the members by their SCCS lines against WEGA's; new members; the order of the archives.
4. [ ] The compiler: cpp, cparse, codgen, popt (both systems), the drivers cc and scc; then cas, ld, sld, ar; yacc and lex.
5. [ ] The other libraries; the new ones (libacu, libdm).
6. [ ] What WEGA builds with them: the packages of WEGA that need the old compiler or libc go to vw and libc-v21 in their Makefiles.

## Decisions

## Log

- 2026-12-22: planned.
