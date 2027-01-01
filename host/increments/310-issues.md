# 310 ZEUS/WEGA 3.3: the issues on GitHub

## Status

done 2026-12-29: the full run green on 812e2cce3; every issue still open has `version:4.0`, stands in 318 or 350, or stays by the word of the owner.

## Goal

As many as possible of the open issues of github.com/OlliL/ZEUS-WEGA are fixed for 3.3, in both systems (SRC-13). 2026-12-25: 694 open, 58 of them with `fixed-in-shipped` (most of these close with 300).

## Done when

- Every open issue without the label `version:4.0` (those are for `zeus40`, owner 2026-12-28) is fixed and closed (ISS-3: on both systems, with its line in `CHANGELOG.md`) or has a word of the owner why it stays.

## Steps

Order of the owner (2026-12-28): the compiler first, because a fix there can change every program; behind each of the steps 2 to 6 the full run (CHECK-4), then a pause: `zeus40` merges.

1. [x] The issues sorted (742 open on 2026-12-28; 75 closed that 300 to 308 have mended or that spoke of files that are gone; 667 open): `310-inventory.md`, by step and weight. Its last chapter, "Stays as it is", waits for step 7.
   Dead code goes out of the source when its program is worked on in its step.
2. [x] The compiler and the tools.
   - 2a. [x] What makes code: cparse, codgen, gopt, popt, cas, ld, sld; issue #760 is the first. Then `nativebuild` of both systems (the new compiler compiles itself).
   - 2b. [x] The others: as, plz, nm, strip, yacc, lex, lint, ...
