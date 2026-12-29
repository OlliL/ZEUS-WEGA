# 210 ZEUS 3.21: the compiler and all libraries

## Status

done 2026-12-24. Planned 2026-12-22 (increment 200, stage 1 of the owner). Closed without a full run of its own (owner: when the corpora of the programs moved to the libc of 3.21 pass); the last
full run is that of 230 and 240, after it `checkall.sh -b`.

## Goal

The compiler, the assembler, the loaders and every library of ZEUS 3.21 byte-identical from `src/` (stage 1 of `host/ZEUSPKG.md`:
23 packages, 147 files): first what all the other packages are built with. The frame that compares with ZEUS is 207.

## Done when

- Every file of stage 1 exact against ZEUS 3.21: the headers (`head`), `lib/libc` and the other libraries, `cmd/cc` (cc, scc, cpp, the
  passes), cas, ld, sld, ar, yacc, lex, the files of `lib`; the libraries only ZEUS has (libacu, libdm, libz8000) with their sources.
- The WEGA build is built with them (`src/wega` always with the system's compiler); the corpora of WEGA pass; the old versions of 205 unchanged.

## Read first

- `207-two-systems-frame.md` (how ZEUS is checked); `200-zeus-321.md` (the plan, the decisions about versions and the changelog); `205-wega31-toolchain-old.md`; `host/ZEUSPKG.md`, stage 1.
- `178-final-structure.md`, "Known": what WEGA gives up when ZEUS starts (`libz8000` installed, `libu8000` a link on WEGA).

## Known

- The rules of `host/HOWTO_reconstruct.md` (207: written for ZEUS), above all: the SCCS lines, crt0 stamps and copyright of ZEUS in
  every source, for both systems; `#ifdef` of the system only where the content differs.

- Stage 1 (`host/ZEUSPKG.md`, 2026-12-22): head 92 (81 other, 11 only ZEUS), cmd/cc 10 (9 other: cc, scc, cpp, cparse, scparse,
  codgen, scodgen, popt, spopt; gopt only strings), lib 6, lib/libc 4, libl 3, libPW, libcisam, libcurses, libm, libmp, libscreen,
  libtermlib, liby, libu8000 (libz8000 in ZEUS) 2 each, libp 1; cas, ld, sld, ar newer; yacc, lex strings only; new: libacu (with
  `/usr/acu`), libdm.
- The ZEUS binaries of 1984 do not have the libc string of 09/83 (`datemap.py`): ZEUS's libc is a newer one. ld 05/26/84, sld 08/07/84.
- The update tape (280) brings yet another compiler and libc: the compiler of 3.21 becomes an old version then, as vw does in 205.

## Steps

1. [x] The headers: the ZEUS headers in `src/common/head` (or `src/zeus/head` where WEGA keeps its own; 178's rules of placement).
   Done 2026-12-22: the 62 headers that differ only in comments take ZEUS's text in `src/common/head`; the 19
   that differ in content: WEGA's to `src/wega/head`, ZEUS's to `src/zeus/head` (an installed header cannot carry an #ifdef and be
   byte-identical). Owner 2026-12-22: ZEUS leads, the WEGA binaries need no byte identity: only where the systems really differ
   does WEGA keep its own (sgtty.h: SHOWFD of the floppy driver; the 12 kernel headers until
   250; curses.h until the libcurses is ZEUS's, step 4); stdio.h, segio.h (WEGA's ended in a comment: CHANGELOG), signal.h,
   ssignal.h, termio.h (EXTA 016 and EXTB: 19200 for both in WEGA's siospeed; SSPEED unused) and sys/signal.h are ZEUS's for both, in `src/common/head`. The 11 only ZEUS has to `src/zeus/head`, `sys/pk.p` (only WEGA) to `src/wega/head`; the .contents files of
   usr/include are the frame (270). lint builds the layouts of its libraries from WEGA's header where there is one
   (`HEADW`); mklayout.py reads WEGA's kernel headers from `src/wega/head` first. From here on WEGA is not compared byte by byte:
   checkall installs it, checks the files COVERAGE.md expects and runs its corpora; `release.sh` (the list of WEGA 3.1) belongs
   to the tag v3.1-wega until 270. checkall -b: ALL OK, "176 identical with ZEUS 3.21, 1857 open".
1a. [x] The headers of the tree in every build (owner 2026-12-22: never those of the system that builds, also natively on a
   P8000 or S8000): until now every compile took /usr/include of the root it ran on (WEGA_ROOT, or OLDROOT: links to WEGA), the
   headers of src were only installed. Now every Makefile that compiles has `INC` and `CPPFLAGS = $(INC)` (the built-in rules):
   src/common, src/wega, src/zeus (107): `INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head`, `VARIANT` from src/Makefile;
   old/ (107; the old versions are of WEGA's time, the same in both builds): `INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head`.
   `$(INC)` stands in every call of a compiler (cc, scc, ccvw, the old ccvN ...) before the first file and behind the options of
   the rule: the drivers of WEGA take an -I only before the file it is for (measured: an -I behind the file does nothing; behind
   the files of a link ld gets it), and the first -I wins (measured), so the -I of a rule (old/head/oldv7 ...) comes first; before
   the files of /lib/cpp too. A `cd DIR` in a line takes the way from there; `SRCTOP` is the way to src from the directory make
   runs in, a make in a build directory gets it from its caller (`$(MAKE) SRCTOP=../../$(SRCTOP) -f ../../Makefile`). Made by a
   script once (1368 calls, 106 sub-makes). old/head only where the bytes need it (owner): measured against a build without INC,
   every product of old/ (1471 files) compared, then each header of old/head/wega31 taken away in turn: only stdio.h is needed
   (_NFILE 20: oldlibc data 0_1, libc-v21, slibc-v14, and fdfopen of libPW-v1, which oldlibPW now makes itself from the source
   of src instead of taking the object of src/common/lib/libPW); the other 18 are gone (14 were the same as src/wega/head). Every
   product of old/ is then as before but for the dates in the headers of the archive members; ZEUS: 182 identical as before.
2. [x] libc and slibc of ZEUS: the members by their SCCS lines against WEGA's; new members; the order of the archives.
   2026-12-22, measured: libc.a of ZEUS 181 members (165 as WEGA's, 14 other: getgrent doscan printf doprnt filbuf endopen data
   ctime crypt malloc errlst qsort ulimit Library.SC; new dial, syscon; mpx gone), slibc.a 185 (172 as WEGA's; other printf doprnt
   filbuf data ctime crypt malloc errlst ulimit sprofil Library.SC; new dial, syscon; mpx, chkseg gone); the order of the others kept.
   ZEUS built printf, doscan, getgrent, qsort, endopen of libc.a again with the shipped cc of WEGA (ccvw; slibc.a: sccvl as before),
   data and filbuf with its stdio.h (_NFILE 40); printf, doscan, doprnt, malloc are ZEUS's sources (the versions 0_8, 0_2, 0_9,
   0_7 of old/lib/oldlibc, libc-v14 of local 02/84; the SHIPPED fixes of WEGA kept); ulimit calls 64 (issue #203, fixed in ZEUS).
   Done so in src/common/lib/libc (CCZN, ZH of its Makefile): libc.a 175 of 181 members byte-identical, slibc.a 176 of 185. Open:
   ctime, crypt, errlst (other contents: System V's libc, tmp/sysv/sysv-pdp11_usr/src/lib/libc/port/gen, has ctime.c, crypt.c,
   errlst.c, dial.c; errlst has "Deadlock imminent", "No such segment", "Profiling failed", "QI/O error" more), dial, syscon (new),
   doprnt, malloc, sprofil of slibc.a, Library.SC, the archives (order, headers).
   errlst: WEGA's errlst.c with "Deadlock imminent", "No such segment", "Profiling failed" behind "Result too large" in
   sys_errlist (dev_errlist as WEGA's; System V's errlst.c does not fit): byte-identical in libc.a and slibc.a. ctime of ZEUS (3516
   bytes, WEGA's 2940, System V's 2980 with ccvw) calls ftime as well (the zone without TZ: likely the memory fault of ZEUS's date
   without TZ under the emulator, 207); to be written from the binary.
   syscon (new, the system call 67; libc.a and slibc.a): syscon.s written from the binaries, byte-identical; in the member
   lists after sync.o, mpx.o out of both, chkseg.o out of slibc.a (as ZEUS). crypt of ZEUS (3732 bytes, WEGA's 6114) has no setkey
   (encrypt and crypt only: a reduced version); none of System III, System V (pdp11, R4) fits: to be written from the binary.
   dial (9272 bytes, new; ZEUS's strings: /usr/lib/uucp/L-devices, /usr/spool/uucp/LCK.., "write to acu", "%s: Semaphore failure"):
   System V's port/gen/dial.c is near (it needs string.h, which WEGA and ZEUS lack): to be fitted. Still open of libc.a: ctime,
   crypt, dial, Library.SC and the archive headers (arhdr.s) with ZEUS's members; of slibc.a also doprnt, malloc, sprofil.
   Later the same day: sprofil of slibc.a (r7 in place of r8 and r9) and malloc of slibc.a (calloc keeps int size; its frame 4 bytes
   larger, long spare, an odd form, cause not found) byte-identical; Library.SC of ZEUS in both archives. The archives are made by ar
   (MKAR = shipar.sh) until every member is ZEUS's: the table of arhdr.s held WEGA's headers and sizes, the archive mkar.sh made with
   the changed member lists was broken (the commit 49272c75 did not build: gld found nothing in slibc.a; fixed). Open of the libc:
   ctime, crypt, dial; doprnt of slibc.a (ZEUS 70 bytes more code than doprnt 0_9 by sccvl, the same symbols); then arhdr.s with
   ZEUS's headers and mkar.sh. checkall -b ALL OK.
   ctime of ZEUS: WEGA's ctime.c with timezone not initialized, a table char *tz[24][2] of the zone names by hours west of
   Greenwich, and tzset taking ftime when TZ is missing (issue #586: the index has no bound); byte-identical, libc.a by ccvw,
   slibc.a by sccvl (CCZ).
   dial of ZEUS (new, 2026-12-22): written from the binary on System V's port/gen/dial.c 1.4 (pdp11) with the acucap ACUs
   (getconfig, get_acap, bld_telno of libacu; the capabilities IF, SC, ... as common symbols in dial.o); byte-identical,
   libc.a by ccvw, slibc.a by sccvw (not sccvl as the other members ZEUS made again: SCCW); dial.h to src/common/head
   (the libc is common); issues #587 (AB written to the closed ACU line), #588 (the debug output prints b[0]). The arrays
   cul, cua, lock are not initialized (strcpy of DEVDIR instead); the string of their sizeof stands behind each (cc).
   crypt of ZEUS (2026-12-22): WEGA's crypt.c (V7) with the body of setkey in crypt (key: the block; setkey gone) and encrypt
   without edflag (`register c, i, j, k`); libc.a byte-identical by ccvz (the cparse of ZEUS: OLD_D12B, the statics in the
   .bss); the code of slibc.a is ZEUS's by sccvw/sccvl, but ZEUS has the statics in a .bss segment: no segmented vz, so
   slibc.a's crypt waits for ZEUS's scc (step 3; CCZC = SCC until then).
   State 2026-12-22 evening: libc.a 181 of 181 members, slibc.a 183 of 185 byte-identical. Open: crypt of slibc.a (above), doprnt of slibc.a (848 instructions against 828 of doprnt 0_9 by
   sccvl, the changes spread over the function; perhaps ZEUS's own scc: after step 3); then arhdr.s from ZEUS's archives and
   mkar.sh again.
   The passes of ZEUS (measured 2026-12-22): cpp 17966 bytes (WEGA 16522), cparse 83952 (67520; vz 66740), codgen 79092 (80884),
   popt 26366 (25620), gopt the same but for its strings; their SCCS strings are `@(#)NAME\t1.2  8/27/84 - Zilog Inc` (cparse, codgen
   8/28/84, scan1.c 1.4 9/5/84; corrected 2026-12-22: not gone, only in another form). cpp (2026-12-22): WEGA's source with ZEUS's
   SCCS strings, by ccvz (ccvw the same), ZEUS's headers, libc-v15 (libc.py walk: no gap) and ZEUS's crt0.o: byte-identical; the
   growth of the passes is largely the libc of 1984.
3. [x] The compiler: cpp, cparse, codgen, popt (both systems), the drivers cc and scc; then cas, ld, sld, ar; yacc and lex.
   Done 2026-12-22: cpp, popt, spopt byte-identical with ZEUS (cmp in the tree): WEGA's sources with ZEUS's changes, built by
   ccvz (ZEUS's own cc gives the same objects), linked with the crt0.o of the libc and libc-v15 (libc.py walk; malloc 3.3 of
   old/lib/libc with Zilog's SCCS string, the ZEUS form). cpp: 64 significant characters (buffer, the name compare), the
   hex digits of #if (+10), yylval in yacc's order. popt: isjump (new) in rmove, a call through @rN in isused, memreg,
   jumpsw without d1, conloc/conval/ccloc of 64 and the bss order of ZEUS (z2.h), `t[k].len = sprintf(...)` (issue #72),
   refc++ postfix (twice); spopt `.addr` in switch tables. The host ports (host/cc/cpp, popt) follow; corpora on ZEUS
   (SYSTEM 'zeus', VERSION '3.21'). The models of the old compilers and the test bench were deleted on the way (owner
   2026-12-22: the old passes are done; oldcc.sh keeps the matrix only; checkall without its cas model); the matrix tables
   are out of date since the INC change (matrix check: 125) and are measured again after this bundle (oldcc.sh matrix log,
   matrix). The programs are done (2026-12-23); the loose lib/cnvt.o, scnvt.o, doprnt.o,
   sdoprnt.o of ZEUS too: byte-identical by ccvz, sccvz without -O (cnvt.c unchanged, doprnt.c from the 0_9 of libc.a).
   Full checkall (all corpora, also for the change of corpusrun.py's HOST_ENV) when every pass of cc is ZEUS's: then the shipped C
   compiler is a new one as a whole (owner 2026-12-22); until then checkall -b per bundle.
   codgen and scodgen are ZEUS's, byte-identical (2026-12-22; libc-v15, ccvz, the libc's crt0.o; compare/codgen and compare/scodgen).
   ZEUS 3.21 adds Fortran ENTRY points (-F: the command N, ftab, prolog per entry in r0, fbegin, parminit, regargs), passes
   small structures in registers, reads the symbol table with member offsets per section (rdr), drops
   freopen/lineout/syserr/erflag, has uerror/cerror/werror twice (common.2.5). The last functions were source forms, not the
   compiler (S-REG-ARRAY, S-CALL-MERGED, S-POPT-MOVE 7). Corpora against ZEUS's passes: codgen 958/958, scodgen 956/956
   (rebuild and host port); cparse after it (compare/cparse/progcfg.py prepared: segmented, ZEUS's scodgen with _stkseg frame
   operands needed). table3.c skips the globals of mfile3 (TABLE3): with -DSEG the cparse of ccvz ran out of memory.
   cparse and scparse are ZEUS's, byte-identical (2026-12-22): one source, scparse with -DSEG; segmented programs by sccvz (WEGA's
   scodgen gives the same program) and sldvw -X -i -z -Mt0 -Md1 -Mb1, libc slibc-v15 (slibc-v14 with doprnt 0_4: WEGA's doprnt.c with
   base and val set to 0, by sccvl without -O). codgen and scodgen stay identical with the changed common.2.5 and optim.2.5.
   Their corpora run against ZEUS (shipped build: 1136 of 1136 both, 2026-12-22), findings.json, SYMPTOMS.md and CHANGELOG are
   up to date; new issues #593, #594, #595 (cparse), #591, #592 (awk, error: fixed under SHIPPED). The host port follows ZEUS
   (host/cc/cparse, host/cc/mip); cchain and scchain take ZEUS's cparse, scparse.
   The crash of instk (issue #154) is fixed under SHIPPED (owner 2026-12-22); SHIPPED_FIXED of corpusrun.py lets the shipped build
   have it. Corpora: cparse, scparse 1136 of 1136 (shipped, host), cchain, scchain 1922 of 1922.
   gopt is ZEUS's, byte-identical (2026-12-22): only the copyright of the SCCS strings differs from WEGA's ("Zilog Inc."). Its
   ascii table stays 4500 bytes; since rdr.h had codgen's 6500 the built gopt was not even WEGA's any more, and no check said so
   (nothing of the WEGA build is compared since the increment). Corpus against ZEUS: 1714 of 1714 (built, host). Next: a full checkall, then the drivers.
   cc, scc are ZEUS's, byte-identical (2026-12-22): one program (driver.c 1.4) by ccvw with libc-v15, scc by its name or -Z; the host
   driver follows; corpora against ZEUS with 24 lines more; issues #596 to #598.
   yacc, lex, yaccpar, ncform, liby, sliby, libl, slibl are ZEUS's, byte-identical (2026-12-22): only the copyright strings differ
   from WEGA's (crt0.list too). Corpora against ZEUS: yacc 18 of 18, lex 20 of 20 (built, host).
   ar is ZEUS's, byte-identical (2026-12-22): the code of WEGA 3.1 by ccvm (ccvl the same), the crt0 of 05/28/84, linked with the
   libc.a of ZEUS 3.21 itself (LIBC_SYS of Make.vars), the first program that is.
   sld: byte-identical (2026-12-23), by sccvw, slibc.a of the system, crt0 of 08/07/84; the spares of WEGA's source gone; ld.c 3.10,
   symbols.c 3.5, copyname.c 3.3: names in entries of 14 bytes, liblist of 2048 bytes with a check. Corpus 147 of 147, host 132 of 132.
   slibc.a: byte-identical as a file (2026-12-23): doprnt 0_9 of slibc.a is the nonsegmented form (fldone, the sign at fin:, the
   float arguments), by sccvl; not ZEUS's own scc. seg/arhdr.s from ZEUS's archive, mkar.sh for both libraries.
   ld: byte-identical (2026-12-23), by ccvm (ccvl gives the same), LIBC_SYS, crt0 of 05/26/84; the plain putc of ZEUS's stdio.h,
   swapsegt of the libc, enter of symbols.c 1.9; ld.h without its 36 `int f();`. The frames by the names of the locals (SYMPTOMS
   S-FRAME-SIZE 9). Corpus against ZEUS 172 of 172 (built, host).
   cas: byte-identical (2026-12-23), by sccvz (its scodgen with OLD_D6Z, new), libc slibc-v15, scrt0 of the system; `^C`, the tokens one higher,
   the checks of r0 and rr0, names in entries of 14 bytes. The host port follows: corpus against ZEUS 1208 of 1208. The cas of WEGA 3.1
   stays in old/cas. Issue #600 (.addr with three expressions) found on the way. The corpus of the shipped build: next full checkall.
   Full checkall c211full (2026-12-22): all but five corpora pass: cparse, scparse (still WEGA's passes), vls (unstable under
   load), awk x-re-bad (issue #591) and error empty (issue #592), both undefined in the original and other in the shipped
   build since it has ZEUS's libc.
4. [x] The other libraries; the new ones (libacu, libdm). Where a program of `src/common` needs a library of WEGA 3.1 that ZEUS
   changes (libm, libtermlib, libcurses, ...), that library becomes an old version first (205 step 5, moved here).
   Done 2026-12-23: libm, libmp, libp, libcisam, libscreen, libtermlib (both forms, eleven archives): only the SCCS lines differed, and
   in libcisam the copyright (WEGA wrote x over it). libPW: byte-identical by ccvl, sccvl (05/26/84); that of WEGA 3.1 is
   old/lib/libPW-v2.a (get, what, logname). libcurses, slibcurses: byte-identical by ccvl, sccvl (newwin.c: ccvz, sccvz), `curses.h` common. libacu, slibacu with
   /usr/acu (acucap, acutype): written from the binary, byte-identical by ccvl, sccvl. libz8000,
   slibz8000: byte-identical by ccvw, sccvw without -O; the libu8000 of WEGA 3.1 is old/lib/libu8000-v1.a (adb). libdm, slibdm (03/83, 01/83):
   written from the binary, byte-identical by ccv1, sccv1; issues #605 to #608.
   Full checkall c220full (2026-12-23, state 630d164b): 206 files identical with ZEUS 3.21, every corpus but yacc passes; yacc: the
   padding of negative numbers in the slibc of ZEUS 3.21 (issue #609), corpus and host port follow the shipped build, 18 of 18.
5. [x] `src/common` is on vw (205 step 6): a package goes to the system's compiler and libc where ZEUS built it anew (measured against
   ZEUS); `src/wega` is always on the system's.
   `src/common`: done by 230 and 240 (every program has the compiler and the libc that give ZEUS's bytes). `src/wega/cmd` (2026-12-24): tar, dump, dumpdir, restor link
   the libc.a and crt0.o of the build (LIBC_SYS, CRT0_SYS), no longer those of the root the tools run in (WEGA 3.1); these binaries pass their corpora on WEGA. uucp (uusend, uusetty)
   and learn (lcount) are on ccvw on purpose. getud, putud, bcmp, bd too (2026-12-24, owner; the rules that patched the name
   of a scratch file are gone; corpora of WEGA 17/17, 21/21, 11/11, 8/8). format, copydisk, verify, pburn, doscopy
   (all versions), dfilter and fse (slibc, slibtermlib) followed (2026-12-24, owner): every corpus of WEGA passes with the new binaries (16 programs), `make shipped` gives the same programs as before but the
   name of an object in the symbol table. The shipped build is on the system's compiler and libc everywhere.

## Decisions

- 2026-12-23 (owner): step 4: a new switch only in an existing compiler (in practice vz), after the source forms are exhausted; no new
  compiler: such a library is put back and written down.

## Log

- 2026-12-22: planned.
