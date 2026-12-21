# 178 The final structure: ZEUS and WEGA in one tree, every package placed, the move to ZEUS-WEGA

## Status

done 2026-12-21. The tree is in `~/git/ZEUS-WEGA`, branch `wega31` (github.com/OlliL/ZEUS-WEGA); the quirks are its issues
(#1 to #567, taken forward from 195).

## Goal

Before the release (180) and before ZEUS 3.21 is begun, the place of every package in the final tree is decided; then everything moves, with its complete
git history, into the new repository ZEUS-WEGA, and is rebuilt there in the new structure (checkall as before). The release of 180 is then made in this
structure, the first test of it; ZEUS starts in it.

## Done when

- A table gives every package of `WEGA/` its place in the new tree, with the reason; the owner has decided every entry.
- The new repository holds the tree in that structure on the branch `wega31` with the history of every file; checkall passes there as before the move.

## Read first

- `host/tools/wegarootcmp.py` (`tmp/wega31_root` against `tmp/zeus321_root`: a report in Markdown, written again at any time; its numbers are in "Known").
- `host/COVERAGE.md` (`host/tools/coverage.py`: every file of the WEGA root and its source).

## Background

- WEGA is a copy of an older ZEUS (Zilog, machine S8000): the ZEUS part of WEGA 3.1 is ZEUS 3.2 (owner 2026-12-21). ZEUS 3.2 itself cannot be
  released: the parts of it that WEGA left out are missing. The copyright strings were replaced with a hex editor so that nothing points to Zilog. Some
  kernel parts were replaced by own developments for the hardware of the P8000; some programs were added.
- The restoration of WEGA 3.1 (byte-identical) is the work of this repository. Next ZEUS 3.21 is restored byte-identically in the new repository.
- Then the ZEUS 3.21 update (the last tape of Zilog) on top of it, byte-identically too.
- Then both systems are released as 3.3: ZEUS 3.3 (ZEUS 3.21 with its update and the bugs fixed that were found while restoring) and WEGA 3.3 (ZEUS 3.3 plus the WEGA
  hardware and programs), built with the newest compiler and libc, without the old ones.

| Target | What | Kept as |
|---|---|---|
| WEGA 3.1 | the restoration of now, byte-identical | tag `v3.1-wega` (branch `wega31`) |
| ZEUS 3.21 | the latest release of ZEUS, byte-identical; WEGA built on it | tag `v3.21` (ZEUS 3.21 and WEGA 3.21) |
| ZEUS 3.21 update | the last state Zilog ever published (`tmp/zeus321_upgrade`, the tape labelled "ZEUS 3.21 UPDATE"; no version number of its own, it brings among others the -me macros), byte-identical | tag `v3.21-update` (ZEUS and WEGA on that state) |
| ZEUS 3.3, WEGA 3.3 | built with the newest compiler and libc, the bugs fixed | tag `v3.3`; `VARIANT=zeus`, `VARIANT=wega` |

## Decisions

- 2026-12-21 (owner): from ZEUS 3.21 on every release is both systems with one version number; the tags carry only it: `v3.21`, `v3.21-update`,
  `v3.3`. WEGA 3.1 alone (no ZEUS of that number) is `v3.1-wega`.
- 2026-12-20 (owner): when ZEUS 3.21 is begun, WEGA loses its claim to byte identity with 3.1 (it stays in the tag `v3.1-wega`). The binaries of ZEUS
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
- 2026-12-20 (owner): first the move into the new repository. The work is always done on a branch (`wega31`); the branch stays for the whole history (its
  squashed merge to master and the tag `v3.1-wega` are increment 195, after the release of 180).
- 2026-12-20 (owner): the history is kept completely: the whole history of P8000 goes into the branch `wega31` of the new repository (the commit ids stay
  the same; the documents quote 46 of them); on that branch `git rm` of what is not `WEGA/`, then `git mv` into the new structure; `git log --follow` leads
  through. P8000 has 3647 commits (3444 touch `WEGA/`), a pack of 40 MiB.
- 2026-12-20 (owner): the documents of the old compilers (`OLDCC*.md`, the switch tables) go to `old/`. `KNOWLEDGE.md` stays in `host/`. Documents like
  `LIBC_MEMBERS.md` are turned over to ZEUS with its restoration. From the start of ZEUS on WEGA is kept only by its corpora.
- 2026-12-20 (owner): what a corpus compares with: up to the tag `v3.1-wega` (increment 195), everything with `wega31_root`. From the start of ZEUS on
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
  old/           the old tool chain: cc/ with all OLD_ switches, the old cas and sld, libc/
  contrib/       third-party sources, not part of the base system build: common/, zeus/, wega/ (today's contrib)
  host/          emulator, recon, tools, the corpus runner
  compare/       one corpus per program (both systems)
  build/         (.gitignore) what the build makes: wega/ (root: the install tree, oldroot, the rest), out/wega/ (disk images,
                 floppies, start disk); the same for zeus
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
- No separate table of the compiler per program (owner 2026-12-21, instead of a `BUILD.mk`): a rule keeps naming its compiler and its libc
  (`$(CCV1)`, `$(LIBC_V6)`); the variables of the old tools and libraries point to `old/`. A table would have to be included by every part (WEGA's make:
  64K for everything it reads; about 24K for 300 programs) and would go again with 3.21/3.3.
- Names by evidence (a date from an sccsid, from the programs built with it), so that they also hold for ZEUS; a `libc-vN` that is a mix keeps a descriptive
  name with a comment where its variable is set.
- After `v3.21`: `git rm -r old/`; in the Makefiles `$(CCV...)` becomes `$(CC)`, `$(LIBC_V...)` becomes `$(LIBC)` (sed). The corpora find what
  then behaves differently; they stay in the tree.

### Corpora for both systems

- A corpus stays a directory with `corpus.py` and `tests.txt`. `corpus.py` names the systems it runs on and for each the original, the candidate and the
  system root.
- A case field `system: zeus|wega` (without it: every system of the corpus); `variant:` keeps its meaning. A value not declared in `corpus.py` is an
  error, never a skip. The system is part of the case identity and of the cache key.
- Later: expectations checked in, written by generators, so that the corpora run without the original roots (see Decisions).

### Native build in MAME

The owner runs it by hand (owner 2026-12-21: about 12 hours in MAME without throttle): the git files onto `/z` of a disk image, boot single-user, make,
the install tree out of the image, compared with the cross build. No directory of its own: the Lua scripts that boot a machine in MAME (P8000 and S8000,
single-user and multi-user) lie in `host/mame/`; `mamerun.py`, `mkzfs.py`, `wegafs.py` in `host/tools/`. The expected list of a release and the writers of
its images belong to `host/` too (180: `host/release/expected-wega31.csv`, `host/tools/mkfloppies.py`, `mkstart.py`).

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

Made from the report of `host/tools/wegarootcmp.py`, `host/COVERAGE.md` (every installed file, its package and compiler) and the SCCS lines of the sources (scratch
script; the table of step 2 is written by a script of the tree).

Rules (owner 2026-12-20):
- What was compiled with an old compiler (not the shipped `cc`, `scc`) is Zilog's original: `src/common`. The developers of WEGA had no other compiler
  than the shipped ones. (`ccvm`, `ccvz`, `ccv0`... are old compilers; nroffv7 and whois were made with `ccvm`.)
- A package that ZEUS 3.21 does not have and that WEGA made itself (shipped `cc`/`scc`, no SCCS lines): `src/wega`. Missing SCCS lines alone are no proof
  (`zmenu` has none, made by ccv0, byte-identical in ZEUS).
- Headers only of WEGA stay in `src/wega`; the other headers go to `src/common`.
  A header with an SCCS line is Zilog's even when only WEGA has it: `sys/pk.p` (used by uucp only) goes to `src/common`; with 3.21 it is deleted
  or moved to its user (owner 2026-12-21).
- The manual pages stay complete in `src/wega` (and ZEUS's in `src/zeus`): German against English, for now.
- The -me macros go to `src/common`: ZEUS 3.21 forgot them, the ZEUS upgrade (`tmp/zeus321_upgrade`) brings them as a third version after `v3.21`.
- `lib/libu8000` is `libz8000` of ZEUS: `src/common`. Until `v3.1-wega` it is installed as `libu8000` only; from the start of ZEUS on always as `libz8000`, on
  WEGA with a hard link `libu8000` beside it (compatibility).
- The developers of WEGA did not use SCCS (nor Zilog's own system): a source with SCCS lines is Zilog's. So killall (a shell script in WEGA, a program in ZEUS,
  both with Zilog's SCCS line) is a ZEUS original: `src/common`.
- `src/common/etc` is no package: each configuration file is placed by itself (as a single source of `cmd/`).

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
| the headers only of WEGA (`sys/koppel.h`, `sio.h`, `sioconst.h`, `z.out.h`) | /usr/include/sys | |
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
`lib` and `cnvt.c`, `doprnt.c`, `mcrt0.s`, `smcrt0.s` to `src/common/lib`; `src/Makefile` and `mkdirs.sh` the top of `src/` (the build); `host/COVERAGE.md`
to `host/` (owner 2026-12-20: it holds the state of WEGA until ZEUS is begun, then it is written anew for ZEUS, the new target); `CLAUDE.md` to the
top of the new repository; `src/make_linux.sh` is deleted (owner).

**src/common by strings only** (ZEUS's strings lead): fsdb, kdb, make (`wegarules.c`), m4, quot, timex, lint.sh, cxref, comm.d (LOAD) and the 204 programs
that differ only in the copyright and crt0 strings.

## Open questions (the owner's)

None at the moment.

## Steps

1. [x] Decide the open questions (2026-12-20).
2. [x] The placement: rules and the list of `src/wega` (section "Placement of the packages", 2026-12-20). Not kept by hand as a table: the move script
   writes the CSV from these rules (every file of `WEGA/` its place, exactly one), checks it and works from it; it is looked at before the move.
3. [x] The new repository (2026-12-21): `~/git/ZEUS-WEGA`, the whole history of P8000 (3652 commits, the same ids) in the branch `wega31`; removed
   what is not `WEGA/` (firmware, mame, UDOS, HANDOFF_mame.md, inh.p8000.doc). Kept at the top: `.gitignore`, `.gitmodules` (the submodule
   `host/PLZ`, not checked out yet), `.claude`. What names `mame/` (LOG.md, tools) names it as a file
   of the repository P8000 (owner 2026-12-21). On GitHub since 2026-12-21 (the one push of the owner's word; the submodule PLZ checked out from
   there).
4. [x] (2026-12-21, checkall ALL OK) `git mv` into the new structure, with the Makefiles, the paths of `host/` and `compare/`. One checkall at the end of the step (owner 2026-12-21:
   what is fixed after a part would move again in the next one); between the parts only quick probes (z8k-emu builds, a corpus runs). The parts, in
   this order:
   - [x] 4a (2026-12-21) The top: `WEGA/host` -> `host/`, `WEGA/compare` -> `compare/`, `WEGA/contrib` -> `contrib/wega/`, `WEGA/CLAUDE.md` -> `CLAUDE.md`,
     `WEGA/src` -> `src/`; `paths.sh`/`paths.py` and the rest of `host/` (checkall copies the files of git), `.gitignore`, `.gitmodules` (`host/PLZ`). `tmp/` (the originals, the
     scratch), `.corpus` and `.matrix` lie in the top of the repository (not in git; moved from P8000, owner 2026-12-21); `$P8000` is gone, `REPO` is the top.
   - [x] 4b (2026-12-21) The frame of the build: `src/Makefile` takes `VARIANT` (default wega) and builds `common/` and `$(VARIANT)/`:
     stage1, lib, stage2 from `common/`, the commands of both, the kernel of the system; install of both; `VDEF=-DWEGA` goes down to the
     Makefiles of the commands. `make check` (first target of `all`): `src/chksys.sh common $(VARIANT)`, no path in both (sh, find, sort,
     comm; tested on the host and under WEGA's sh; the Makefiles of the directories are exempt). The tree builds again only after 4e. For
     4d/4e: the single-file commands stand in `cmd/Make.1` .. `Make.5` with `Make.vars`: the script splits the parts by package; the
     Makefiles of `wega/` reach the libraries and headers of `common/` by `../../../common/...` (WEGA's make: no symbolic links, the paths
     are spelled).
   - [x] 4c The placement as CSV: a script of the tree writes it from the rules above (every file exactly one place) and checks it; the owner looks at it
     before the move.
   - [x] 4d `src/wega`: the packages of WEGA, moved by the script from the CSV; the paths of `compare/*/corpus.py` (CANDIDATES), `coverage.py`, the Makefiles.
   - [x] 4e `src/common`: the rest, by the same script. Done together with 4d (`placement.py move`, then `relink`: a relative path of a Makefile
     is read at the depth where it named something of the old tree, 0 to 3 levels below its directory, and left as it is when one reading still
     holds; scripts are not touched, they are installed as they are). Split by hand: `cmd/Makefile`, `Make.1`, `Make.5`, `.gitignore`, the
     Makefiles of `etc` and `head`. checkall builds `wega/cmd` in its shipped build too. Not checked by checkall: the recon tools of `host/recon`
     (paths joined from parts were turned to `src/common`), `coverage.py` (maps to the old paths inside; needs the install tree of `checkall.sh -b`).
5. [x] (2026-12-21, checkall ALL OK) The old tool chain to `old/`, then the cleaned tools in `src/common` (owner 2026-12-21). Two parts, each ends with a checkall:
   - [x] 5a `old/` complete: a **copy** (no `git mv`: `old/` goes after `v3.21`, the history stays with what lives on in `src/common`) of the compiler
     tree with all `OLD_` switches, the old cas and the old sld; the old libraries (`lib/old*`) and the old headers (`head/oldv7`, `oldcptr`,
     `oldnfile40`); the mixed libraries `libc-vN.a` are made only in `old/` (none any more below `src/common/lib`). One new `old/cc/oldcc.h`
     for all passes, a block per version; the Makefiles name only the version (`-DOLD_V0`). The build (`src/Makefile` stage1, lib, stage2, the
     Makefiles of the commands) takes the old tools and libraries from `old/`; `oldcc.sh`, `oldvar.sh`, `OLDCC*.md` to `old/`; the corpora of the
     old passes name `old/`. checkall.
   - [x] 5b `src/common` cleaned: `cmd/cc`, `cas`, `sld` without the `OLD_` code (`unifdef` with every `OLD_*` undefined: what the shipped build
     compiles today stays); before the commit a `git diff` shows that nothing else went (only `#if`/`#ifdef OLD_` blocks and their comments); the old
     cas and the old sld (`oldcas`, `oldinstall`, `sldo`) go from `src/common`, they are only in `old/`. checkall: cc, cas, sld byte-identical.
     The host ports too (owner 2026-12-21): `host/cc/codgen` (its stale copy `oldcc.h` goes), `host/cc/cparse`, `host/cc/popt` by the same
     `unifdef` (their `OLD_` code is dead: no host build sets a version); the old cas of the host (`host/cas`, `make casold`, the corpus
     `casold`) goes, nobody uses it (checkall's check "cas by vc (the model)" does not need it: its `$T/cas_old` runs the old cas of
     OLDROOT, `lib/old/cas`, under the emulator). The matrix tools (`oldcc.sh`, `oldvar.sh`, `matrixfind.py`, `matrixrun.py`) build in
     `old/cc` and stay in `host/recon`; whether the matrix reads the switches of `old/cc/oldcc.h` right is shown only by a whole
     `oldcc.sh matrix check` (not run in 5a: the old passes were compared byte by byte instead, 51 of 51).
6. [x] (2026-12-21, checkall ALL OK) The corpus format for both systems (`system:`), the corpora declare WEGA (`SYSTEMS = ('wega',)`). The key of an original's result in the store no longer depends on
   the candidates and their paths (CANDIDATES in `corpus.py`, owner 2026-12-21): only what the original's run reads counts, so that moving sources does
   not make the store cold (the move of step 4 did: `corpus.py` of 333 corpora and `corpusrun.py` changed).
7. [x] (2026-12-21, checkall ALL OK) Cleaning up the Makefiles of the commands (owner 2026-12-21):
   - `src/wega/cmd`: the rules of `Make.1` back into its `Makefile` (a few commands: one file is enough); `Make.vars` goes, its variables into the
     `Makefile`.
   - `src/common/cmd`: the parts `Make.1` .. `Make.5` (cut at random) become parts by the directory a command is installed to: `Make.bin` (57
     commands), `Make.usr.bin` (69), `Make.etc` (29), `Make.lib` (1), `Make.usr.lib` (5), each with the rules of its commands and their install lines.
     WEGA's make: 64K for everything it reads, 2500 characters a line, at most 100 names on one left side (today's parts have up to 43 commands and 137
     targets and run); a part is cut further only if WEGA's make under z8k-emu (`make -n -f Make.usr.bin`) ends with "Memory fault". `make NAME`
     keeps finding its part (`.DEFAULT`). checkall: the install tree the same.
     Done 2026-12-21: `Make.bin` (57), `Make.usr.bin.1` (35), `Make.usr.bin.2` (34: WEGA's make said "Cannot allocate memory" for
     one part of 69, 30 KB; 16 and 14 KB are read), `Make.etc` (29), `Make.lib` (1), `Make.usr.lib` (5), written by a script from
     the old parts; an object two parts need (ttytype.o: init, login) has its rule in both. Checked before the checkall: `make -n
     -B -k` gives the same 514 commands as the old parts, the 189 install lines are the same.

8. [x] (2026-12-21) What was left open on the way (owner 2026-12-21: done in 178, before it is closed):
   - [x] a whole `host/recon/oldcc.sh matrix check` with the one header `old/cc/oldcc.h`: measured anew 2026-12-21 (matrix log,
     matrix -j 6, check): the 438 rows of the 19 versions have the witnesses of before, the check is clean; the faults of the matrix tools
     found on the way are in `old/OLDCC_LOG.md` are those of the tables; 438
     rows "the sources of its pass builds changed since 7f6f2e15": the key holds path and sha of every source, the move to old/cc
     changed them; matrixrun takes a header switch out by blanking its #define line (generic, now for all passes). Open: re-key
     the rows (the old passes are byte-identical, 51 of 51) or measure again) a whole `host/recon/oldcc.sh matrix check` with the one header `old/cc/oldcc.h` (in 5a the old passes were compared byte by
     byte instead, 51 of 51); the matrix tools build in `old/cc`;
   - [x] (2026-12-21: run on an install tree of the working tree; it writes host/COVERAGE.md, reads the parts Make.bin ... and their
     install lines; 1197 files exact; the new table differs from the one turned by the move only where that one was wrong: .cshrc in
     src/wega/etc, ex by ccv0a alone, mkstr is a tool of its build) `host/tools/coverage.py` (`host/COVERAGE.md`) in the new tree (it maps to the paths of before inside; it needs the install
     tree of `checkall.sh -b`);
   - [x] the recon tools of `host/recon`: they follow only by their paths (checkall runs few of them). Checked 2026-12-21: every fixed
     path of `host/recon` and `host/tools` is in the tree (the rest are placeholders of their documentation); `regslots/setup.sh`
     builds its scratch cparse from `old/cc` (the experiment needs the OLD_D1S form, gone from `src/common` in 5b) in a mirror of
     `old/`, and reads make from the history under its old path (`16097d04:WEGA/src/cmd/make`); run through.
   - [x] `compare/README.de.md`: the section on the systems and the key of the store (in `README.md`); done 2026-12-21.

After this increment: increment 180 (the release, made in this structure: a test of it), then 195 (the squashed merge, the tag `v3.1-wega`, the quirks as
issues), then 200 (ZEUS 3.21).

## Not part of it

- The release (180); the squashed merge, the tag `v3.1-wega` and the quirks as issues (195); ZEUS 3.21 itself; the split of the kernel into `sys` and `dev`.
