# 230 ZEUS 3.21: the packages with changes beyond the strings

## Status

done 2026-12-24 (begun 2026-12-23), together with 240. Planned 2026-12-22 (increment 200, stage 3 of the owner).

## Goal

The packages of stage 3 of `host/ZEUSPKG.md` (31 packages, 64 files: other content without a newer SCCS revision) byte-identical with
ZEUS 3.21: what changed besides the strings is found and rebuilt.

## Done when

- Every file of stage 3 exact against ZEUS 3.21; the WEGA build of the same packages as before (or the difference of WEGA kept where
  WEGA changed the program itself: `src/wega` beside `src/zeus`, 178).
- The changelog names what each package changes in function; a bug that ZEUS fixes closes its issue.
- The programs put aside (list below) are solved: each byte-identical, or the owner has decided about it (owner 2026-12-24).

## Read first

- `200-zeus-321.md`; `host/ZEUSPKG.md` (stage 3); `host/SYMPTOMS.md` (a difference to the original).

## Known

- Stage 3 (2026-12-22): plz 11, spell 9, lint 8, pub 5, comm.d, mmt, units, whatis 2 each; adduser, atrun, bcheck, bd, crontab,
  cxref, dump, dumpdir, fsdb, kdb, killall, m4, make, makekey, makewhatis, mvt, quot, ranlib, restor, rmuser, sysgen, tar, timex 1 each.
- Of stage 3 but done elsewhere (owner 2026-12-24): `etc/sysgen` in 250, `usr/lib/whatis` in 253, `usr/pub/voldump` and `voldump.run` in 240.
- "Other content" can be a newer compiler or libc (210) rather than a change of the source: that is measured first (`datemap.py`).

## Steps

1. [x] Per package: what differs (code, data, the libc members, the compiler); the cause.
2. [x] The packages, each with its corpus.

## Decisions

## Log

