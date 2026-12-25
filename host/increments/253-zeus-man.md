# 253 ZEUS 3.21: the manual pages

## Status

active (since 2026-12-25). Planned 2026-12-22 (increment 200) as 260; 253 since 2026-12-25 (owner).

## Goal

The manual pages of ZEUS 3.21 (548 files: 458 with a newer revision, 18 other, 72 only ZEUS; WEGA alone has 30) in `src/`, each
byte-identical with ZEUS's.

## Done when

- Every page of `usr/man` exact against ZEUS 3.21; WEGA's own pages (`src/wega/man`) describe the programs WEGA has now.

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (the package man).
- `usr/lib/whatis` belongs here too (from 230; owner 2026-12-24): the table of whatis, a line per page.

## Steps

1. [x] Where the pages lie: `src/zeus/man` (English) and `src/wega/man` (German), nothing in `src/common` (no page is the same in both; owner 2026-12-25).
2. [x] The pages of ZEUS (548) and `usr/lib/whatis`: `src/zeus/man`, copied from the root and installed, identical. The `.contents` files are not of this increment (270).
3. [ ] The German pages of WEGA follow the programs that are ZEUS's now: see "The German pages".

## The German pages

WEGA has pages of its own, in German (506; ZEUS 548). Since 2026-12-22 most programs of WEGA are those of ZEUS 3.21, so a German page may describe
a program that is gone. Nothing is translated before the programs are done, so that each page is touched once (owner 2026-12-23).

To do:
- a German page whose program changed in function is brought up to date;
- a page only ZEUS has, of a program WEGA has too, is translated; WEGA gets no English page: what has no German page has none (owner 2026-12-25);
- this list is kept while the programs come in: every program that enters `CHANGELOG.md` is looked up here.

Known (2026-12-23; the names from `CHANGELOG.md`, what the page really says is read only where noted):
- **uucp**: `uucp.1`, `uux.1`, `uulog.1`, `uuname.1`, `uuclean.M`, `uucico.M` are of the BSD uucp that WEGA 3.1 had; no German page: `uustat.1`, `uuto.1`,
  `uupick.1`, `uusub.M`. `uusend.1` stays, but the public directory is `/usr/spool/uucppublic`. `L-cmds`, `uuclear`, `uustart` have no page in either system.
- **str.M**: ZEUS's str 1.5 asks for more (a copy by mail, business name, city), prints with nq. **local.1**: "Not login shell" is new.
- **ctime(3)**: without TZ the zone comes from the kernel (WEGA 3.1: EST); ZEUS has `tzset.3`.
- To be compared with the program, a German page exists: cc scc cas ld sld ranlib yacc, plzcg, adb, csh sh su code stty, mkfs mount(2) umount(2) setmnt
  labelit fsck fsdb df quot, getty init datem, file at man whois rm ct cu cpio flow more timex, xq dqueuer nq lpr, putfile getfile remote,
  admin get prs rmdel cdc, acctcom acctcms; `gets.1C` (in ZEUS `gets.1`).
- **ed.1**: `s/x/y/N`, `-p`, tab specifications, the warnings are new; -x and X stay in WEGA. **300**, **300s**, **450**, **greek**, **which** are in WEGA now, no German page.
- Done: `m4.1` (unix and wega are predefined); `uimage.1` needs nothing for the texts of its messages (a guess, not read).
- **learn.1**: WEGA's learn speaks German (messages, four courses, `lcount`, `newpage`: `src/wega/cmd/learn`); a German page came with the German learn of 1988/89 (`learndoc/learn.1` in the archive
  of the owner), to be compared with the program. No German page for the games (6).
- `disasm.3`: names both libz8000 and libu8000.
- Only in ZEUS (72 pages). Of programs and calls WEGA can get: bcheck checkcw clear echo getNAME greek last learn leave mvt prom reserv time troff vtzset which
  ~300 ~450, ustat(2), aculib dial dm sys tzset (3), acucap acutype checklist motd types zsc (5), the games (6), dmalias greek hier mv term termlist (7),
  crash ff frec kdb killall lp model package text volcopy wbz makenewfs mkmt mktape reservrc (M). Of the hardware of the S8000: ct icp mt smd zd (4), icpcntrl
  icpload (M). Which of them WEGA gets follows from the programs (240).
- Only in WEGA (30 pages), they stay: INTRO.0 bcmp bd copydisk crypt dfilter dos fc format fsc fse getname gets.1C getud gld pburn plz plzcg plzsys putud
  uimage uusend verify isrewcurr.3 fd.4 ud.4 qcv.5 dumpdir.M mlf.M uucico.M (uucico.M describes a program that is ZEUS's now).

## Decisions

- 2026-12-25 (owner): the pages of WEGA are not compared with WEGA 3.1; new translations and changes of old pages are committed apart, a list keeps the doubtful places.
- 2026-12-25 (owner): WEGA installs German pages only. A missing one is translated from the page of ZEUS, an existing one brought up to the program as it is now.

## Log

- 2026-12-22: planned.
- 2026-12-23: the chapter on the German pages (owner).
- 2026-12-25: moved from 260 to 253, before 255 (owner).
- 2026-12-25: the pages of ZEUS and whatis; makewhatis over the pages gives another file (71 lines), so whatis is a copy as in WEGA.
