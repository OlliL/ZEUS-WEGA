# 195 The final structure: ZEUS and WEGA in one tree, every package placed, the move to ZEUS-WEGA

## Status

open (after 180). The plan is decided (owner 2026-12-20); next: the placement table. Takes over `future-project-structure.md` (repository root,
deleted 2026-12-20).

## Goal

Before ZEUS 3.21 is begun, the place of every package in the final tree is decided; then everything moves, with its complete git history, into the new
repository ZEUS-WEGA, and is rebuilt there in the new structure (checkall as before). ZEUS starts in that structure.

## Done when

- A table gives every package of `WEGA/` its place in the new tree, with the reason; the owner has decided every entry.
- The new repository holds the tree in that structure with the history of every file; checkall passes there as before the move.
- The squashed merge of the branch `wega31` is on master, tagged `WEGA_3.1`.

## Read first

- `host/tools/wegarootcmp.py` (`tmp/wega31_root` against `tmp/zeus321_root`: a report in Markdown; the report of 2026-12-20, the start of the placement below,
  was deleted that day: its numbers are in "Known", it can be written again at any time).
- `src/COVERAGE.md` (`host/tools/coverage.py`: every file of the WEGA root and its source).

## Background

- WEGA is a copy of an older ZEUS (Zilog, machine S8000). The copyright strings were replaced with a hex editor so that nothing points to Zilog. Some
  kernel parts were replaced by own developments for the hardware of the P8000; some programs were added.
- The restoration of WEGA 3.1 (byte-identical) is the work of this repository. Next ZEUS 3.21 is restored byte-identically in the new repository.
- Then the ZEUS 3.21 update (the last tape of Zilog) on top of it, byte-identically too.
- Then both systems are released as 3.3: ZEUS 3.3 (ZEUS 3.21 with its update and the bugs fixed that were found while restoring) and WEGA 3.3 (ZEUS 3.3 plus the WEGA
  hardware and programs), built with the newest compiler and libc, without the old ones.

| Target | What | Kept as |
|---|---|---|
| WEGA 3.1 | the restoration of now, byte-identical | tag `WEGA_3.1` (branch `wega31`) |
| ZEUS 3.21 | the latest release of ZEUS, byte-identical | tag `ZEUS_3.21` |
| ZEUS 3.21 update | the last state Zilog ever published (`tmp/zeus321_upgrade`, the tape labelled "ZEUS 3.21 UPDATE"; no version number of its own, it brings among others the -me macros), byte-identical | tag `ZEUS_3.21_UPDATE` (name after the label of the tape; proposal) |
| ZEUS 3.3, WEGA 3.3 | built with the newest compiler and libc, the bugs fixed | `VARIANT=zeus`, `VARIANT=wega` |

## Decisions

- 2026-12-20 (owner): when ZEUS 3.21 is begun, WEGA loses its claim to byte identity with 3.1 (it stays in the tag `WEGA_3.1`). The binaries of ZEUS
  lead: a source that both systems have is the one of ZEUS 3.21. The sources of `src/wega` are then always built with the latest shipped compiler (that of
  ZEUS 3.21) and adapted to it, to its libc and to the headers of ZEUS where needed.
- 2026-12-20 (owner): `src/wega` holds only what WEGA developed itself, and for now the whole kernel (whether `sys` can go to `src/common` later and `dev`
  stay in WEGA is decided in a very late increment). As many headers as possible go to `src/common` (the hope: those of ZEUS 3.21, the WEGA kernel adapted
  to them).
- 2026-12-20 (owner): one place per package, never a package split: a directory (e.g. `cmd/ex/`) moves whole to `src/common` or `src/wega`; a single
  source directly in `cmd/` is a package of its own.
- 2026-12-20 (owner): plz goes whole to `src/common`; its PLZ/SYS part, which ZEUS 3.21 no longer ships, is neither built nor installed for
  `VARIANT=zeus`. WEGA's own developments (often recognisable by missing SCCS lines) go to `src/wega`, also where ZEUS has a program of the same name (tar,
  dump ...); for ZEUS 3.21 such programs get a copy of their own in `src/zeus`. Moving more to `src/common` is a step after ZEUS 3.21.
