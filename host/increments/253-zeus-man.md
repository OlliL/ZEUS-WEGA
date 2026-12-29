# 253 ZEUS 3.21: the manual pages

## Status

done 2026-12-25 (owner: the pages are taken as they are, without his reading them all). Planned 2026-12-22 (increment 200) as 260; 253 since 2026-12-25 (owner).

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
3. [x] The German pages of WEGA follow the programs that are ZEUS's now: see "The German pages".
4. [x] The owner takes the pages as they are (2026-12-25); the list below stays as a note.

## The German pages

WEGA has pages of its own, in German (506; ZEUS 548). Since 2026-12-22 most programs of WEGA are those of ZEUS 3.21, so a German page may describe
a program that is gone. Nothing is translated before the programs are done, so that each page is touched once (owner 2026-12-23).

To do:
- a German page whose program changed in function is brought up to date;
- a page only ZEUS has, of a program WEGA has too, is translated; WEGA gets no English page: what has no German page has none (owner 2026-12-25);
- this list is kept while the programs come in: every program that enters `CHANGELOG.md` is looked up here.

Done (2026-12-25), each page checked with `host/tools/mancheck.sh`:

- uucp: uucp uux uulog uuname uusend uuclean changed; uustat uuto uupick uusub new.
- Changed to the programs of 3.21: cc scc code cpio ct flow su ed more man whodo whois local putfile sh chkin make gets(1C); df labelit str xq getty mkfs fsck datem
  (M); ulimit(2); crypt ctime (3).
- New, from the page of ZEUS and checked with the source: clear echo last leave time which isrio bcheck 300 450 greek learn prom vtzset (1); ff killall kdb (M);
  ustat(2); aculib dial dm sys (3); acucap acutype checklist motd zsc (5); the games (6); dmalias greek hier mv term termlist (7).
- New, only a pointer (.so) to the German page that describes the program: troff mvt checkcw (1), lp text (M), tzset(3), types(5).
- `usr/lib/whatis`: a line for each new page.

No German page, and none is wanted: the hardware of the S8000 (ct icp mt smd zd (4), icpcntrl icpload reserv reservrc mktape mkmt makenewfs package wbz), crash model.
frec and volcopy follow the decision whether WEGA gets the programs (270).

What the English page says and the program does not (the German page follows the program):

- isrio: prints "n" when no answer comes, not "y". 300: the values of `-d` are tabs, line length, characters (3,90,20), not c,l,t (3,90,30).
- last: `-f FILE`; leave: `+MM`; 450: `-f` (ETX/ACK) are in no page. hangman: seven errors.
- greek: hp and 4014 are named, but the filters are not delivered (neither system). length of dm(3): 257, not 256.
- dial: `=` works with an ACU of a parallel interface only. uucp: the delivered USERFILE allows everything.

Doubtful places (taken as they are, owner 2026-12-25):

- Words chosen without an example in the old pages: Waehlgeraet (ACU), Amtsziffer (dial-out digit), Nebenstellenanlage (PBX), Alias-Vereinbarung, Ausgabe/Stufe
  (release/level in zsc.5), Wuerfelnder and Bank (craps), Lernmodus (quiz -t).
- `~300.1` and `~450.1` keep the names of ZEUS: man takes a leading digit as the section, so the pages are shown with `man '~300'`; the page says so.
- cc(1), scc(1): `-g` and `-W` are described from the source; `-F` is gone from WEGA (owner 2026-12-25: no floating point processor; `#ifndef WEGA` in cc.c).
- hier(7) is written anew for the directories of WEGA, not translated.
- learn(1): written from the program and the list of the courses; the German page of 1988/89 (`learndoc/learn.1` of the owner) was not at hand.
- kdb(M): "on" and "off" are compared without a length in the program (issue #287), the page names them all the same.
- Pages whose options agree with ZEUS's were not read line by line: cas ld sld ranlib plzcg adb csh stty file mount setmnt quot dqueuer nq lpr getfile remote admin get
  prs rmdel cdc acctcom acctcms.

## Decisions

- 2026-12-25 (owner): the pages of WEGA are not compared with WEGA 3.1; new translations and changes of old pages are committed apart, a list keeps the doubtful places.
- 2026-12-25 (owner): WEGA installs German pages only. A missing one is translated from the page of ZEUS, an existing one brought up to the program as it is now.

## Log

- 2026-12-22: planned.
- 2026-12-23: the chapter on the German pages (owner).
- 2026-12-25: moved from 260 to 253, before 255 (owner).
- 2026-12-25: the pages of ZEUS and whatis; makewhatis over the pages gives another file (71 lines), so whatis is a copy as in WEGA.
- 2026-12-25: the German pages: 35 changed, 52 new.
