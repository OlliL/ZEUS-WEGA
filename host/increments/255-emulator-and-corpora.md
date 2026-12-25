# 255 Extensions of the emulator and of the corpora, collected; the coverage on ZEUS 3.21

## Status

open (after 253; planned 2026-12-24, owner). **Entries are added all the time**, by every increment that meets one; the work is done here in one go. It is for ZEUS 3.21 what
`175-corpora-completeness.md` (method, phases A and B) and `176-missing-devices.md` (devices) were for WEGA 3.1.

## Goal

- One list of what a corpus cannot test today because the emulator (`host/z8k-emu`), the runner (`host/recon/corpusrun.py`), a model or a tool lacks a function; it is built together.
- The coverage of the corpora measured again, on the programs of ZEUS 3.21: the branches that are new with 3.21, and the corpora without a measurement.

## Rules

- An entry names: what is missing, the program and the branch of its source (or the case) that waits for it, and how it was found. A guess is marked as one.
- The reason why code is not reached stays in the program's `findings.json` (`coverage`, `covnotes.py -r`); it names "increment 255" when it waits for an entry here.
- What stops the current work, or makes a result wrong (not only missing), is not collected but repaired at once.
- A decision against an entry stays here with its reason.

## How it is measured (175)

- `host/tools/corpuscov.py [-s zeus|wega] BUILD OUT [NAME ...]` (zeus is the default): every corpus on the original alone with `Z8K_COVER`; counted are the instructions of the program's own modules, `OUT/NAME.funcs` lists for each function
  what is not reached. BUILD is the tree of `checkall.sh -b` with `CHECK_KEEP=1`. All corpora took 35 min for WEGA.
- `host/tools/covnotes.py OUT [NAME ...]` takes it into `compare/NAME/findings.json`; `-r NAME 'REASON' [FUNC ...]` sets a reason, `-l` lists what has none.
- Limits: code of the shipped build only (`#ifdef SHIPPED`) is not counted.
- State: 72 % at the start of 175, 87.5 % at its end (WEGA 3.1). In `findings.json` today: 273 programs, 49889 instructions not reached, each program with a reason (measured 2026-12-21 and before,
  on the programs of WEGA 3.1). But 221 of them (39540 instructions) have one common reason: above the aim of 80 to 90 % of a program (owner
  2026-12-20), the rest not looked at function by function. Whether that aim holds for ZEUS too is the owner's decision in phase 1.

## Phases (175: the emulator first, because every change of it or of the runner makes the store `.corpus` cold, about 2 hours)

0. [x] The tool: corpuscov.py measures the system asked for (`-s`; its root, COVERAGE_ZEUS.md, `corpusrun.py -s`). [x] The measurement on ZEUS, all corpora (2026-12-25, below).
1. The list: go through the reasons in `findings.json` and what the measurement shows as new; complete the tables below, sorted by the instructions an entry opens. The owner decides what is built.
2. Phase A: all changes of the emulator, the models and the runner, each with a test of the emulator (`host/z8k-emu/tests`), tried with the corpora concerned; one cold checkall closes the phase.
3. Phase B: the cases, the corpora with the lowest coverage first. Each function not reached gets a case or a recorded reason; one commit per package. The emulator and the runner are not touched;
   what is missing is collected for one more change at the end (as B5, B6 of 175).
4. Measure again, `covnotes.py`, checkall.

## Chosen by the owner (2026-12-25)

Phase A, all in one go, before the next checkall:

- [x] A2 ptrace: the user block of the kernel of the root (`trace.c`, test `ublock`); the two breakpoint cases of adb hold on both systems.
- [x] A3 the runner: a case whose step ended by its time limit while its processes slept (below 1 s of processor time, none running) runs once more; `RUN AGAIN` in the log.
- [x] A6 cases that depend on the load (owner 2026-12-25): the log of the line model (`models/line.py`: cu, uucico); the time limit counts for a step that gets the processor; an original that ends by its limit is no result.
- [x] A5 the coverage of a process ended by SIGKILL (`cover.c`: the map lies in a file); the floating point registers of a new program: 0 on ZEUS, 1.0 on WEGA.
- [x] A1 the tape of ZEUS (item 2): for ZEUS what the floppies are for WEGA: `drv_tape.c`, `devtab.zeus`, `machine: tape`, `operator: insert ct0`; cases of volcopy (streaming, reels, buffered), frec, dump, restor, tar, cpio, find. The lowest bit of a word address is dropped, as the CPU does (volcopy, issue #662).
- [x] A4 the marks of WEGA proved by the original of ZEUS in the environment of WEGA. Of 1339 marks 860 are the result of the original of ZEUS, 426 that of the same program in the tree of WEGA, 53 are judged (names, addresses of the kernel, programs only WEGA has).

Phase B (begun 2026-12-25; cases only):

- [x] the spooler: nq, xq (an ordinary user may not start the daemon of the case: the original of the system goes into its layer, `dqueuer_for_all`), dqueuer. Issue #743.
- [x] csh (time, the first line of a script, long here documents, braces, cdpath, ends, substitutions), reserv (the queue, the signal 1, another user), slink, learn (pipe, tee, alternatives, interrupt).
- [x] SCCS: delta (ranges, locks, users, MR program), prs (every keyword), rmchg (directory, locks, answers); cc, scc (passes that fail). Issue #744.
- [x] uucico: L-dialcodes, a directory in the way. What else is open in uucp is shared code the one program does not use.
- [x] measured again (step 4), the coverage in `findings.json`; lint2, the one pass below 80 %: 95 % (issue #745); volcopy 79 %, frec 77 % (issue #746). Every program has the reason of its rest (`covnotes.py -l`).

Proposed and not contradicted: left out are the ICP board (item 4), the core file, formatting floppies, and the passes (item 9) except those below 80 %.

## Measured on ZEUS 3.21 (2026-12-25)

`corpuscov.py -s zeus`, all corpora that run on ZEUS; the copy of the `.funcs` and `table.tsv`: `tmp/tmp/cov255`. Not yet taken into `findings.json` (covnotes.py: step 4).
**86.2 %**: 390341 of 452980 instructions of the programs' own code in 286 programs (62639 not reached); besides, 20 scripts, and 6 programs whose own code the tool cannot tell (no symbols: vnews, vls, adventure; no own module: lp, lp_ban, lp_nf).

| Reached | Programs | Instructions not reached |
|---|---|---|
| below 50 % | 6 | 5136 |
| 50 to 70 % | 10 | 4197 |
| 70 to 80 % | 27 | 8307 |
| 80 to 90 % | 94 | 31356 |
| 90 to 100 % | 138 | 13643 |
| all | 11 | 0 |

15703 of them lie in functions never called; about half of these (7711) in modules several programs share (uucp, the spooler, SCCS, cc): much of it is code the one program does not use.

**The list for the owner's choice**, sorted by what it opens. The numbers are the instructions not reached of the programs named, an upper bound: what of it a new case really reaches is not measured.
"Emulator" makes the store `.corpus` cold once for all of them together.

| # | What | Opens at most | Needs |
|---|---|---|---|
| 1 | cases for the spooler: nq 1245 (59 %), dqueuer 1359, xq 797 (the summary with several queues and forms, the options of nq, delreq, setstat) | 3400 | cases only |
| 2 | a tape in the emulator: volcopy 1638 (41 %; `fcopy`, `chgreel`, `hdrck`), frec 513, the change of the tape in dump, restor and tar of ZEUS about 300; taper has no corpus at all | 2450 | emulator |
| 3 | uucp: uucico 1479, uuxqt 876, uux 769, uucp 601, uulog 384; a good part is shared code they never call, the rest dialling (exphone, dialup) and refused paths | 4100, really about half | cases, perhaps a peer on the line |
| 4 | an ICP board (its device, ioctl and load): icpload 1089 (6 %), icpcntrl 382 (15 %) | 1470 | emulator; the board has been seen by no one |
| 5 | csh 1557 (87 %): `time`, the times of a process, printf, modifiers; learn 417, reserv 331, slink 312 | 2600 | cases only |
| 6 | a record of coverage for a process ended by SIGKILL: init (64 % measured, 91 % in WEGA's measurement of 2026-12-21: with the same cases the first instructions of `readttys` count as not reached, those behind them as reached, so the record of the first process is missing), update | 400 | emulator, small |
| 7 | done 2026-12-25: `mkmachine.py` makes the memory of the kernel of ZEUS: whodo, killall, man.dbmgr, ps, pstat run on both systems | - | done |
| 8 | done 2026-12-25: adb, fsdb, kdb, quot, timex, cxref, m4, lint, mmt, strprint, uimage, LOAD, rmuser, makewhatis run on both systems; ZEUS's own dumpdir: `compare/dumpdirzeus` | - | done |
| 9 | the passes: codgen 2923, scodgen 2823, gopt 2681, scparse 1333, cparse 1282, cas 1225, as 1158, sld 1015, lint1 971 | 15400 | inputs written for them; much of it is the debugging output and code for types C does not make |
| 10 | failures of calls (`machine: fail`, built): SCCS (delta 795, prs 764, rmchg 357, unget 352), cc, scc, the rest | not known | cases only |

cchain and scchain (1993) are the host drivers, measured as cc and scc.

11: the programs of ZEUS that had no corpus at all, done 2026-12-25: `acct` (the fifteen scripts of /usr/lib/acct, both systems), `uuto` (with uupick), `uustart`, `uuclearzeus`, `which`, `greek`, `mkmt`, `package`,
`voldump` (with voldump.run), `learntee` (with count and fetch of the lesson), reservrc in `reserv`. Without one are left: taper (item 2: needs the tape), /etc/rc and /etc/rc_csh (they run only in a boot: 270).
The measurement above is from before 7, 8 and 11.

Proposal (7 and 8 are done): 6 and 2 as the one change of the emulator and the models, then the cases of 1, 5 and 3. Not 4 (no hardware to compare with), 9 only where a program is below 80 %.

## Emulator (`host/z8k-emu`)

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| the core file of a process that dies by a signal | adb (reads only core files a program writes itself) | 175 "Not built" |
| the user block of ZEUS for ptrace (struct state, the offsets of `kernel_layout.zeus.json`): the emulator makes that of WEGA, so adb of ZEUS sees every register as %ffff and stops at no breakpoint in the right place | adb (cases breakpoints, breakpoints-segmented: their expectations hold on WEGA only) | 255, 2026-12-25 |
| the floating point registers of a new program: 1.0 as the kernel of WEGA 3.1 (`epu.c`), ZEUS gives 0, and so will WEGA with 262 | no witness yet | 262, 2026-12-25 |
| read and write errors of a floppy (files have them: `machine: space`, `machine: bad`; whether `bad` on the image is enough is not measured) | dosmkdir (1017 instructions not reached in all), dosrmdir (292), tar readarchiv | `findings.json` |
| formatting a floppy (the format program of the 8-bit part) | tar writearchiv | 176, `findings.json` |
| a record of coverage for a process ended by SIGKILL | update (all its code runs in one), timeouts | 175, `findings.json` |
| the search permission of the directories along a path, for the user of the machine | no witness yet | README, "Users" |
| the limit of all the memory of a process (umemory); the traps of the MMU for other reasons; EDEADLOCK; ".." above a mounted directory, writing to a mounted file system | no witness yet | README |

Built before the rest (2026-12-24, with the change reserv needed: a node of mode 0 stays a node): `machine: fail PROG CALL N [ERRNO]` (fork, pipe, break or a number fails; its cases for the
programs whose common reason names such calls are still to be written, phase B; the first in line: the SCCS commands, cc, scc); `step: PROG < FILE`; the runner ends its emulators when it is stopped,
prints a DIFF that is no text, and waits longer for a daemon under load (`settle`).

## Runner, models, tools and cases

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| a tape (streamer, cartridge) in the emulator: rewind (ioctl MTIOSB), the block mode of the streamer (MTIOBLKF), the devices rct0 and frmt0 and the numbers of ZEUS's /dev (rmd is 4 there), the system calls 65 and 66 (sread, swrite: a read or write of which another process is told); end of the tape (EIO with the code 6 of the driver, `deverr`), file marks, ioctl CTIOFF/CTIOFR | volcopy (the streamer, the way back from a tape; compare/volcopy works with `ln /dev/rmd2 /dev/rct0`); dump, restor, tar of ZEUS: the change of the tape, `restor d`, `tar` with several archives have no case | 230 |
| an answering peer (`machine: line tty2 SCRIPT` could play it; a case, perhaps nothing to build) | talk (timout, ex) | 176, `findings.json` |
| tar "insert previous disk" (r and u over the start of a disk): a case or the floppy model, not measured | tar backarchiv, diskend | 176, `findings.json` |
| more terminals than the console in a broadcast (the lines exist since 175 A5: perhaps only a case) | shut | `findings.json` |
| files larger than ten blocks on an image (a case) | icheck pass1 | `findings.json` |
| a case that ends by its time limit although its processes used no time (0.0 s, state D or S): run it once more before it counts. Seen in the full run of 2026-12-25 (the original itself, both pass alone): the disk stood still for 20 to 40 s | crash shell, csh exec-types | 250 |
| learn on WEGA has no corpus (still open; an `ORIG` of ZEUS in the tree of WEGA, side `zeus` of A4, would now give one): the original of ZEUS speaks English, ours German. The cases of compare/learn with the texts taken out, or the walk over all lessons and the sample programs of the course C as answers (done by hand 2026-12-24) | learn | 240 |

## Decided against

- The devices mt, rd, cpu2 and usr1..6: no program has code of its own for them (owner 2026-12-21, 176).
- stty, gtty (31, 32), bpt (40), syslock (53): no program of the tree is known to use them (175; to look at again for the programs only ZEUS has).
- A machine without /dev (devnm) or without /dev/kmem (timex): not worth it (175).

## Done when

- Every corpus has the cases its man page and source call for, or a recorded reason why not, measured on ZEUS 3.21.
- Every entry is built with its cases, or stands under "Decided against" with the reason; no case is left out for a limit that no longer exists; checkall is green.

## The marks of WEGA proved by the machine (owner 2026-12-24: yes)

Of the 1258 marked cases of WEGA (`compare/*/differs.wega.json`), 839 are proved in every run: the result must be that of the original of ZEUS 3.21. 419 carry a reason
written by hand; nearly all of them say "as ZEUS 3.21 but for the files, the system name or the time zone of WEGA". To prove these too: a third run of the case, the ORIGINAL
program of ZEUS in the environment of WEGA (its passwd, L.sys, mnttab, whois, system name, zone). Equal to ours: the new version does it so, no fault of WEGA. Not equal: a finding to be looked at.
What is left then (programs only WEGA has, addresses of the kernel, texts) is judged one by one, with the difference explained in plain words for the owner.
Each mark then has one of three kinds: proved by ZEUS, proved by ZEUS in the environment of WEGA, judged.