- 2026-12-20 (owner): the copyright strings are those of ZEUS only. The replacements WEGA made in its binaries go away completely; no `#ifdef WEGA` for them.
- 2026-12-20 (owner): the old tool chain moves to `old/`: the compiler tree `cc/` with all its `OLD_` switches (and the old versions of cas and sld), the old
  libraries. In `src` stays a compiler cleaned of every `OLD_` switch: it is the shipped compiler of WEGA (byte-identical for WEGA 3.1) and the starting point
  for ZEUS. Today's cc, scc and libc are versions of the old tool chain too: ZEUS needs them, its shipped compiler and libc were developed further.
- 2026-12-20 (owner): `host/` moves whole to the top of the new tree, the increments stay in `host/increments`; what in it is specific to one system
  (WEGA's floppies and start disk, the tapes of ZEUS) is sorted out later, when ZEUS needs it.
- 2026-12-20 (owner): `contrib/` moves (all to `contrib/wega` first), `host/` to the top of the new tree, `compare/` moves and stays complete.
- 2026-12-20 (owner): the corpora are to compare the programs of ZEUS and WEGA. Aim (later, to be thought through): expectations checked in, made by
  generators (as in the submodule PLZ), so that no `wega31_root` or `zeus321_root` is needed to run the corpora.
- 2026-12-20 (owner): first the move into the new repository, the tag there. The work is always done on a branch (`wega31`); the branch goes to master as a
  squashed merge, where `WEGA_3.1` is set; the branch stays for the whole history.
- 2026-12-20 (owner): the history is kept completely: the whole history of P8000 goes into the branch `wega31` of the new repository (the commit ids stay
  the same; the documents quote 46 of them); on that branch `git rm` of what is not `WEGA/`, then `git mv` into the new structure; `git log --follow` leads
  through. P8000 has 3647 commits (3444 touch `WEGA/`), a pack of 40 MiB.
- 2026-12-20 (owner): the documents of the old compilers (`OLDCC*.md`, the switch tables) go to `old/`. `KNOWLEDGE.md` stays in `host/`. Documents like
  `LIBC_MEMBERS.md` are turned over to ZEUS with its restoration. From the start of ZEUS on WEGA is kept only by its corpora.
- 2026-12-20 (owner): what a corpus compares with: in this increment, up to the tag `WEGA_3.1`, everything with `wega31_root`. From the start of ZEUS on
  the programs of `src/common` with the binaries of `zeus321_root` (also their WEGA build: ZEUS leads), those of `src/wega` with `wega31_root`, those of
  `src/zeus` with `zeus321_root`.
- 2026-12-20 (owner): whether the corpus expectations are checked in is decided late, at the end of ZEUS 3.21; it will most likely be so: when ZEUS is
  developed further there is no original any more, the expectations are changed on purpose. Measured for that decision (2026-12-20): the results of the
  originals in `.corpus` 108000 records, 250 MB compressed (some stale), the prepared inputs 14 GB; the cases of plzasm alone 198 MB in the repository PLZ
  (its format: one directory per case, `args`, `in/`, `out/`, `stdout`, `status`, written by `host/tools/plzcases.py`). A smaller form: one fingerprint per
  case (the checksum of the original's record with its `fixed:` lines), the prepared inputs made by the byte-identical tools of the tree.
- 2026-12-20 (owner): the deliverables of ZEUS differ (SIMH `.tap` tape images instead of floppies): what of `host/` is common and what per system is
  decided in detail later.

## Target layout

```
ZEUS-WEGA/
  src/
    common/      the official sources of both systems (from ZEUS 3.21 on: its versions), the headers
    zeus/        what only ZEUS has, and ZEUS's copy of a package that WEGA developed itself
    wega/        WEGA's own developments and the kernel
  old/           the old tool chain: cc/ with all OLD_ switches, the old cas and sld, libc/, BUILD.wega, BUILD.zeus, BUILD.mk
  contrib/       third-party sources, not part of the base system build: common/, zeus/, wega/ (today's contrib)
  host/          emulator, recon, tools, the corpus runner
  compare/       one corpus per program (both systems)
  native/        the native build in MAME per machine: p8000-wega/, s8000-zeus/
  build/         (.gitignore) out/zeus, out/wega
```

No `ref/` (owner 2026-12-20). The old plan had it: a directory in git with copies of the shipped files of both systems (what lies outside git today in
`tmp/wega31_root` and `tmp/zeus321_root`). The original roots stay outside git. Byte identity is checked by the expected list with checksums (180), the corpora
later against checked-in expectations; the original roots stay outside git, read only to make those once.

### Rules of the source tree

- A system build uses `src/common` and exactly one of `src/zeus`, `src/wega`; the other is not needed and may be left out. A path is in `src/common` or in
  one system directory, never in both (no shadowing; the build checks it).
- Small differences of behaviour in shared code (a default device): `#ifdef WEGA`; the root build defines `WEGA` for the WEGA build. A file dominated by such
  code is split or kept as two copies. SCCS strings are compiled as recorded, never patched in a binary.
- The whole tree builds natively under WEGA and ZEUS and as a cross build: only sh, make, cc and C programs of the tree. WEGA's make has `VPATH` for
  prerequisites (`cmd/make/misc.c`, `findfl`).
- The build is recursive: each directory's Makefile owns its files and rules; the top Makefile takes `VARIANT` (zeus, wega), chooses the system directory,
  sets `-DWEGA` for WEGA and passes only the build settings down (not `VARIANT`).

### The old tool chain (`old/`)

- `old/cc`: the whole compiler source with the `OLD_D...` switches (all versions); one header `old/cc/oldcc.h` for all passes (cparse, codgen, popt, cas, sld,
  the driver) with one block per version; the Makefiles name only the version (`-DOLD_V1`). Today only codgen works this way; cparse, popt, cas and sld take
  single `-DOLD_D...` from their Makefiles. Reasons: one place per version; the D numbers are global; the native cc takes only about 160 characters of `-D`
  options (head of `codgen/oldcc.h`). This changes the compiler build: with checkall, after asking the owner. `oldcc.sh`, `oldvar.sh` move along; the
  second copy `host/cc/codgen/oldcc.h` is to be cleared.
- `old/libc`: the old libraries. `src/common` keeps the shipped libc.
- `BUILD.wega`, `BUILD.zeus`: per program compiler and libc of the original (a make include file, one block per program: `CC_ed = ...`, `LIBC_ed = ...`); the
  root Makefile copies `BUILD.$(VARIANT)` to `BUILD.mk` (WEGA's make: `include` takes a fixed path, no macros, exactly one blank behind the word, a bug of
  `gram.y`). The host tools (coverage.py, checkall) read the same file instead of the Makefiles.
- Names by evidence (a date from an sccsid, from the programs built with it), so that they also hold for ZEUS; a `libc-vN` that is a mix keeps a descriptive
  name with a comment in `BUILD.*`.
- After `ZEUS_3.21`: `git rm -r old/`; in the Makefiles the include line goes, `$(CC_x)` becomes `$(CC)`, `$(LIBC_x)` becomes `-lc`. The corpora find what
  then behaves differently; they stay in the tree.

### Corpora for both systems

- A corpus stays a directory with `corpus.py` and `tests.txt`. `corpus.py` names the systems it runs on and for each the original, the candidate and the
  system root.
- A case field `system: zeus|wega` (without it: every system of the corpus); `variant:` keeps its meaning. A value not declared in `corpus.py` is an
  error, never a skip. The system is part of the case identity and of the cache key.
- Later: expectations checked in, written by generators, so that the corpora run without the original roots (see Decisions).

### Native build in MAME

Per machine one run that puts the git files on a file system image, boots single-user in MAME, builds with the native make and tools, ends MAME properly,
takes the install tree out and compares it with the cross build. `native/<machine>/`: the boot dialogue, the script in the guest, the disk layout; the
shared tools (file system images, MAME) in `host/` (first versions from 180: `wegafs.py`, `mkzfs.py`, `mamerun.py`).

### Trade-offs

- A shared file that diverges later is copied into both system directories; its history follows one copy. One that becomes the same again moves back.
- WEGA's change to a ZEUS package shows as `diff src/zeus/X src/wega/X`; a small tool lists all of them.

## Known

- The comparison of the roots (2126 files): 134 only in WEGA, 928 only in ZEUS (546 of them `usr/lib/learn`, then manual pages, `usr/sys/icp`, drivers, games),
  84 byte-identical, 204 different only in the copyright and crt0 strings, 561 with a newer SCCS revision in ZEUS, the rest with other differences (cc, scc,
  tar, uucp, local, headers, manual pages, text files).
- Only in WEGA: the kernel configuration (wega, boot, `usr/sys/conf`, `mdsize.h`, `ver.h`), the drivers and headers of the P8000 (ud, fd, sio, koppel, lp), `sa.*`,
  `pb.image`, copydisk, format, verify, pburn, getud, putud, bcmp, bd, fc, fsc, fse, gld, dos*, plz, plzcg, plzsys, uimage, nroffv7, troffv7, crypt, acctcom,
  dfilter, UGETTY, uusend, uuclear, whois, the -me macros, the termv7 tables, their manual pages. "Only in WEGA" is not "developed by WEGA": plz, uimage,
  nroffv7, acctcom, the -me macros come from elsewhere (Zilog, V7, BSD, System III).

## Placement of the packages (2026-12-20)

Made from the report of `host/tools/wegarootcmp.py`, `src/COVERAGE.md` (every installed file, its package and compiler) and the SCCS lines of the sources (scratch
script; the table of step 2 is written by a script of the tree).

Rules (owner 2026-12-20):
- What was compiled with an old compiler (not the shipped `cc`, `scc`) is Zilog's original: `src/common`. The developers of WEGA had no other compiler
  than the shipped ones. (`ccvm`, `ccvz`, `ccv0`... are old compilers; nroffv7 and whois were made with `ccvm`.)
- A package that ZEUS 3.21 does not have and that WEGA made itself (shipped `cc`/`scc`, no SCCS lines): `src/wega`. Missing SCCS lines alone are no proof
  (`zmenu` has none, made by ccv0, byte-identical in ZEUS).
- Headers only of WEGA stay in `src/wega`; the other headers go to `src/common`.
- The manual pages stay complete in `src/wega` (and ZEUS's in `src/zeus`): German against English, for now.
- The -me macros go to `src/common`: ZEUS 3.21 forgot them, the ZEUS upgrade (`tmp/zeus321_upgrade`) brings them as a third version after `ZEUS_3.21`.
- `lib/libu8000` is `libz8000` of ZEUS: `src/common`. Until `WEGA_3.1` it is installed as `libu8000` only; from the start of ZEUS on always as `libz8000`, on
  WEGA with a hard link `libu8000` beside it (compatibility).
- The developers of WEGA did not use SCCS (nor Zilog's own system): a source with SCCS lines is Zilog's. So killall (a shell script in WEGA, a program in ZEUS,
  both with Zilog's SCCS line) is a ZEUS original: `src/common`.
- `src/etc` is no package: each configuration file is placed by itself (as a single source of `cmd/`).

**src/wega** (made with the shipped `cc`/`scc`, or the kernel and the machine):

| Package | Installs | Compiler |
|---|---|---|
| `uts` (conf, dev, h, sys) | wega, boot, usr/sys | the kernel (owner); `uts/h` holds only the configuration of the WEGA kernel (mdsize.h, sysparm.h, ver.h, installed to /usr/sys/h); the headers the kernel includes are those of `head/sys` (`src/common`) |
| `cmd/standalone`, `cmd/BOOT0` | sa.*, pb.image, boot0.* | cc, as |
| `cmd/copydisk`, `cmd/format`, `cmd/verify`, `cmd/pburn`, `cmd/getud.c`, `cmd/putud.c` | /bin | cc, scc |
| `cmd/doscopy`, `etc/default/dos` | dos*, /etc/default/dos | cc |
| `cmd/fse` | fse, fc, fsc, fse.doc | scc |
| `cmd/gld.c`, `cmd/bcmp.c`, `cmd/bd.c`, `cmd/dfilter.c` | /bin, /usr/bin | scc, cc |
| `cmd/tar.c`, `cmd/dump.c`, `cmd/restor.c`, `cmd/dumpdir.c` | tar, dump, restor, dumpdir | cc (other than in ZEUS) |
| `cmd/UGETT1.sh`, `cmd/mlf.sh`, `cmd/new.install.sh`, `cmd/uuclear.sh`, `cmd/sysgen.sh` | /etc, /bin | cc, shell scripts only of WEGA |
| `etc/whois`, `etc/default/dos` | /etc | only in WEGA |
| `etc`: mnttab, motd, ttytype, termcap, dot.cshrc | /etc, /.cshrc | the configuration of the machine, other than in ZEUS (P8 against vz terminals, WEGA's termcap 3735 bytes against 11202, the motd): one copy per system |
| the headers only of WEGA (`sys/koppel.h`, `pk.p`, `sio.h`, `sioconst.h`, `z.out.h`) | /usr/include/sys | |
| `man` | /usr/man | German |

**src/common**, with parts built for WEGA only (one package, never split): `cmd/plz` (plz, plzsys, plzcg, uimage: ccv0z, as), `cmd/text` (nroffv7, troffv7:
ccvm; the termv7 tables, macros mmn, vmca), `cmd/uucp` (uusend: made with `cc`, a WEGA part; L-cmd, SQFILE, uusetty), `cmd/acct` (acctcom: ccv1), `cmd/news`
(news/wega), `cmd/cc` (old/ and the cleaned compiler).

**src/common by the compiler rule** (other than in ZEUS beyond strings, or only in WEGA, but made with an old compiler): ranlib (ccv0), atrun (ccv0), makekey
(ccv0), clist (ccv0p), bcheck (ccv1p), crypt (ccv0p, only in WEGA), zmenu (ccv0), remote (local: ccvz, getfile: ccvm), whois (ccvm).

**Shell scripts other than in ZEUS:** `src/common` with ZEUS's version (owner 2026-12-20): adduser, rmuser, makewhatis, crontab, mvt, killall.

**UGETTY** (owner 2026-12-20): `/etc/UGETTY` is WEGA's getty patched in its binary (16 bytes: the calls of its output replaced by nop; `cmd/ugetty.sh`
does it for the byte-identical build, the shipped build compiles `getty.c` with `-DUGETTY`). It is made in `src/common` with getty (`getty.c`, `ugetty.sh`),
built and installed for WEGA only.

**`etc` in `src/common`:** checklist, group (byte-identical in ZEUS), rc, rc_csh (a newer SCCS revision in ZEUS).

**`etc` made by the build** (owner 2026-12-20: generated in make): profile and cshprofile differ only in `TZ` (WEGA `MEZ-1MES`, ZEUS `PST8PDT`) and their SCCS
comment (`87wega3.2`, ZEUS's `Zilog Inc` leads): one source in `src/common` with the zone filled in by the top Makefile (`VARIANT`) through sed. inittab
(owner 2026-12-20): one source in `src/common` too, with three values from the top Makefile: `TZ`, `LOGNAME` (root's name `wega`, `zeus`) and the line of tty3
(WEGA `2:03:k:` without getty, ZEUS `2:03:c:/etc/GETTY tty3 2`). passwd (owner 2026-12-20): the version of ZEUS in `src/common` (uucp's hash and home, local, guest: WEGA gets them too); only root's name
(`wega`, `zeus`) and its password hash come from the top Makefile.

**Outside of `cmd`** (proposal 2026-12-20): `lib/oldlibc`, `oldslibc`, `oldcurses`, `oldlibPW`, `oldscreen`, `oldtermlib` to `old/libc`; the other libraries of
`lib` and `cnvt.c`, `doprnt.c`, `mcrt0.s`, `smcrt0.s` to `src/common/lib`; `src/Makefile` and `mkdirs.sh` the top of `src/` (the build); `src/COVERAGE.md`
to `host/` (owner 2026-12-20: it holds the state of WEGA until ZEUS is begun, then it is written anew for ZEUS, the new target); `CLAUDE.md` to the
top of the new repository; `src/make_linux.sh` is deleted (owner).

**src/common by strings only** (ZEUS's strings lead): fsdb, kdb, make (`wegarules.c`), m4, quot, timex, lint.sh, cxref, comm.d (LOAD) and the 204 programs
that differ only in the copyright and crt0 strings.

## Open questions (the owner's)

None at the moment (2026-12-20).

## Steps

1. [x] Decide the open questions (2026-12-20).
2. [x] The placement: rules and the list of `src/wega` (section "Placement of the packages", 2026-12-20). Not kept by hand as a table: the move script
   writes the CSV from these rules (every file of `WEGA/` its place, exactly one), checks it and works from it; it is looked at before the move.
3. [ ] The new repository: the history of P8000 into the branch `wega31`, `git rm` of what is not `WEGA/`.
4. [ ] `git mv` into the new structure, package by package, with the Makefiles, the paths of `host/` and `compare/`; checkall after each step.
5. [ ] The old tool chain to `old/` (BUILD.wega, one `oldcc.h`), the cleaned compiler in `src/common`; checkall.
6. [ ] The corpus format for both systems (`system:`), the corpora declare WEGA.
7. [ ] Squashed merge to master, tag `WEGA_3.1`.
8. [ ] The quirks as GitHub issues (owner 2026-12-20), the last step before increment 200 (ZEUS 3.21): every row of the two tables of `host/KNOWLEDGE.md`,
   "Bugs and quirks of the originals" and "Quirks fixed in the shipped build" (counted 2026-12-20: about 470 and 570 table lines, the same quirk can stand in
   both), becomes one issue of the repository ZEUS-WEGA, made with `gh` (the owner installs it; Claude writes them). Then the rows are deleted from
   KNOWLEDGE.md. From then on what is found new, and what more is learned about a known quirk, goes into the issues; for ZEUS 3.3 the issues are fixed.
   - Labels (proposal): `kept` / `fixed-in-shipped` (how the build handles it), `wega`, `zeus`, `both` (whom it concerns), the program (`prog:cas` ...),
     the kind (`bug`, `quirk`, `dead-code`, `undefined`).
   - One issue per quirk: the rows of both tables that describe the same quirk become one issue.
   - The references: about 260 places of `src`, `compare` and `host` name KNOWLEDGE.md (code comments, corpora: "a quirk of the original"); a table
     row -> issue number is kept, and the references are turned to the issue numbers.
   - The rules of CLAUDE.md (the quirks table kept current) and HOWTO_reconstruct.md are changed to the issues.
   - The issues go to the new repository itself (owner 2026-12-20). Before the first one is made the owner confirms its visibility (the issues are public
     when the repository is).

After this increment: increment 200, ZEUS 3.21 byte-identically (with `old/`, `BUILD.zeus`), tag `ZEUS_3.21`, then `old/` removed, more packages to `src/common`, the bugs
fixed (each on the owner's word, from the table "Bugs and quirks of the originals"), ZEUS 3.3 and WEGA 3.3.

## Not part of it

- ZEUS 3.21 itself; the split of the kernel into `sys` and `dev`.

## Log

- 2026-12-20: created from the discussion with the owner; `future-project-structure.md` taken over and deleted.