- 2026-12-22: planned.
- 2026-12-23: the programs of 05/84 are ccvm with the libc of ZEUS 3.21 (LIBC_SYS), those of 11/84 ccvz: with that and the SCCS lines of
  ZEUS mail, find, objhdr, touch, date, passwd, gpasswd, makekey and seven programs of the accounting were identical at once. With small
  changes of the source: mount, umount, setmnt, datem, atrun, file, mkfs, rm, ranlib, newgrp, xargs, gets, code, stty, su, accton,
  acctcms, acctprc2, acctprc1, acctcon1 (one `acct/lib/a.a`; acctcom in `/bin`). 35 files out of OPEN_ZEUS. Issues #613, #614 new; #32, #64,
  #65, #223, #244 closed (ZEUS has them fixed).
  Open, put back (they need a compiler of a mixed state, no new compiler for now): **acctdusg** (inblks: ccvm with OLD_D72), **acctcom**
  (regex.o: the frames of ccv1, the strings padded in front of the switch table).
  Also login (ccvz), getty, init (ccvm) and fsck (ccvz): issue #615 new, #284, #285 closed; UGETTY (WEGA only) is compiled with -DUGETTY,
  ugetty.sh is gone.
  Then df (rewritten: ustat or the super block), at, man, whois, labelit (all ccvm with LIBC_SYS): issues #616 to #618 new, #324, #353,
  #562 closed.
  Then ct, cpio and the SCCS commands of 1984: admin, get, prs, rmchg (rmdel, cdc), val, all ccvm. ct, admin, prs, rmchg hold another
  gets (an empty line returns NULL): `old/lib/oldlibc84`, libc-v22.a. The commands of 01/83 keep the comobj of then:
  `old/lib/oldcomobj`, comobj-v1.a (rdmod.c). Issues #619 to #622 new, #446 closed, #449 commented.
  Then flow (ccvm) and cu (ccvz: cu.c 3.8 of 06/08/84). Issue #398 commented (fixed in part).
  Then remote, getfile, putfile, local: the sources of ZEUS's own /usr/src. local 1.5 of WEGA 3.1 (ccvz, libc-v14.a) is replaced by 1.3;
  libc-v14.a has no user any more (270: may go). Issues #3, #355 closed.
  Then chkin and more (page): ccvm; the regex.c of more by ccv1m (acctcom's regex.o is not of it: frames of v1, strings of vm).
  Then ps and pstat (sccvw, -DZEUS for the kernel's name; the corpora stay on WEGA 3.1, whose kernel their dump is of).
  Then str 1.5 (ccvm; dtr is gone).
  Then sh and rsh (ccvm, <sgtty.h> in defs.h; service.c 2.2: execscr).
  Then csh (ccvm).
  Then adb (ccvm, libz8000; the corpus stays on WEGA 3.1).
  Then the spooler programs dqueuer, nq (lpr) and xq (ccvq; the modules in common, `queuer/xqmod` is gone).
  Then the backends lp, lp_ban, lp_nf, text, text_nf (one source, ccvz, with their symbol tables; libc-v17 has no user any more).
  uucp, uux, uuxqt, uucico, uulog, uuname, uuclean, uustat, uusub and the scripts (2026-12-23): identical; the uucp of System III, built
  three times (07/83 ccv1, 05/26/84 and 05/31/84 ccvm: `src/common/cmd/uucp/stands`); WEGA's uusend, uusetty, L-cmds, SQFILE went to
  `src/wega/cmd/uucp`. The corpora of uucp, uux and uulog ran the original for the steps through `sh -c` until now (INSTALLED).
  ed is put aside, a question for the owner: ZEUS's (11/15/84) is the ed of System V (`@(#)ed.nocrypt.c 1.1`: -p, tab stops of fspec); the nearest
  source is ed.c of Ultrix 3.1 in the unix-history-archive (since 2026-12-23 it may be copied from for commands too, owner).
  Not yet: the other programs of several files.

Zone without TZ (owner, 2026-12-23): WEGA has ZEUS's tzset too, `#ifdef ZEUS` in ctime.c only keeps the two faults of the original (#586, #632);
DSTFLAG 1 in the WEGA kernel (and in z8k-emu); the eight `#ifdef ZEUS` around the emptied TZ in uucp are gone. Corpora of WEGA run with
TZ=EST5EDT, what the libc of the originals takes without TZ. WEGA is not byte-identical in any component any more (owner).

Review of the `#ifdef ZEUS`/`WEGA` with the owner (from 2026-12-23): one after the other, decided and noted here, all done together at the end.
Order: 1 NSIG (adb, ps, pstat); 2 plzcg; 3 uimage; 4 m4; 5 LOAD; 6 adb version; 7 kernel name; 8 user name (su, init); 9 system name in texts
(fsck, fsdb, str, spooler); 10 fse. Decisions:
- 1 NSIG: the include of <sys/signal.h> stands for both systems, the three #ifdef go; param.h of WEGA stays (owner; the double definition is silent, measured).
- 2 plzcg and 5 LOAD: the #ifdef stay, WEGA says U8000 (owner; ZEUS's Z8000 stands in plzcg2d, plzcg3d and LOAD).
- 3 uimage: ZEUS's texts (unix compatible) for both, the #ifdef goes; the host port and the corpus follow (owner).
- 4 m4: unix for both; WEGA defines wega too, under an #ifdef of its own (owner). The man page of WEGA should name both; a case for each in the corpus.
- 6 adb version: the #ifdef stays, S8000/P8000 is the machine (owner).
- 7 kernel name (adb, kdb, ps, pstat, quot, timex): the #ifdef stay, the file is /zeus or /wega (owner). killall (not yet rebuilt for ZEUS) has the name too.
- 8 user name (su, init): the #ifdef stay, the user 0 is zeus or wega in passwd (owner).
- 9 system name in texts (fsck, fsdb, str, summary.c, backend.c): the #ifdef and the texts of WEGA stay as they are (owner).
- 10 fse: not touched, WEGA/VENIX/XENIX are the switches of its author (owner). All decided and done 2026-12-23 (1, 3, 4 changed something).

My own decisions of the night, gone through with the owner (from 2026-12-23), one after the other:
- ed: the ed.c of Ultrix 3.1 in the unix-history-archive may be copied from as the base (owner).
- acctdusg stays put aside (owner): 4 bytes in inblks (OLD_D72 in ccvm); looked at again when another program shows the same.
- acctcom stays put aside (owner): 146 bytes of data of regex.o, a state of the compiler nobody else shows so far.
- texts by system, configuration (L.sys, L-devices, remotelines, queuer config, crontab, holidays, runacct, rc): stays by system (owner).
- texts by system, help and word lists (more.help, spell words.wega/local.wega, news, units, tmac.an): stay by system (owner).
- str: ZEUS's 1.5 for both, dtr stays gone (owner): WEGA 3.1 had neither a command dtr nor its directory.
- local: ZEUS's 1.3 for both (owner); local CMD of WEGA 3.1 was in no manual, whether a PC1715 or A7100 answered it is not known.
- libu8000: the hard links of the plan (178, 200) were forgotten: WEGA gets libu8000.a and slibu8000.a beside libz8000.a, slibz8000.a; disasm(3) and CHANGELOG follow (owner). Done.
- uucp of ZEUS 3.21 for WEGA too (owner).
- the public directory of uucp: /usr/spool/uucppublic on WEGA, made by the build (777), uusend follows, /usr/spool/uucp/uucppublic goes; the ZEUS build makes neither (owner). Done.
- the German manual pages follow in 253, chapter "The German pages" (owner).
- ex, edit, vi, view identical with ZEUS 3.21 (2026-12-23): sleep 0_2 in libc-v23 (the 2 bytes), the order of the commons, xstr twice over the sources (exdebug.c between, exdebug2.c behind).
  The list of libc-v23 had lost freopen and fopen (a replacement of mine): put back.
- ed identical with ZEUS 3.21 (2026-12-23): from Ultrix 3.1 and System III, ccvz -DPWB, the libc of the system. ZEUS's is the one without encryption (ed.nocrypt.c): -x and X
  stay in WEGA, under #ifdef WEGA (owner); their cases: compare/edcrypt, against the ed of WEGA 3.1.
- 300, 300s, 450, greek, which identical (2026-12-23, of 240): Make.usr.bin.3, for WEGA too, as bcheck.
- ex, the corpus on the shipped build: the interrupt in command mode was lost there (isdigit(ATTN) reads in front of the table, issue #633);
  `#ifdef SHIPPED` in ex_vmain.c, ex_voper.c, ex_vget.c. The case `interrupt` waits for the answer to each interrupt now. edcrypt, 300, 300s and
  450 stand in compare/CORPORA.
- clear: Plexus cmd/plx/clear.c with the SCCS line of Berkeley 4.1; ccv1 without -O, the old stdio.h, libc-v4, crt0 3.1 05/09/83 with the old externs. ZEUS has it
  unstripped: identical with its symbols (`ld -X`, the objects under the names crt0.o and cc.7810.o). Its symbols show ctype_ behind stty in libc-v4
  (moved; nice, tee, time, regcmp, chroot, devnm, hyphen, logname, diffh as before).
- last, leave: 4.1cBSD (usr/src/ucb) with the SCCS lines of Zilog, ccvq, the libc of the system. leave: the source as it is. last: Zilog's option -f FILE
  (in no manual), the sentence "FILE begins", <sys/stat.h>; one unused long in the frame. Issues #634 (last -f FILE NAME), #635, #636 (leave).
- Place of the sources (owner 2026-12-24): what is in `src/wega` now stays there; when ZEUS has the same command, ZEUS's always goes to `src/zeus` beside it. Whether anything
  moves to `src/common` is decided only at the very end of the whole project.
- nroff and troff are done (2026-12-24): one source, `src/zeus/cmd/roff`: roff.src 1.123 (System V; found in Ultrix 3.1, `src/cmd/troff/roff`), the changes put into our nroff
  1.115; ccvw, `ld -i`, the libc of the system. troff is no longer that of V7. nroff, troff, nroffv7 and troffv7 of WEGA stay in `src/common/cmd/text` and are built for WEGA
  only (ZEUS has no nroffv7, troffv7). Corpora nroffzeus, troffzeus (the cases of nroff and troff, and their own). Issues #678, #679. With this the list of the night is through.
- crash is done (2026-12-24): 14 modules in `src/zeus/cmd/crash`, base the crash of the Plexus (System III); sccvw, `sld -z`, the libc of the system. New in ZEUS: the
  tables of the segmented kernel, flock, hbuf, pd, the hexadecimal formats, the translation of virtual addresses of a dump by the image of the MMU (seek.c, no version
  string). The corpus reads a small dump made by `compare/crash/mkdump.py`. Issues #668 (popt) to #677.
- frec is done (2026-12-24): System V Release 2 with the seek of the cartridge tape and `-l`; ccvm (ccvw, ccvl the same), `ld -i`. Issues #663 to #667. It reads the tapes
  of `finc` too, which is not on the disks of ZEUS 3.21.
- volcopy is done (2026-12-24): System V 4.9 (PDP-11) with the tapes of Zilog, sccvz, `sld -i -z`; not stripped, so the names are the real ones; scrt0.o from its
  PLZ source with the copyright of 3.21 (scrt0vc.s), sread and swrite (system calls 65, 66) in files of their own. Issues #658 to #662.
- tar, dumpdir, killall, dump, restor, ff are done (2026-12-24): tar ccvm; dump, restor ccvz with `ld -i`; killall and ff segmented (killall sccvw, `sld -z`; ff sccvl,
  `sld -i -z`); all by the libc of the system. ff is that of System V Release 2 with its tables in pieces of a segment (mkseg). Issues #642 to #657.
- next, when checkall is green (order 2026-12-24): tar, killall, dump, restor, dumpdir, volcopy, ff, frec, crash, nroff and troff (all done). What does not become identical is put aside with its
  measurements (no new compiler; a new switch only in vz); acctcom stays put aside.
- 2026-12-24: checkall with the corpora over nroff and troff: only mm failed, the shipped nroff read the compacted macros of the original (`-cm`), which hold
  addresses of its program. Now src/zeus/cmd/roff makes cmp.[nt].[dt].m itself; identical but cmp.t.d.m, which is of another troff in ZEUS too (issue #682).
- 2026-12-24: owner: WEGA gets the nroff and troff of ZEUS too. src/common/cmd/text/Makefile makes src/zeus/cmd/roff with VARIANT=wega; the old sources (roff.d
  n1.c ..., troff.d) are gone (tag `v3.1-wega`), roffv7.d stays. The corpora nroffzeus and troffzeus are now nroff and troff. Issues #439, #563, #564 closed, #612 is #682.
  The old troff (ccv0) and nroff (ccv1m) were witnesses of switches of the old compilers: for them the tag.
- 2026-12-24: owner: what WEGA can use never belonged into src/zeus. nroff and troff (`src/common/cmd/text/roff.d`), learn (`src/common/cmd/learn`) and ff
  (`src/common/cmd/ff.c`) are moved, WEGA gets learn and ff too (both tried there: as in ZEUS). The rule: HOWTO_reconstruct.md, "The place of a program".
  The fixes under -DSHIPPED of the night are taken back but where a corpus fails without them (tar, dump, two variables of frec) or the shipped compilers bring the fault
  (the status of learn's count, the compacted macros of nroff); the issues #654 to #681 without the label.
- 2026-12-24: checkall of a8618bbc: flow of WEGA differed (tables a column narrower by the new nroff: marked); cas, scchain, dqueuer only failed by a lack of
  processes on the host (a trial of mine at the same time).
- 2026-12-24: acctcom identical: no mixed compiler, all of `lib/a.a` by ccvm: `_zregex` with two unused words (as libPW), cat.c with sys/types.h and sys/stat.h in front.
  acctdusg: ZEUS's 1.3 has NAMESZ 9 (a login name of 8 characters). inblks: 12 compilers, 12 source forms, no other text in any acctdusg.c (Plexus, System V): only OLD_D72 in ccvm.
  Measured with it: acctdusg identical; of the 443 calls of ccvm in a whole build only acctdusg.o changes. Without it our acctdusg counts wrong (511 bytes: 517 blocks). Issue #693.
- 2026-12-24: acctdusg identical: OLD_D72 in ccvm (owner: yes, one witness). Build check (`checkall.sh -b` part): 1197 files identical. Corpora of acctcom and acctdusg alone: green on both systems.
  Nothing is put aside any more; open for "done": the one full run at the end of 230 and 240 together (owner).
- 2026-12-24: the one full run for 230 and 240 (1232 files identical with ZEUS 3.21, 0 failed). Four corpora failed, none by a program: cw and checkcw (the step
  parser of corpusrun took the `<` of `-l<` for an operator), nroff on WEGA (tab300-12 is new there: marked, as ZEUS 3.21), uucico `debug` (stack bytes behind a packet). Repaired (b67b175f and the commit of uucico) and each run
  again alone, whole and green on both systems; closed without a second full run (owner 2026-12-24).
