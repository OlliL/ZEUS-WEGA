# 282 The tool chain of ZEUS 3.21 as an old version (vx)

## Status

done 2026-12-27 (planned and begun 2026-12-26, owner).

## Goal

As 205 for WEGA 3.1: the compiler, assembler, loaders and libc of ZEUS 3.21 become the version **vx** of `old/`, complete, before the update changes them in `src/`. What `src/common`, `src/zeus` and `old/` take from the system today they take from vx.

## Done when

- `ccvx`, `sccvx` with cpp, cparse, codgen, popt, cas, ld, sld in `/lib/vx`, each byte-identical with ZEUS 3.21; `libc-v26.a`, `slibc-v16.a` byte-identical with its `/lib/libc.a`, `/lib/slibc.a`.
- No Makefile of `src/common` and `src/zeus` takes a cc, cas, ld or sld of the system, nor a member of its libc that the update changes.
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

### What 3.21 has other than vw

Read 2026-12-26 from the sources: `old/` with all switches off against `src/common/cmd`, without comments and SCCS lines. "Form" is what changes the bytes of the pass, but by reading not its output: `register`, unused locals, the order of declarations, messages, `idx` as long instead of int.

| Part | Function | Form |
|---|---|---|
| cpp | names with 64 instead of 8 significant characters; hex digits a to f count as 10 to 15 | - |
| cparse, scparse | strings through a temporary file (`.T`) instead of malloc; `bsscode`: a static without a value goes to `.bss`; option `-f`; tag names of union and enum; `(void)` typedef; an octal or decimal constant too large; `optim` (nncon, unsigned constants); `getpreg`, `argregs` | symbols as long (`sn.rsym`), `uerror2`, `cerror2`, `werror2` for `uerror` with arguments, `syserr` gone |
| codgen, scodgen | FORTRAN entries (`-F`, records `F`, `N`, `ftab`); `IBRANCH`; tables: 0x23 (`rnnullcall`), float compared as double, new entries 039a, 103a, 129, 130; `SAVEREGS` loops until the register fits; `gswitch` takes its register by `getreg`; `argscan`, `argsort`, `gencall`; `regargs` for structures; `clocal`, `member` with OREG; `_stkseg` | `mfile3` in another order, `regallo3` without the `rs*` functions of `-r`, tables of `match3` gone |
| popt, spopt | locations of 64 instead of 20 characters; `rmove` stops before a jump (`isjump`); `usesreg` looks through `@r`; `.addr` instead of `.long` | `z2.h` in another order |
| cas | operator `^C`; r0 and rr0 refused as index or base; the end of a file in a comment is an error; `segaddr` in `genl`; `defsym` | all token numbers one higher (`pstdata.h` 403 lines, `parser.y`, `scanner.c`, `table2.c`); the tables as `stable`, `itable`, `ntable` instead of addresses |
| ld | `symhash` cleared for the entries of a long name | names of locals, `putc` for its expansion |
| sld | long names in entries of 14 instead of 16 characters; `liblist` 2048 with a check for its end | spare locals gone |
| cc, scc | the driver of 3.21 is one program for both (`seg()`), with `-W`, `-g`, `-v`, `-Z` | - |

- The passes of 3.21 are built by `ccvz`, `sccvz`, `ccvw`, `sccvw`, `ccvm` with `casvw`, `ldvw`, `sldvw`; `libc-v15`, `slibc-v15`; ld and sld with the libc of 3.21. So vx comes after vw and the old libraries.
- ccvx cannot be byte-identical with `/bin/cc` in any case: it names `/lib/vx`. So only the passes, cas, ld and sld are proven by `cmp`.
- yacc does not know `#ifdef` in its declarations: the token numbers (`%token`) of `cas/parser.y` and the types of `cparse/cgram1.y` cannot be switched by cpp alone.

Proposed to the owner, agreed 2026-12-27:

- One switch, `OLD_VX`, for all of it, no D numbers: there is one version, one source that is known exactly, and `cmp` with the passes of 3.21 as the proof. No matrix of the switches (`oldcc.sh matrix`) for vx.
- The two grammars go through cpp before yacc. Built so for every version, for `OLD_VX` alone: yacc sees the `#ifdef` in all of them.
- The driver: a block of paths in `old/cc/cc.c`, as vw has; the new options of the 3.21 driver do not come along.

## Steps

1. [x] What 3.21 has other than vw (cc, cpp, cparse, codgen, popt, cas, ld, sld in `src/common/cmd`) as switches of `OLD_VX` in `old/`, the other versions unchanged (CC-7, CC-9); `ccvx`, `sccvx`, `casvx`, `ldvx`, `sldvx`; `cmp` with ZEUS 3.21.
2. [x] The libc of 3.21 into `old/lib`: `libc-v26.a`, `slibc-v16.a`; `cmp`. `libc-v22.a` stays made from the libc of the system: it has the ctime of the system it is built for, and the update leaves its members as they are.
3. [x] The headers: the update needs none (none is on the tape); vx is built with those of ZEUS.
4. [x] The Makefiles of `src/common` and `src/zeus` to vx where they take `cas`, `ld`, `sld` or the libc of the system.
5. [x] Stage 1 of `old/` stays with the tools of the system: nothing to do (Decisions, 2026-12-27).
6. [x] `checkall.sh -b` with `NAME=update` against ZEUS 3.21 without the update; `old/OLDCC.md`, `old/cc/README.md`, `host/KNOWLEDGE.md`.

## Decisions

- 2026-12-26 (owner): the names vx, `libc-v26`, `slibc-v16`.
- 2026-12-26 (owner): popt and spopt go to `old/` too, although the update has the same: no special ways.
- 2026-12-26 (owner): the check is `checkall.sh -b` only, never with the corpora.
- 2026-12-27 (owner): stage 1 of `old/` is built by the compiler of the system, also when that is the one of the update: `src/common` and `src/zeus` are compiled by the compilers of `old/`, whose output does not depend on
  what built them. Only `src/wega` changes, which is right. The host compiler is raised to the update together with the shipped one (286).
- 2026-12-26: gopt from `/lib/vw`, as all old versions take it (ZEUS 3.21 differs only in strings).
- 2026-12-26 (owner): switches, as everything in `old/`: vx is a version of `old/cc`, `old/cas`, `old/ld`, `old/sld`, no copy of the sources beside them.

## Not part of it

- Any source of the update. `src/wega`: it is always built with the tools of the system (SRC-9).

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-26: begun (owner); the differences vw to 3.21 read and listed, nothing changed in `old/`. `coverage.py` is repaired by the owner on `zeus321` and comes by merge when the owner says so.
- 2026-12-27: vx built (owner: one switch, no D numbers, no matrix; the driver only with paths). cpp, cparse, scparse, codgen, scodgen, popt, spopt, cas, ld, sld, libc-v26.a, slibc-v16.a byte-identical
  with 3.21; ccvx and sccvx give the objects of its cc and scc for a test program. `src/zeus` takes casvx, ldvx, sldvx in seven Makefiles. Of the libc only the programs with crypt.o are moved to libc-v26 (su for ZEUS only:
  localtime): WEGA must not get the tzset of ZEUS. Facts: `host/KNOWLEDGE.md`, `old/OLDCC.md`, "vx".
- 2026-12-27: the first `checkall.sh -b` failed in stage1 (yacc saw the `#ifdef OLD_VX` in the grammars of the other versions); corrected. The second, `CHECK_ZEUS=3.21`, `NAME=update`: 1847 identical, 0 open, 0 failed.
  On its trees: the 79 files of the old versions, the 38 old libraries and the 1817 files of WEGA have the bytes of before; against the root with the update 1826 identical, 35 open, 0 failed.
  `coverage.py` names libc-v26 for su of WEGA too (it does not read the `if` of the rule); it is linked with the libc of WEGA.
