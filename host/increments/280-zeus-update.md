# 280 ZEUS 3.21 UPDATE: the frame, and the plan of its increments

## Status

done 2026-12-26 on the branch `zeus321update` (275 goes on at the same time on `zeus321`). Planned 2026-12-22 (increment 200), divided into 280 to 292 on 2026-12-26 (owner).

## Goal

The tape "ZEUS 3.21 UPDATE" (`tmp/zeus321_upgrade`) from the sources. The branch replaces 3.21 completely: at its end stand the update tape and a full release (installation tape, hard disks, WEGA) with the update in it.
280 itself makes the frame: a root of originals with the update installed, against which checkall compares.

## Done when

- `tmp/zeus321update_root` exists: `tmp/zeus321_root` with what the `INSTALL` of the tape does; a script makes it again.
- checkall compares with it; the open files (`host/OPEN_ZEUS`) are exactly those the update changes or adds.
- The check is `checkall.sh -b` only, no corpora (owner 2026-12-26).

## Read first

- `200-zeus-321.md`; `205-wega31-toolchain-old.md` (the pattern of 282); `270-zeus-release.md` (the tape).

## Known

Measured 2026-12-26: the originals of the update against `tmp/zeus321_root`, code compared with masked addresses. The compilers and libraries are candidates only, nothing is built and compared by `cmp` yet.

| Files | Against 3.21 | Source, compiler, libc (candidates) |
|---|---|---|
| `popt`, `spopt`, `libcurses.a`, `slibcurses.a` | byte-identical | as 3.21 |
| 12 `*.me` | not in 3.21; byte-identical with WEGA 3.1 | `src/common/cmd/me`, installed for WEGA only today |
| `libc.a`, `slibc.a` | only `crypt.o` and `Library.SC` | `crypt.o` is that of WEGA 3.1 (`old/lib/libc`) |
| `malloc.o` (segmented) | another program (`_ssgbrk`, `_mkseg`, `_stkseg`) | to be written; compiler open |
| `libscreen.a`, `slibscreen.a` | `io.c` 1.2 is changed; `scrn.c` 1.2 is only compiled anew | scrn: ccvl, ccvm, ccvq, ccvw, ccvz and sccvl, sccvw, sccvz fit, v1 no more |
| `cc`, `scc` | the code is the same, only data (`driver.c` 1.5) | ccvw, libc-v15 |
| `codgen`, `scodgen` | 9 places (allo3, local3, reader3, wrt3 1.3) | ccvz, libc-v15 |
| `cparse`, `scparse` | about 4 places (code1, pftn1, sym1, trees1 1.3) and another malloc | sccvz, a slibc with the new malloc |
| `cpp` | 3 functions (cpp.c 1.7, cpy.y 1.3, yylex.c 1.3); now E711, with symbols | ccvz; libc open |
| `cas` | the own code is the same, another malloc | sccvz, a slibc with the new malloc |
| `sld` | `ldm.c` 3.11, another malloc | sccvw, a slibc with the new malloc |
| `get`, `prs`, `val` | almost only linked anew, with symbols; `rdmod.c` 5.5 | `val`: ccvq, ccvw, ccvz nearest; a libc of 05/84 |
| `delta` | compiled anew (3.21: ccv1), with symbols | as `get` |
| `lp_nf`, `text_nf` | `backend.c` 2.8, older than the 2.10 of 3.21 | ccvz |
| `sys1.o` | 4.14 (3.21: 4.12), about 5 instructions more | sccvl |
| `md.o` | 4.15, several functions | sccvl |

- `lp_nf` and `text_nf` of the tape are the same file: `lp_nf` holds the object `text_nf.o`, so it is no `lp_nf` (an issue, ISS-1).
- `INSTALL` puts `malloc.o` into `/lib/slibc.a` and `sys1.o` into `LIB1` by `ar r`: the `slibc.a` of the tape still has the old malloc, so both states are to be met. The `LIB1` after it has no original of its own.
- `INSTALL` makes no kernel ("Sysgen a new kernel"): there is no original of a kernel with the update.
- The modes, owners and dates are those of the tar on the tape, not of `tmp/zeus321_upgrade/3.21.update` (unpacked: 664). `scc` is a link to `cc` there.
- The tape: `tapes/images/zeus-3.21-upgrade.tap` below `MAME_S8000`: one file, 106 records of 10240 bytes, its data the same as `file-000.tar`. The real tape had records of 4096 bytes (README of the images).

## Steps

1. [x] A script makes `tmp/zeus321update_root` from `tmp/zeus321_root` and the tar of the update; its path in `paths.sh`, `paths.py`. `tmp/zeus321_root` stays as it is.
2. [x] checkall, coverage and `host/OPEN_ZEUS` can use it; 3.21 without the update stays possible until 282 is done (its proof).
3. [x] `checkall.sh -b` with `NAME=update`.

The increments: [282](282-zeus321-toolchain-old.md) the tool chain of 3.21 into `old/`, [284](284-update-libraries.md) the libraries, [286](286-update-compiler.md) the compiler, [288](288-update-programs.md) the programs,
[290](290-update-kernel.md) the kernel, [292](292-update-release.md) the tapes, the release, the tag.

## Decisions

- 2026-12-26 (owner): 280 begins before 275 is done, on `zeus321update` in a worktree of its own; corrections of 275 come from `zeus321` by merge, between two increments. checkall always with `NAME=update`; large runs one at a time and announced.
- 2026-12-26 (owner): the branch is a complete replacement of 3.21. At the end a) the update tape, b) the full release: the installation tape, the hard disks and the rest.
- 2026-12-26 (owner): WEGA gets what stands in `src/common` by itself. When something of the update goes to `src/zeus`, the owner decides each time what WEGA does.
- 2026-12-26 (owner): 280 and 282 are checked by `checkall.sh -b` only, never with the corpora.

## Not part of it

- Any change of a source of `src/` or `old/`.

## Log

- 2026-12-22: planned.
- 2026-12-26: the inventory (Known); divided into 280 to 292 (owner).
- 2026-12-26: `host/tools/zeusupdate.py` makes `tmp/zeus321update_root` (`ZEUS_ROOT` now; 3.21 without the update is `ZEUS321_ROOT`). Its `ar r` into `LIB1` and `slibc.a` was compared with the `ar` of ZEUS under the emulator: the same but for uid and gid of the test files.
  `checkall.sh -b` (`NAME=update`): 1826 identical, 35 open, 0 failed. The same install tree against 3.21 without the update: 1847 identical, 0 open, 0 failed; as a check of its own `CHECK_ZEUS=3.21 checkall.sh -b` (for 282; this mode has not run yet).
  No corpora have run with the new root.
  Open: `coverage.py --zeus` stops with "compiler or source not found" (36 lines, `usr/games`, `usr/lib/learn` and others), the same with the root of 3.21 and with the new one, so not caused by it; cause not looked for. `host/COVERAGE_ZEUS.md` is not renewed; needed at the next END-2.