3. [x] The libraries.
4. [x] The kernel (not #834, the names that agree in their first 8 characters: mended in ZEUS/WEGA 4.0, branch `zeus40`; owner 2026-12-28); at its end the boot of both systems in MAME (CHECK-13), from disks without a parent image (292, Log).
5. [x] The commands that can lose data: tar, dump, restor, cpio, volcopy, doscopy, ...
   - [x] DOS disks: doscopy, doscp and the others (9c951c74a)
   - [x] archives: cpio, tar, volcopy, frec, labelit, dump, dumpdir, restor (697e2f3b7)
   - [x] file systems and disks: fsck, fsdb, mkfs, ff, samkfs, sawbz, ... (dc824ac10)
   - [x] SCCS, passwd and the rest; with #765 also the year 2000: #841, #683; with it `pburn` 2.6 instead of 2.1 (owner 2026-12-29)
   - [x] checkall -b, then the one full run (CHECK-4), 2026-12-29: all corpora but find and mm, whose recorded results were wrong; both green on the same build after that
6. [x] The other commands, package by package; a part of its own, with its run and pause, when they are too many.
   - [x] first #393 (owner 2026-12-29): the kernel counts the transfers of each disk (`hpstat`), on both systems, and `timex` prints them; what is wanted and its proof in MAME: the comment in the issue
   - [x] 6a, 6b, 6c, 6d, 6e, 6f (2026-12-29): the packages of the inventory, committed one by one; what waits has the label `needs-decision`
   - [x] 6g games, learn
   - [x] 6h the rest; the full checkall that was released: 9 corpora red, each by a change that was meant (od, regexp.h, getNAME), recorded again and green on that build (2026-12-29)
7. [x] The 42 issues with the label `needs-decision` gone through with the owner one by one ("Step 7" below): closed as they are, or mended in step 8.
8. [x] What step 7 decides to mend; then `checkall -b` (it also covers 6d1dfd139, the last change of the kernel, which is behind the full run) and the corpora concerned; a full run only when the owner releases it (CHECK-4, CHECK-14).

For each fix: the case in the corpus that shows it (CORP-4), the host copy (CC-11), the changelog.

## Step 7: the agenda

None of these is closed or mended before the owner has said so (owner 2026-12-28). What is proposed is only a proposal; the issue has the details. An issue closed as it is gets the reason as a comment, and no line in the changelog when nothing was changed.

**A. To decide, nothing in the sources at hand settles it** (first)

| Issue | The question | Proposed |
|---|---|---|
| #638 | `nroff -morg` reads `/usr/lib/macros/org`, which is in no source at hand; PWB/UNIX 1 has the older `orgcmacs` | take `orgcmacs` of PWB, or remove `tmac.org` |
| #708 | `nroff -mz` reads `/usr/lib/mz`, whose files are in no source at hand | remove `tmac.z` |
| #831 | `plz m.p` leaves `m.o` behind, the line meant to remove it never does | remove it, as `cc` does |
| #768 | sh: which status has a pipeline? System III and Plexus do the same as we; the manual does not say | stay with System III |
| #457 | libp of Zilog: TRUNC, DELETE and OPEN with mode 3 do nothing | open: leave them, or give them what their names promise |
| #22 | libscreen: three empty functions; screen(3) says that they are not implemented | leave them |
| #186 | cparse: the last bit of 4 of 3007 floating constants is not the nearest | leave it |
| #208 | dc: a register from 0241 on is an array; bc needs that | leave it |
| #434 | SEND: the protocol differs from the handbook COMM; without the monitor of the emulator nobody can say which is right | leave it |
| #460 | as: a statement number has four digits in the listing, a true comparison is %00FF; the port in `host/PLZ`, a repository of its own, does the same | leave it |
| #471 | `plzcg -s` leaves out the record of the section LOCAL_STACK; `uimage` and `plzld` cope | leave it |

**B. Behaviour that is meant, or that of the source it comes from** (proposed: close as it is)

#224, #243, #272, #310, #312, #320, #334, #361, #399, #481, #491, #566. A sentence on most of them: `310-inventory.md`, "Stays as it is"; on #312 and #566: the last comment of the issue.

**C. Notes about the originals, nothing to mend** (proposed: close as they are, in one go)

#72, #90, #104, #115, #128, #130, #132, #138, #142, #143, #157, #159, #180, #183, #196, #339, #344, #346, #352.

**Not on the agenda, decided already:** #247, #248 (8-bit software, stay for now), #262, #268 (the copy protection of `fse`, stay), #812 and #818 (318), #585 (the release on a Mac), #758, #759, #834 (4.0).

## Decisions

Step 7 (owner; "step 8" = to be mended there):

What counts for each issue is not only what a user notices: also odd forms in the source, dead code, speed and memory (owner 2026-12-29).

| Issue | Date | Decision |
|---|---|---|
| #638 | 2026-12-29 | step 8: `tmac.org` is removed, from ZEUS and WEGA |
| #708 | 2026-12-29 | step 8: `tmac.z` is removed, from ZEUS and WEGA |
| #831 | 2026-12-29 | step 8: `plz` removes the object file it made from the only source file, after a link without an error, as `cc` does; never an object file of the user; `host/plzdriver` too; cases for `m.p` and `x.o` |
| #768 | 2026-12-29 | step 8: `sh`: the status of a pipeline is that of its last command, also for `if` and `sh -e` (away from System III, meant); a sentence in both pages sh(1); cases with a front command that fails before and after the end of the last one; the corpora of `diffmk` and `LOAD` looked at |
| #457 | 2026-12-29 | step 8: `LuTable` of libp gets 20 words, a case with unit 19 in `compare/libp`; TRUNC, DELETE and OPEN stay (OPEN 3 and DELETE are as the handbook "Dienstprogramme Band A" describes them) |
| #22 | 2026-12-29 | stays: screen(3) says that `scrolf`, `scrolb` and `pageback` are not implemented, no program of the tree calls them; closed |
| #186 | 2026-12-29 | stays: at most the last of 53 bits, and a constant has the value `atof` gives for the same text; closed |
| #208 | 2026-12-29 | stays: `bc` keeps its arrays in the registers from 0241 on, System III has the same limit; closed |
| #434 | 2026-12-29 | step 8: `SEND`: the third argument is the end address, the file is N_MAGIC1 (send(1), COMM 5.2.1, the monitor MON16 of the P8000: `firmware/MON16/p.ldsd.s` of the repository P8000); what it does today (n-1, X_MAGIC1) stays under the name `U8SEND`, a link, the name decides; cases for both, a sentence in both pages send(1). 30 bytes and the check sum are right |
| #460 | 2026-12-29 | the two points left stay (four digits of a statement number in the listing, %00FF for a true comparison); step 8: the line in `CHANGELOG.md` for what is mended already, it is missing; then closed with `version:3.3` |
| #471 | 2026-12-29 | stays: the source leaves the record out on purpose with `-s`, `uimage` and `plzld` cope; closed |
| #224, #243, #272, #310, #312, #320, #334, #361, #399, #481, #491, #566 | 2026-12-29 | group B: stay, closed; the reason of each in its issue |
| #72 | 2026-12-29 | stays: a note on how `popt` works, no fault; closed |
| #90 | 2026-12-29 | stays: `sld -M` goes by the name of a file without its directory; closed |
| #104 | 2026-12-29 | stays: `cc`, `cas` and `as` fill the data up to an even size, `ld` never gets an odd one from them; closed |
| #115 | 2026-12-29 | stays: the format of a segmented file, described in `host/KNOWLEDGE.md`; the fault was in our tools and is mended; closed |
| #128 | 2026-12-29 | step 8 (first closed, opened again): `structsz` of codgen becomes `unsigned` (it counts words), `%u`; host copy too |
| #130 | 2026-12-29 | stays: the table `indope` has the form of System III; closed |
| #132 | 2026-12-29 | step 8: `p->in.type += PTR;` in `codgen/tr3.c` (member) and `cparse/trees1.c`, `INT` for the 4 in `bcon`; host copies too; the compiler corpora must stay as recorded |
| #142 | 2026-12-29 | step 8: `rweight` as `char [8]` (only r0 to r7 are looked up), the macros `D2PK`, `D2PN`, `D2LPN` nobody uses go, the comments at their place (`codgen/regallo3.c`); host copy, `KNOWLEDGE.md` |
| #138 | 2026-12-29 | step 8: `reclaim` in `codgen/allo3.c`: `if` for the `switch` with one case, no `return;` at the end; host copy too; the fault itself was mended with #74 (eff76fede): see that the changelog names it |
| #143 | 2026-12-29 | step 8, one commit with #138: `reclaim` without the copy of the operator to `want`, six places in the list of the results (five and the end); host copy too |
| #157 | 2026-12-29 | step 8: `cparse`: out go `argdebug` and its calls, `bssgap1`, `bssgap2`, the declarations nobody uses in `mfile1` (`memtop`, `memcur`, `brkflag`, `cflag`, `hflag`, `exdcon`, `calloc`; each looked up once more in the generated parser) and the comment on the order of the variables; host copy; changelog, `version:3.3` |
| #159 | 2026-12-29 | stays: the last `#` of an `ldm` is the right one, the source is plain; closed |
| #180 | 2026-12-29 | mended with 93d620915; step 8: `sfld8`, `sfldb`, `sfldc` of `cparse` get names that say what they hold, `putsym` without the bare 22 and 499 and the double `s_tag`, `taglist` defined once; host copy; changelog, `version:3.3` |
| #183 | 2026-12-29 | the code stays, only `+` and `[]` come there; step 8: a comment in `convert` that says why the operands may change places, with #132; closed |
| #196 | 2026-12-29 | step 8: `u.s` for `cas`, `_u ::= <<62>>%F400;` as in the kernel of ZEUS, `mku.sh` and its paragraph in `uts/README.md` go, `u.o` stays a file of its own (sysgen); measured: code and data of the kernel the same, only the symbol table differs; changelog, `version:3.3` |
| #339 | 2026-12-29 | mended with 923b8d19c; step 8: `mip/common`: the cases of `szty` that only give the 1 of its last line go, the comment of `tbytes` says that float and double are not for it; host copy; changelog, `version:3.3` |
| #344 | 2026-12-29 | step 8: the text of the debug print becomes `// quads after aliasm`; host copy; changelog, `version:3.3`. New issue #865 for 318, before #818: bare operator numbers and address arithmetic in `gopt` |
| #346 | 2026-12-29 | step 8: `x7142`, `xa0dc` and the old comment of `gdata.h` go, one case for the options -1 to -5 in `init2.c`; new issue #866, in step 8 too: a file that cannot be opened ends `gopt` with a message, not a memory fault, with a case; host copies; changelog, `version:3.3` |
| #352 | 2026-12-29 | the 64 KB of a table stay, closed; step 8: a sentence in both pages cc(1): a very large function is compiled without optimization, with a message. New issue #867 for 318: `tabavail`, the limit of 1000 temporaries |
| #481 | 2026-12-29 | reopened after a second look at the 19 issues closed before the owner named speed, memory and source form as measures (the other 18 stay closed): step 8: the plot code of `prof` goes, `-v` and the numbers are passed over in silence |
| #869 | 2026-12-29 | new, step 8: `newgrp` starts `/bin/csh` for an empty shell field, as `login` does; passwd(5) of both systems put right |
| #870 | 2026-12-29 | new, step 8: `sccsdiff` removes its temporary file before each file, ends with 1 when a version is missing |

- 2026-12-29 (owner, for step 6 without him): first the four issues with lost data, then 6a to 6h. The manual decides what is right, else the source it comes from; when neither helps, the label `needs-decision`. A small fault found on the way is mended with
  an issue of its own, a larger one goes to 318. `checkall -b` and the corpora concerned after each package; one full checkall at the end of 6h is released, a red corpus is then mended and run alone. `fse`: #262 and #268 (the copy protection) stay as they are, its other faults are mended.
  `learn`: `lcount` is added, the modes are put right, the objects made anew by our compiler (#681, #691, #692).
- 2026-12-28 (owner, for `zeus40`): issue #760 (`scc` stops at the assignment of a structure through a register pointer) is among the first to be fixed: `zeus40` then takes back its two ways around it in the network code (`in_control()`, `tcp_respond()`);
  so does `zeus33` with its own in `tty.c`.

## Log

- 2026-12-25: planned.
- 2026-12-27 (owner): the corpora are gone over once more behind the fixes, in an increment of its own (315).
- 2026-12-28 (owner): the order of the steps, the runs and pauses between them; the sorting begun.
- 2026-12-28: the sorting done from the text of the issues; those that blame an old compiler or library were measured with the systems of today: #74, #668 and #706 still show, #150, #187, #351, #756 and others are gone (of #362, xargs, only the wrong test of the status; the rest of it stays open).
- 2026-12-28 (owner): "stays as it is" is talked through only behind step 6, issue by issue (step 7); until then the label `needs-decision`.
- 2026-12-28 (2a): #760 fixed, with it #785 (`m = *m.p` copied to the wrong place, in all compilers so far); the ways around #760 in `sld/ld.c` and both `tty.c` taken back. Seen beside them and to be looked at with gopt: with `-O1` and more a value
  kept across the store of a structure is wrong, and some of the test programs stop codgen ("illegal bsize type", "register jam", "reclaim dest reg not free").
- 2026-12-28 (2a): `nativebuild` of both systems: every program the same as from the host tools.
- 2026-12-28 (2b): ld, gld, nm, strip, size, yacc, lex, lint, uimage, plz, plzsys, plzcg, as. plzsys and plzcg give the results of their C99 ports now, without an exception. Left for step 7: #471 (`plzcg -s`, a section record missing), #831 (plz),
  and of #460 (as) the four digits of a statement number in the listing and the value of a true comparison (%00FF): the port in `host/PLZ`, a repository of its own, does the same.
- 2026-12-28: the full run at the end of step 2 (edda7ce4c): nine corpora with other results, all looked at: eight meant (the mended compiler, the warnings of sld), one a fault of backgammon (#833), mended and recorded again with 2a69307b2; both
  systems built again, only backgammon differs from the full run (CHECK-14). `nativebuild` of both systems from that build: every file the same but the dates in the kernel and in two macro files, and leftover bytes in the data of adventure.
- 2026-12-28 (3): the libraries: 53 issues mended and closed, four of them found on the way (#835 to #838: `%g`, `putc` on a stream open for reading, `fmin`, `%l` with an unknown letter); `awk`, `units`, `acctmerg`, `adb` recorded again for the new form of `%e` and `%g`.
  Left for step 7: #22 (libscreen), #186 (cparse, the last bit of a constant), #457 (libp). checkall `-b` with ff91a2956 and 056fb0220: ALL OK; 6da48647a (printf, errno.h) came behind it.
- 2026-12-28: the full run at the end of step 3 (f43b02400): three corpora with other results: prof and fc hold programs linked with the new libc (recorded again), wump had a chance exit status (#685, mended with 47d0b9632); both systems built again, only wump differs
  from the full run (CHECK-14).
- 2026-12-29: step 4, the kernel: cae7a1fab to cedc2ba10 mend #56, #192, #193, #194, #476, #492, #709 to #713, #715 to #718, #721, #728, #733, #734, #735, #741, #753, #766 and two found on the way, #839 (`fppinit`) and #840 (`/dev/rlp`); #637 in part (the address of
  ulimit(3); whether the limit is enforced is for step 7). #714 came with the update. A new corpus, `kern`, calls functions of LIB1 and LIB2 as built. checkall `-b` 33r ALL OK, the corpora concerned as recorded (adb, crash, kern, login, pstat, sysgen after it).
  In MAME WEGA boots (11 of 11 commands) and ZEUS boots to the login; there `cc`, `scc`, floating point, `ulimit(3)` and `setuid(65000)` give what they should. **Not proven by a run**, only read in the source: #709, #710, #711, #712, #713, #715, #716, #717, #718, #741, #766, #839 and the paths of the errors in #721 (no corpus can call them, the boot does not show them).
  Left: the issues are to be closed on GitHub with what really proves each; #247 and #248 (the source of the 8-bit software is in the repository P8000) for step 7; #637: no limit is enforced (owner 2026-12-29), the page of ZEUS says so now; the full run.
- 2026-12-29: the 25 issues of the kernel closed, #714 too. The full run at the end of step 4 (60b0688fa): not green, two failures, none of the kernel. The emulator's tests trace and ublock had the old offsets of struct user (6ecb780ed; 4 of 4 hold). dqueuer, case
  device-missing (WEGA): the second try did not come within the 60 s the case waits; as recorded 13 times out of 13 afterwards, also ten side by side. Its cause is not proven; a possible one is in the source: a signal between `if (again)` and `pause()` in the main loop of (#842)
  dqueuer is lost. All other corpora as recorded; the programs are those of the build 33r, only the page ulimit(2) differs.
- 2026-12-29: step 6: 6a to 6h. The full run at its end: the first start stopped before the corpora, because the files that are new (`hp`, `4014`, their pages, `lcount` of ZEUS) were in no list; they stand on the floppies, the tape and in the lists now, `dirname` is a file of its own there (824fcfd46).
  The second: nine corpora red, all by changes that were meant (#392, #376, #408), recorded again (ae3d0f0f2) and green on the same build.
- 2026-12-29: #393 once more (owner's comment: counting costs too much): `clokint` looks once whether a disk is at work, no loop (6d1dfd139). Measured with `host/perf` of `zeus40` in MAME: its share in the test cpu 3.3 -> 1.8 % on WEGA, 2.3 -> 1.4 % on ZEUS.
  The corpora that read the kernel are as recorded. Not run: the drivers md and zd of ZEUS.
- 2026-12-29: step 7: the 42 issues gone through with the owner, one by one in the groups A and C; the decisions are in the table and in the issues. New: #865 and #867 (318), #866 (step 8).
- 2026-12-29: step 8: everything the table marks with it is mended (commits ee0fb2044 to b440d3d9d), with cases for #434, #457, #768, #831, #866, #869, #870. The passes of the host before and after the change: 8970 runs on 345 files, all the same; the corpora of cparse, scparse, codgen, scodgen, gopt as recorded.
  `checkall -b` green; the tape of ZEUS made and held against the tree. New: #871 (codgen, a missing symbol file), open. A change of `sh` reaches every script with a pipe: no corpus but those of sh, diffmk, sccsdiff and LOAD has run with it.
- 2026-12-29: the open issues gone over: #758, #759, #834, #868 have `version:4.0`; #812, #818, #865, #867 are in 318; #247, #248, #262, #268 stay (owner); #585 stays open until the owner has a Mac (350); #871 is closed after the full run.
  #822 (z8k-emu) is not in the changelog: a tool of the host (ISS-3, owner 2026-12-29).
- 2026-12-29: the full run (CHECK-4) on 179151795: all corpora but two. `make`: x-commands, the status of `nosuch | cat`, meant (#768), recorded again. `ccrun`: `loop` with `-O3`: gopt read the vector f18 of a new loop header through the null pointer (#872);
  it had stayed hidden while the code of gopt ran over into a segment 0, and the change of #866 made it fit. Mended (1809f4a58), the corpus of gopt runs without `machine: segment0`; 2220 runs of the native pass on 346 files, `-1` to `-5`: as the host copy, no fault.
  Then the merge of `zeus321update`; dqueuer, nq, xq recorded again (their new lines count as steps). gopt, ccrun, make, dqueuer, nq, xq green alone. `checkall -b` on 7cb73cebc: against the install trees of the full run only `/lib/gopt` differs, in both systems.
- 2026-12-29: the full run once more (CHECK-4, owner), on 812e2cce3: ALL OK, all corpora as recorded, the installed files as in the lists. 310 is done.
- 2026-12-29, after the full run: both systems booted in MAME (CHECK-13), with 6d1dfd139 and the `u.o` of `cas`: `cc -O`, `scc -O`, `timex` with the disk counters right. WEGA: `gopt` ended with "Memory fault" at once, `cc -O1` to `-O5` failed: linked with `-Ms63` by the `sld` of the system
  (since 38641872a) it has a table entry for the stack, which the kernel cannot take (#873, open: the decision of the owner). `gopt` is linked with `-z` now (2b47819a7): `-O1` to `-O5` run in MAME, corpora gopt and ccrun green, `checkall -b` green, only `/lib/gopt` differs from the full run.
  On ZEUS `gopt` is a package of the tape; it was not run there. No corpus shows such a fault: z8k-emu starts a program the kernel does not.
- 2026-12-29: #873 mended in the kernel (owner; 5260bb1c9): `getxfile` passes over the table entry of the stack, an empty entry gets the size 0. Both kernels booted in MAME: `cc -O1` to `-O5`, `scc -O1`, `-O3`, `-O5` right, on ZEUS with the package gopt too; a program linked with `-Ms63` runs. The stack in another segment
  than 63 or 127 (`-Ms45`, `-R9`) is not possible, 63 stands in the assembler parts of both kernels; `sld(1)` says so now. `checkall -b` green; against the full run differ `/lib/gopt`, the kernels, `LIB1` and `sld.1`. Green alone: gopt, ccrun, kern, crash, kdb, adb, ps, pstat, killall, whodo, timex, sysgen, sysgenzeus, man.
- 2026-12-29: #821 opened again (K5JB in zeus40) and mended (da2dd317a): a structure defined behind a member of its name; a tag with the name of a member of the same structure crashed the host cparse. All other files of both systems stay byte for byte. Full run (CHECK-4) on da2dd317a, with #873 and `gopt`: ALL OK, 399 corpora as recorded.
