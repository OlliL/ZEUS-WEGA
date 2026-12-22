# 175 Completeness of all corpora, and the features the emulator still lacks

## Status

done 2026-12-21 (in work since 2026-12-19; planned by the owner 2026-11-25): the inventory, phase A (the emulator and the runner) and phase B (the
cases, the coverage 72 -> 87.5 %). The devices still missing went to increment 176. Runs at the end of the restoration, before the tag `v3.1-wega`.

## Goal

The emulator was extended step by step (devices, signals, the console state, ...). Corpora written before such a step
left out cases "because the emulator does not support it", and these cases were in places never added once the
emulator could do it. This increment goes through every corpus (`compare/CORPORA`) once more:

- each case left out because of the emulator is added if the emulator can do it now;
- what the emulator still cannot do is collected in one list of missing features (like increment 162 for the kernel
  memory), with the programs and cases waiting for each feature;
- the features of that list are built in the emulator (one step per feature, `host/z8k-emu/README.md` kept current),
  and the waiting cases are added.

## Inventory (step 1, 2026-12-19)

### How it is measured

`host/tools/corpuscov.py BUILD OUT [NAME ...]`: every corpus runs on the original alone (`corpusrun.py --show`) with
`Z8K_COVER`; counted are the instructions of the program's own modules (the symbols come from the byte-identical build:
`checkall.sh -b` with `CHECK_KEEP=1`), not those of the libraries. All corpora: 35 min. `OUT/NAME.funcs` lists for each
function what is not reached; the results of 2026-12-19: `tmp/tmp/corpuscov` (not in git). Limits: a process
ended by SIGKILL (the timeout of a step) leaves no record; code that only the shipped build has (`#ifdef SHIPPED`) is not
counted. The corpora themselves compare the original with the shipped build, as before.

### Result

291 programs: 347465 of 479837 instructions of own code reached (72 %); 153 programs have 85 % or more. Not counted: 35
scripts; casold (another root); pburn, lp, lp_ban (modules not assigned); fse, vls, vnews, fsc (no symbols).

- below 50 %: more 2, init 3, remote 7, passwd 9, uucico 9, gpasswd 11, update 15, prof 21, uux 23, ct 25, dqueuer 26,
  cu 27, ex2.13preserve 27, login 28, newgrp 29, uulog 39, uucp 40, uusetty 41, uuxqt 41, deroff 44, cw 45, cchain 47,
  scchain 47, fsck 48, nl 48, mail 49.
- 50 to 70 %: getfile 50, nohup 51, lint1 52, kdb 52, chroot 52, prs 52, get 56, setlp 56, fc 57, ex 57, uusend 57,
  csplit 58, doscp 58, csh 59, adb 59, ed 60, admin 60, nq 60, comb 60, dosmkdir 61, cmp 62, error 62, unget 62, delta
  64, find 64, rmchg 64, uuclean 64, dog 65, strip 65, man 65, uimage 65, pwd 66, bdiff 67, xq 67, sld 68, cas 68,
  fsdb 68, chkin 69, sdiff 69.
- 70 to 85 %: expr 70, acctcom 70, lp_nf 70, troffv7 71, sh 71, plzcg 72, objdu 72, ttyconfig 72, restor 73, shut 73,
  sed 73, grep 74, codgen 74, awk 74, regcmp 74, lint2 74, scodgen 74, cpp 74, nroff 74, objsu 75, make 75, troff 75,
  acctdusg 75, spellprog 75, cpio 76, echo2 76, atrun 76, id 76, fgrep 76, cb 77, icheck 77, nroffv7 77, tail 77, cat
  77, upkeep 77, UGETTY 78, acctprc1 78, bc 78, talk 79, dosrmdir 79, tar 79, cc 79, scc 79, accton 80, dd 80, ld 80,
  ls 80, copydisk 81, rm 81, gld 81, bcheck 81, gopt 81, ncheck 82, ctags 82, cref 82, devnm 82, dumpdir 82, su 83,
  acctcon1 83, sync 83, mmchek 83, str 83, ar 83, quot 83, scparse 83, dc 83, val 84, cparse 84, who 84, mkdir 84,
  chkout 84, du 84, sort 84.

Most instructions not reached: ex 8236, uucico 7400, csh 4970, lint1 4963, codgen 3866, scodgen 3857, dqueuer 3722, cas
3364, more 2901, gopt 2760, nroff 2632, adb 2539, sld 2492, troff 2303, deroff 2205.

No corpus at all: `usr/lib/ex2.13recover`, the scripts of `usr/lib/acct` (runacct, monacct, prdaily, ...), `etc/rc`,
`etc/rc_csh`. B3 (2026-12-20): ex2.13recover has a corpus (usage, no buffer, buffers made by the original ex: -r, DIR NAME,
versions, /tmp). The scripts get none: they are installed as they are (checkall compares their bytes), and a corpus would
run the same text on both sides with the same tools of the tree.

### Possible today, but noted as impossible or without a case (measured 2026-12-19 with the originals)

| Program | What works | Out of date in the corpus |
|---|---|---|
| more | the paging on `console keep` with typed keys (space, q) | "no terminal for it": every run ends with exit 5 |
| rm | the questions on the console (a file without write permission, -i) | "needs the terminal model" (mv says the same; not measured) |
| sh | interactive (-i): prompt and commands | "Interactive use is not in the corpus" |
| ex | line mode with typed commands | "gives no output and runs into the timeout" |
| dc, ed | SIGINT; ed: SIGHUP writes ed.hup | dc: "the emulator does not run guest signal handlers"; ed: "the signals" |
| tail | -f, ended by SIGINT | "-f (loops for ever)" |
| nohup | on the console: nohup.out | "the terminal cases are not in the corpus" |
| chown | of /dev/console; ls shows the new owner | login below: "to measure" |

csh on the console ended at once (it closes fd 0 and reads a copy of it): repaired in A2.

### System calls of the kernel (`src/wega/uts/sys/sysent.c`) without support in `sys.c`

| Call | Witnesses |
|---|---|
| stime (25) | date with a time (measured: "no permission" as root) |
| ptrace, sptrace (26, 58) | adb: :r, breakpoints (measured: "cannot execute") |
| profil, sprofil (44, 52) | prof, sprof (measured: a program of `cc -p` runs and writes mon.out; prof: "No time accumulated") |
| sysacct (51) | accton and the accounting of /usr/lib/acct |
| mdmctl (62) | ttyconfig (below) |
| stty, gtty (31, 32), setpgrp (39), bpt (40), syslock (53), sgstat (56) | programs that use them: to look for |
| chroot (61) always EPERM; lkdata, unlk (49, 50) always granted | login, chroot; dqueuer, nq, xq (below) |

## Steps

The order (owner 2026-12-19): the emulator and the runner first, then the cases. The keys of the corpus store hold the binary of
z8k-emu, `corpusrun.py` and the host tools it runs (`HOST_TOOLS`: mkmachine.py, wegafs.py, ...): a change of one of them makes
every result of all corpora cold. So their changes are collected in phase A, tested with the emulator's own tests and the
corpora concerned, and one cold run of checkall closes the phase; in phase B they are not touched (what is found missing is
collected for one more change at its end). A case or a `corpus.py` changes only the keys of its own corpus.

Phase A, the emulator and the runner:

- [x] A1 (2026-12-19) small system calls (`host/z8k-emu/kcall.c`, test `tests/kcall.c`): chroot, the append flag of open and fcntl, stime, sysacct,
  mdmctl, profil, sprofil, sgstat, setpgrp; also fcntl F_DUPFD (gave 0) and a path with ".." (passed by the layer). Corpora chroot, accton,
  ttyconfig adapted; date, prof, sprof, acctcom, login can have their cases now (phase B). Not built: stty, gtty (31, 32), bpt, syslock: no user known
- [x] A2 (2026-12-19) the console: output to a copy of fd 0 (getty, UGETTY), csh interactive (it closes fd 0), the line discipline
  (`host/z8k-emu/tty.c`, `machine: console tty`, test `tests/tty.c`). The corpora with `console` are unchanged (48 compared under the old and
  the new emulator; only getty and UGETTY differ, as wanted: they run on `console tty` now). Phase B: the interactive cases of more, ex, vi,
  fse, csh, sh, ed -x, dog, login, su, passwd, gpasswd, newgrp, mail on `console tty`
- [x] A3 (2026-12-19) the locks between processes (`host/z8k-emu/reclock.c`, test `tests/lock.c`); kill of a daemon of an earlier step; the runner
  waits between two steps until what earlier steps left running sleeps (`settle`). dqueuer, nq and xq work together: start, -r, -k, requests,
  printing by /usr/lib/lp on a device (`device lp image:FILE`). The corpora of nq and xq have their devices down, so that the requests stay;
  new cases: nq print, dqueuer daemon. Phase B: xq on active requests and devices, the classes, the mail to the user, the other backends
- [x] A4 (2026-12-19) read and write errors: `machine: space DIR BLOCKS [INODES]` (ENOSPC) and `machine: bad FILE BLOCK [write]` (EIO), also
  for the image of a device (`host/z8k-emu/fault.c`, test `tests/fault.c`); the runner ends a step that times out with its children. Tried
  with cp, sort, ed, ex, cc, cat, grep, sum, dd, tar, ar, mkdir, touch. Phase B: the cases of every program that checks its reads and
  writes (as, as2, asz2: diskeror; the messages "No space", "read error", "write error")
- [x] A5 (2026-12-19) a serial line with a peer: `machine: line NAME SCRIPT [modem]` (`host/z8k-emu/line.c`, `models/line.py`, test
  `tests/line.c`); carrier, SIGHUP, /dev/tty of a process group. The peer is a script or a second WEGA. New cases: remote connect, getfile,
  putfile; cu direct, dial; ct login (getty and login on the line); uucico call (a file sent to the uucico of a second WEGA). Phase B: the
  rest of the four (the other direction, the failures: no carrier, a lost line, bad login, sequence; ~%put, ~%take, ~!; ct -h, -w), uusetty
  with the direct lines of uucico (it waits for init: GET.ttyN), getfile, putfile, local on a line, login, write, wall at a second terminal
- [x] A6 (2026-12-19) the rest of the list below: a directory read as it is at each read (`host/z8k-emu/fs.c` dirof), two names of a directory and the
  unlink of one with entries (`dirlink.c`, both `tests/dirs.c`), the counters of `_sysinfo` (`ktab.c`; `_hpstat`, the I/O per disk, is not in
  WEGA's kernel), the printer (`drv_lp.c`, `tests/lp.c`). /dev/cat needs nothing: WEGA has no driver, the case makes it by mknod (a raw channel
  of the printer). The runner notes the changed mode of a case directory and gives it back. New cases: setlp, link, unlink, upkeep, timex,
  troffv7 device-cat, nroffv7 page-list-long
- [x] A7 (2026-12-19) ptrace, sptrace (`host/z8k-emu/trace.c`, test `tests/trace.c`): adb :r, :b, :c, :s, :k, $r, $c, registers and words written,
  non-segmented and segmented; six cases in the corpus of adb. Phase B: more of adb (the interrupt from the terminal, floating point registers,
  a program with separate I and D, input and output of :r). Not built: the core file of a killed program (`adb prog core` has no case)
- [x] A8 (2026-12-19) checkall cold: all equal but the corpora of dqueuer (undefined bytes of its files) and timex (percentages of one clock tick),
  both corpora corrected; the run after it, with the store: ALL OK

Phase B, the cases (against the shipped build):

- [x] B1 the corpora below 50 % (measured again after A7: `tmp/tmp/corpuscov-a8`; percent today). Each function not reached gets a case or a
  recorded reason; one commit per package. Not cchain, scchain (47): the host driver only, the shipped driver is in cc, scc (79)
  - [x] B1a (2026-12-19) text: nl 48 -> 98, cw 45 -> 87, deroff 44 -> 96, prof 21 -> 98. Not reached: cw: the branches on `incp` and one of
    convc, dead (KNOWLEDGE.md); deroff: the end of the file and the delimiters in some of the uses of the macro C; nl: the codes that need a
    newline in the pattern. cut-* cases: the input ended after each byte. Found: two writes outside `line` in deroff (KNOWLEDGE.md)
  - [x] B1b (2026-12-19) users on the console: login 28 -> 96, newgrp 29 -> 96, passwd 9 -> 89, gpasswd 11 -> 94. Not reached: failures of link,
    unlink, chmod, lkdata and popen of root (no way to make them fail), "Invalid ID" (only without root rights). Found: getlogin of passwd and
    the first entry of utmp, a full /etc empties /etc/passwd (KNOWLEDGE.md)
  - [x] B1c (2026-12-19) more 2 -> 97. Not reached: dead code (the codes of a message that never comes, returns behind exit), the output buffer
    full at single putchar, fork and sleep
  - [x] B1d (2026-12-19) mail 49 -> 98, ex2.13preserve 27 -> 87. Not reached: fopen and fork that fail, popen for reading, names after 676 copies of
    one process number. For the emulator: B5, 1 and 2
  - [x] B1e (2026-12-19) system: fsck 48 -> 98, init 3 -> 87, uusetty 41 -> 97; update has all its code in a process that only SIGKILL ends, which
    leaves no record (15; the cases run it). init runs as process 1 from a host line (compare/init, script boot). For the
    emulator: B5, 3 (the flags t and k of a process that runs, 1 to 2). Not reached besides: rc over an hour, fork and malloc that fail
  - [x] B1f (2026-12-19) the spooler: dqueuer 38 -> 72, xq 68 -> 81, nq 60 -> 70 of all modules; without the functions of the shared modules that the
    program never calls (parsedest in dqueuer, freeacf in nq, ...) 84, 88, 82. The cases run the daemon, nq and xq together with a backend made in
    the case (be.c). Not reached: errors of lkdata, fork and write that nothing brings about, the messages of parse in the log (-n prints them).
    The old cases end their daemon now: nq 457 -> 12 s. For the emulator: B5, 4
  - [x] B1g (2026-12-19) uucp without a line: uux 23 -> 73, uucp 40 -> 71, uuxqt 41 -> 68, uulog 39 -> 60 of all modules; without the functions a
    program never calls 89, 91, 86, 90. The systems of the cases have "Never" as their time, so uucico ends at once. Not reached: failures of
    fopen, calloc, popen in the shared modules. One run of 16 under load lacked an
    entry in a listing of the spool: B5, 5
  - [x] B1h (2026-12-19) on the line: uucico 47 -> 85, cu 51 -> 90, ct 61 -> 90, remote 67 -> 91, getfile 50 -> 99.7. uucico in both directions, with a second
    WEGA and with messages and packets made by hand (logins, sequence numbers, calls back, times, noise). Not reached: functions uucico never
    calls, the branches of other dialers, write errors on the line. For the emulator: B5, 5 to 8
- [x] B2 (2026-12-20) those of 50 to 70 %, then those with the most instructions not reached
  - [x] B2a (2026-12-20) small programs: nohup 51 -> 98, kdb 52 -> 74, fc 57 -> 99, uusend 57 -> 97, csplit 58 -> 99, find 64 -> 96, uuclean 64 -> 85,
    dog 65 -> 98, strip 65 -> 91, man 65 -> 95, pwd 66 -> 92, bdiff 67 -> 96, sdiff 69 -> 95; cmp stays at 62: the skips are dead code (main wants
    two file names exactly). Not reached: failures of fork, pipe, wait; kdb: lseek and write on /dev/kmem that fail, a flag that does not stick;
    uuclean: guinfo, gninfo of the shared module, never called; strip: the kinds of relocation of 8 bit files that a byte nobody sets would choose,
    the write error on the file itself (its blocks are free by then). Found: eight rows of KNOWLEDGE.md. For the runner: B6, 1
  - [x] B2b (2026-12-20) SCCS, with the modules of comobj.a: prs 52 -> 79, get 56 -> 90, admin 60 -> 90, comb 60 -> 80, unget 62 -> 75, delta 64 -> 90,
    rmchg 64 -> 87. Not reached: functions of the shared modules a program never calls; fork that fails; %P%, :PN: (B6, 2). Found: null deltas of the
    shipped delta damaged the s-file (the value of sprintf; fixed, -DSHIPPED); the cause of the two-letter keywords of prs; three more rows
  - [x] B2c (2026-12-20) error 62 -> 89, doscp 58 -> 92, uimage 65 -> 96, fsdb 68 -> 91, chkin 69 -> 94; dosmkdir stays at 61: the rest is dosin, dosdel,
    fatdel, putde of the shared modules, never called (96 without them). Not reached besides: ri, qpersperdexplode of error (never called), the branches
    of pi behind the faulty code; write errors of a floppy. Found: the old cc spoils two conditions of error's pi; a full DCP disk (B6, 3)
  - [x] B2d (2026-12-20) ed 60 -> 96 (44 cases: every message, encryption, restricted, signals, full disk), ex 57 -> 91 (135 cases: every command of vi and ex,
    open mode, 13 kinds of terminals, recovery, lisp). Not reached: the %f, %e formats of doprnt, a .profile of keys without capitals (getbr, UC), calls
    that fail, vcookit
  - [x] B2e (2026-12-20) csh 59 -> 87 (history, errors, jobs and mail at the terminal, every operator of an expression, globbing, scripts), sh 71 -> 90
    (72 cases: errors at the prompt, restricted, options, syntax errors, test, traps). Not reached: login, newgrp, prt of times, monitor, text modules in
    a script (execscr), %f of printf
  - [x] B2f (2026-12-20) lint1 52 -> 90 (89 cases: a source per message), cas 68 -> 89 (42 cases), sld 68 -> 87 (143 cases of command lines; the rest are
    dump and swap functions that nothing calls), ld 81 -> 82 (25 command lines). Found: the host programs cas (a crash at .stabl) and sld, ld (high_byte, long
    names, command file, addresses without a digit) did not follow the original; corrected
  - [x] B2g (2026-12-20) cparse, scparse 84 -> 90 (233 small sources with one mistake each, errors.txt), codgen 74 -> 80, scodgen 75 -> 81, gopt 82 -> 82; 49 sources of their
    own in compare/cparse/cases, 40 of them made at random, for all five, for codgen also behind gopt -1, -3, -5 (its register records, -R). Not reached: the
    parts of PCC for other machines, Fortran and debugging. The host programs did not follow the original: cparse (the parser is made by the yacc of WEGA now,
    sizes of 16 bits), codgen and scodgen (crashes on valid sources, -R, fields), gopt (blocks that nothing reaches), cpp
  - [x] B2h (2026-12-20) nroff 75 -> 90, troff 76 -> 92, nroffv7 78 -> 91, troffv7 71 -> 93: one set of sources for the four (registers and formats,
    drawing, fields, fonts, traps, names, conditions, limits, other sources of text) and every option
  - [x] B2i (2026-12-20) adb 76 -> 91 (a process of its own, core files made by a program, every format), awk 74 -> 89, make 75 -> 87, sed 74 -> 94, cpp 75 -> 91
    (10 cases of its own), acctcom 70 -> 94, dc 84 -> 86, yacc 86 -> 89, tbl 85 -> 96, gld 82 -> 84. Left as they are: as 90, plzsys 95 (what no source
    reaches: KNOWLEDGE.md), plzcg 73 (functions of the shared units that it never calls), dc (the memory full), vls, vnews, fse: no symbols in the build, so
    their 74, 65, 70 count the whole curses library; compare/fse has 76 cases
- order (owner 2026-12-20): B6 before B3; a full checkall has not run since B2a, the one of B6 covers it
- [x] B3 (2026-12-20) the programs without a corpus; the messages of tbl, neqn, eqn, nroffv7, troffv7 (below). The aim (owner 2026-12-20): 80 to 90 % of a
  program, not 100 %: what is not worth a case gets a recorded reason. New: the corpus of ex2.13recover (its buffers made by the original ex);
  tbl `limits`, neqn and eqn `limits-2`, nroffv7 and troffv7 `x-limits-2` (the sections below say what each reaches and what is not reachable).
  The scripts of usr/lib/acct, etc/rc, etc/rc_csh get no corpus (Inventory). Found: lines of a file of a case that begin with `#` are comments
  of the case file and never reached the program (`#include`, `#define` of C sources, the field delimiter of roff, the first line of a csh
  script, a `#` typed as input): written `\043` in cref, ctags, flow, lint, lint1, lint2, plz, zmenu, csh, nroff, troff, nroffv7, troffv7;
  the original and the shipped build stay equal on all of them. A row of KNOWLEDGE.md: exrecover counts every buffer twice
- [x] B4 (2026-12-21) the coverage measured again (`tmp/tmp/corpuscov-b3`): 420482 of 480739 instructions of the own code (87.5 %, at the
  start of 175 72 %); 292 programs, 41 below 80 %. Each program has its coverage in `findings.json` (`coverage`: the functions not run
  completely, the reason of the program or of a function; `host/tools/covnotes.py`, FINDINGS.md "Not reached by the corpus"); a program
  without findings has a `findings.json` with the coverage alone. A specific reason for every program below 80 % and those of B1, B2; the
  others have the general one (above the aim of 80 to 90 %). New cases: expr 70 -> 85 and grep 74 -> 95 (the forms of regexp.h), regcmp 75 -> 84
  (octal escapes), cat 78 -> 89 (input is output, a full file system), spellprog 76 -> 87 (every suffix rule), tail (-f, `follow`)
- [x] B5 (2026-12-20: checkall of all corpora cold ALL OK; the list in front of B2, owner 2026-12-20) the emulator and the runner once more: what phase B has found, in one change (it makes every result of all corpora cold), each with a test
  of the emulator; then the cases that waited for it, checkall ALL OK, `compare/CORPORA` in the order of the times
  - [x] 1 (2026-12-20) `machine: space DIR N 0`: a directory of the tree that is not in the layer yet takes the first new file in spite of it (B1d)
  - [x] 2 (2026-12-20) `ls /tmp` with a `tmp` in the layer shows the /tmp of the tree, not that of the run (B1d)
  - [x] 3 (2026-12-20; case flags-kill of init) kill of a process group by the number of `pids`: -N goes to the host as it is; init needs it for the flags t and k of a process that
    runs and for 1 to 2 (B1e)
  - [x] 4 (2026-12-20) dup2 over a descriptor of an open directory must drop the directory (sys.c case 41, as close does): lseek and read of a backend
    of dqueuer went to the directory of the requests. Tried with a corrected copy: the output is then complete, the corpora are equal (B1f)
  - [x] 5 (2026-12-20) ino16 (fs.c) gives a host i-node the number 0xFFFF for two hash values of 65536, and ls.c takes an i-node number of -1 for "no
    file": 0xFFFE at most. Measured: 4 of 100000 files missing in ls, all in echo *; until then a case can differ by chance (B1g, B1h)
  - [x] 6 (2026-12-20; `machine: pace SLEEP [ALARM]`: uucico 306 -> 80 s, cu 324 -> 22, remote 322 -> 24, getfile 66 -> 7) sleep and alarm in a time of their own: the corpora of uucico and cu wait 5 minutes each, the machine has nothing to do meanwhile (B1h)
  - [x] 7 (2026-12-20; case put-interrupted of cu) a typed interrupt character is seen only when a process reads the terminal (wanted for an interrupt while ~%put of cu sends) (B1h)
  - [x] 8 (2026-12-20) `signal:` comes only after the last operator line; wanted between them (B1h)
- [x] B6 the emulator and the runner, what B2 found (2026-12-20)
  - [x] 1 `signal: SIG after SECONDS`: group_waiting (corpusrun.py) leaves zombies out (case sdiff interrupt-signal)
  - [x] 2 the root of a file system has the i-node 2, by every name (groot_ino, mnt_root; tests/dirs.c; case get path with %P%)
  - [x] 3 a floppy drive ends behind the blocks of its format: EIO (case doscp disk-full-file)
  - [x] 4 utime with the pointer NULL takes the time of now
  - [x] 5 the limits of the segments (z8k-emu limit.c, README "Limits of the segments", tests/limits.c): data to the break, the stack as grow() of the kernel lets it grow,
    every segment of a segmented program with its size, its text read only; SIGSEGV, in a system call EFAULT. `Z8K_SEGV_TRACE=FILE` lists the hits. `machine: segment0`:
    a segment 0 of zeros for programs that follow a null pointer (gopt, some errors of cas)
  - Found in the shipped build: plzcg and as had a gap in front of the bss (BSS of src/common/cmd/Makefile too high): the kernel takes data + bss for the size, plzcg ended with
    SIGSEGV at once on the machine. BSS is now where the data end; the byte-identical build was right.
  - Found in the originals (rows of KNOWLEDGE.md): gopt -O3, -O5 and cas behind errors in expressions (both seen in MAME, 2026-12-20), as (IF, DO, CASE nested 20 deep), sld, cw,
    chkin, chkout, who, fsck, help, bc, tbl, awk, sed. The fault of optim (jused) has no case: the crash and an object cannot be compared; the evidence is in KNOWLEDGE.md
  - Found in the corpora: two cases `signal` of cas shared a directory; casold did not leave out `space` and `signal-tty`; chkin and chkout ran as a user without a name

## Missing features (the list of step 3)

The tables say what was missing when they were entered. Built since (A1, 2026-12-19): chroot, the append flag, mdmctl, profil, the
calls in the table of the inventory; A5: the serial line; A6, A7: the rest); their cases are phase B.

### login (entered 2026-11-25, owner)

`compare/login` has only the cases that end before a user is logged in (10: unknown name, wrong password, name from
argv, `-`, NUL, blanks, long name, end of input; all on `terminal: console`). The rest of `src/common/cmd/login.c` needs:

| What login does | Emulator today (measured 2026-11-25 with the original, Z8K_UID=0, an overlay with passwd, utmp, wtmp) | Needed |
|---|---|---|
| `chroot(pw_dir)` for a shell field `*` (subsystem root), then `execl("/etc/login")` / `/bin/login` in it | sc 61 answers EPERM: "No Root Directory" | chroot (sc 61): a new guest root below ROOT for the process and its children (the paths, `..` at the new root, exec); EPERM for a user that is not root (sys4.c) |
| `open("/usr/adm/wtmp", O_WRONLY\|O_APPEND)`, write | the record overwrites the start of the file: wtmp stays 20 bytes after two logins | open with FAPPEND (the kernel's flag of O_APPEND): every write at the end |
| `/etc/utmp`: utscan finds the entry of `ttyname(0)` (console), writes the record over it; "No entry in utmp" otherwise | works (with the file in the case layer) | nothing; the corpus needs ROOT_COPY etc/utmp (and usr/adm/wtmp) and an utmp with a console entry |
| `getpass` on /dev/tty, `crypt`, a user with a password | works (console); the case needs an entry with a known crypt hash in a passwd of the case | a passwd of the corpus (ROOT_FILES or the layer) with a user and a known password |
| `chown(ttyn, uid, gid)`, `setgid`, `setuid`, `chdir(pw_dir)` | setgid/setuid/chown modelled with Z8K_UID; chown of a device of the devtab: to measure | to measure: chown and stat of /dev/console in the devtab model |
| no password: `execl("/bin/passwd", ...)` | works (passwd runs and asks) | nothing |
| the password age (`a64l` of pw_age, `time`): "Your password has expired", execl passwd | not measured | a passwd entry with an age field; Z8K_TIME |
| motd (`/etc/motd`, stopped by SIGINT through `catch`), "You have mail." (`stat` of /usr/spool/mail/NAME) | not measured | an interrupt to the console during the output (the console model has none yet) for the SIGINT case |
| `setenv`: HOME SHELL PATH LOGNAME TERM over the environment of getty; TERM from /etc/ttytype by the tty name | not measured | the environment of the step (`env:`); a shell that prints it |
| `execlp(pw_shell, "-csh", 0)`, the shell reads the console | not measured | the shell as the next step on the same console (csh with `-` in argv[0]: .login of HOME) |
| `alarm(60)` (argv[2]), SIGALRM: bailout, TCSETA with B0\|HUPCL, exit 1 | alarm and signals work; input that blocks is not possible (stdin is a file) | a console that waits (no EOF) for the timeout case |

When these are there: the cases of a successful login (shell and environment, utmp and wtmp records, the subsystem
root, the expired password, motd and mail, the timeout) go into `compare/login/tests.txt`.

### chroot, link, unlink, devnm, clri, dcheck (entered 2026-11-28)

The corpora of 2026-11-28 (`compare/{chroot,link,unlink,devnm,clri,dcheck}`) are cut short where the emulator differs
from the kernel; measured with the originals under z8k-emu (Z8K_UID, Z8K_DEVTAB):

| Feature | Emulator today (measured 2026-11-28) | Witnesses waiting for it | Needed |
|---|---|---|---|
| chroot (sc 61) | EPERM for every user, also root | chroot: cases `root`, `args` end with "r: Not owner"; the paths behind a successful chroot (chdir to the new root, "Can't chdir to new root", execv of the command, "CMD: not found" through /dev/tty) have no case; login (above: subsystem root) | the same feature as for login: a new guest root below ROOT for the process and its children; EPERM for a user that is not root |
| link of a directory by root (sys2.c link: the super-user may) | the host cannot link a directory: it is renamed (the support of mv), the old name is gone (`/etc/link d d2`: only d2 is left) | link: no case for a directory as root (only `dir-not-root`, exit 2) | a second name of a directory as the kernel makes it (link count +1, both names), or a recorded limit with the case marked |
| unlink of a directory by root (sys2.c unlink: the super-user may; the name goes, the directory and what is in it stay without a name) | an empty directory is removed (host rmdir); a directory with entries stays, the call answers 0 (`/etc/unlink d2`: d2 and d2/f still there) | unlink: no case for a directory as root (only `dir-not-root`) | the name removed also from a directory with entries (the content unreachable as on WEGA), or a recorded limit |
| the files of the guest on a WEGA device | done by 162 step 3: st_dev from the mounts of the machine (md2 /, md0 /usr, md3 /tmp, the guest's mounts) | devnm: the real output (root, several, below-mounts, mounted) | — |
| a guest /dev that is not WEGA's without devtab | done by 162 step 2: every case runs on WEGA's /dev (devfs of the machine) | devnm: the `device:` lines are gone | — |
| devnm's error paths | not reachable: /dev always opens; a stat of a name of the devtab never fails | devnm: "Cannot open /dev" (exit 1), "/dev stat error" (exit 1) have no case | a run without /dev (or a devtab entry whose stat fails), if wanted |

Possible today, added 2026-11-28: clri and dcheck on a device file (`machine: device rmd2 image:z.img`, cases `device`).

### The line discipline of the console (entered 2026-11-29, owner)

The console model keeps every setting (TIOCGETP/SETP/SETN, TIOCGETC/SETC, TCGETA/TCSETA/TCSETAW; with `console keep` for the
whole run): a program that sets a mode reads it back, also in a later step (measured 2026-11-29: `stty raw`, then `stty`
prints the raw modes). The settings do not act on the bytes (`host/z8k-emu/README.md`, "Console": "the bytes are the step's stdin and output"): no echo, no erase and kill, no line assembly (ICANON) or its absence (RAW, CBREAK: a read returns what
the file has, not one character), no ICRNL, ONLCR, tab expansion, no speed. stty itself is complete (it sets and prints);
the witnesses are the programs whose input or output depends on the modes they set (from their sources: the mode calls):

| Program | What it sets (source) | Behaviour the corpus cannot show today |
|---|---|---|
| more | CBREAK, -ECHO (TIOCSETP, TCSETA) | a key read one at a time without echo (space, q, /pattern), the erase character in the pattern |
| ex, vi | RAW, CBREAK, -ECHO, -ICANON (TIOCSETN, TCSETAW) | the screen mode: keys one at a time, no echo; ex's line input with erase and kill |
| fse | RAW, -ECHO (stty) | the full screen editor's keys |
| dog | -ECHO (TCSETAW) | the input without echo |
| ed | -ECHO (TCSETA; the key of `x`) | the key typed without echo |
| csh | RAW (gtty) | the line editing of the terminal it relies on |
| remote | RAW, -ECHO, -ICANON (TCSETA) | the bytes passed one at a time (also a terminal of its own: "New devices" below) |
| login, su, passwd, newgrp, gpasswd | -ECHO (getpass of the libc; login TCSETA) | the password not echoed; the echo of the name |

Needed: a line discipline in the console driver (`drv_sio.c`, as `src/wega/uts/dev/tty.c` of the kernel: canonical input with
erase and kill, echo, the output modes, RAW and CBREAK reads) on a console backend that has a typist (the operator of a
case types at a text, increment 162 "terminal" backend), so that what a program reads depends on the modes it set. Built in
this increment (owner 2026-11-29), in the architecture of 162 (the sio driver, the terminal backend); the line
discipline is then the one of every further terminal that comes after this increment ("New devices" below).

### setlp, ttyconfig (entered 2026-11-30)

The corpora of 2026-11-30 (`compare/{setlp,ttyconfig}`) stop at the device; measured with the originals under z8k-emu
(the machine of the corpus):

| Feature | Emulator today (measured 2026-11-30) | Witnesses waiting for it | Needed |
|---|---|---|---|
| the line printer /dev/lp (c 9 3) with the ioctls SHOWLPR, SETLPR (`struct lparms` of sgtty.h: lines, cols, indent) | /dev/lp is in the devtab, the open fails: "can't open device /dev/lp", exit 255 | setlp: the parameters shown (no option) and set (-l, -w, -s, read back with the same call) have no case, only the options and errors | the lp driver of "New devices" below, with the two ioctls (the values kept per device) |
| mdmctl (sc 62): request 0x7413 reads the modem mask of a serial board (major 8, 23: a long, a bit per line), 0x7414 sets it (mdmctl(2)) | "unimplemented system call 62" on stderr, -1: every board reads as missing, "Modem ports: none", "Terminal ports: none"; -m/-t set nothing | ttyconfig: the port lists of the boards (tty0 ... of major 8 are known from /dev) and the switch between modem and terminal have no case | sc 62 with a mask per board (all lines terminal at the start, as the man page says), EINVAL for a major that is no board; the effect on open (DTR, DSR, CTS) belongs to the terminals of "New devices" |

### getty, UGETTY: the output on the console (entered 2026-11-30)

| Feature | Emulator today (measured 2026-11-30) | Witnesses waiting for it | Needed |
|---|---|---|---|
| a write to `dup(0)` of the console (getty opens nothing: it writes its prompt and echo to the descriptor it got as fd 0, and /etc/login inherits it) | EBADF: fd 0 of `machine: console` is the step's input, its dup cannot be written; the output is lost | getty: the prompt (clear string, message, node name, " login: ") and the echo of erase, kill and the name have no case; UGETTY: its only difference to getty (no output at all) cannot be seen, its corpus (the getty cases) passes with getty as well | fd 0 of the console readable and writable (the console device open for both, as `/dev/console` on WEGA), its output in the record of the step |

### upkeep: a directory read while it changes (entered 2026-12-01)

| Feature | Emulator today (measured 2026-12-01) | Witnesses waiting for it | Needed |
|---|---|---|---|
| a directory opened and then written (a file created in it) is read with the new entry, as the kernel reads the directory file | the reads of the open directory give its entries as they were at the open: upkeep -i creates .contents after the open of the directory and does not list it | upkeep: the cases make .contents before -i (an empty file), so that it is there at the open | the directory read at each read(2), not at open |

### dqueuer: processes of a daemon (entered 2026-12-01)

| Feature | Emulator today | Witnesses waiting for it | Needed |
|---|---|---|---|
| a daemon that outlives its step (`dqueuer` forks and the parent exits 0; the child runs for ever) | works (measured 2026-12-08, compare/xq): the child stays behind for the later steps of the case, the runner ends it after the last step (20 s) | dqueuer without option and with -r: the active configuration file, the start, the devices reset | a step that leaves a process behind, which a later step of the case signals and which the runner ends at the end of the case |
| signals between processes of a case (kill of the pid in the active configuration file: SIGUSR1 = reparse, SIGTERM = end, SIGEMT = wake) | `signal:` reaches the process group of the step only | dqueuer -k, -r with a running daemon; nq and xq wake it | a `kill` of a process of an earlier step, by the pid that the program wrote into a file |
| locks by `lkdata` between processes (getlkpid: who holds the lock of a request, a device, the active configuration file) | not seen by another process (measured 2026-12-08, compare/xq: with dqueuer running xq shows "INACTIVE", every device action ends with "device not active", dqueuer -k "cannot find dqueuer"; compare/nq: with dqueuer running every request ends with "dqueuer not active - request accepted anyway") | dqueuer (sched, dispatch, backmgr, summary -> "RUNNING"), nq, xq | the lock table of the kernel as the programs see it |
| a backend started by the grandchild (fork, setuid, execv of /usr/lib/lp on /dev/lp) | no /dev/lp (see New devices) | dqueuer backmgr: the printing of a request, the mail to the user | lp or a device with a backend of the machine file |

### prof: a mon.out (entered 2026-12-06, owner)

| Feature | Emulator today | Witnesses waiting for it | Needed |
|---|---|---|---|
| a mon.out to read: the header (lowpc, highpc, ncount), the call counts (`struct cnt`), the histogram of the pc samples (mon.out(5)) | not measured; the corpus has no mon.out: `compare/prof` has only the messages (a.out not found, bad format, No mon.out) | prof: the table (name, %time, cumsecs, #call, ms/call), -l (by value), -a (local symbols), the range `-low -high`, "No time accumulated", "no symbols" | one of two ways, to decide in this increment: (a) a mon.out written by the case itself, built after mon.out(5) and monitor(3) (a file of the corpus, with the symbols of an a.out of the case); or (b) a test program compiled with `cc -p` (the start-up `mcrt0.o`, `src/common/lib/mcrt0.s`, with monitor and the call counting of the compiler) and run under the emulator, which then writes mon.out at exit. For (b) the emulator needs the profil system call (the pc samples by the clock); without it the histogram is empty and only the call counts are real |

### timex: the counters of the kernel (entered 2026-12-06)

| Feature | Emulator today (measured 2026-12-06) | Witnesses waiting for it | Needed |
|---|---|---|---|
| `_sysinfo` (cpu and wait ticks, reads, writes, swaps, syscalls, iget, namei, ...) and `_hpstat` (the I/O counts per disk) of /wega that change while a command runs | the machine of a case has the symbols, /dev/kmem reads them, but nothing counts: every difference is 0, the percentages 0/0 print as NAN | timex: the report with real values (cpu idle/user/sys, cached reads, disk0..3 I/O); the cases check only that it is printed | the kernel counters kept by the emulator (at least syscall, readch, writech, the cpu ticks), or a machine line that sets other values for the second read |
| /dev/kmem missing | `machine: use none` still has /dev/kmem | timex: "Can't read /dev/kmem" has no case | a case without /dev/kmem, if wanted |

### tbl: messages of the source without a case (entered 2026-12-07, owner)

Not a gap of the emulator: `compare/tbl/tests.txt` (15 cases) does not reach these messages of `src/common/cmd/text/tbl.d`; the
inputs tried (2026-12-07, the original under z8k-emu) end without the message. To do here: find the input from the
source and add the case.

| Message | Source | Tried, without the message |
|---|---|---|
| too many columns in table | t4.c (MAXCOL 30) | a format line of 31 `l` (case many, cols31.in: the table is printed) |
| tried to widen table in T&, not allowed | t4.c | `l l.` and then `.T&` with `l l l.` (case errors-format, widen.in) |
| Vertical spanning in first row not allowed | t5.c | `\^` as the first entry of the first data line (case errors-data, vfirst.in) |
| Wierd.  No data in table. / Wierd.  No real lines in table. | t9.c | a table without data lines, with `.sp` only, with `_` only (case errors-data) |
| too long spec line | t4.c (FLNLIM) | 400 blanks in a format line |
| Couldn't get memory, Too many characters in table, no space for characters, no space for vectors | t4.c, tb.c | not tried (the limits of the storage: MAXCHS 2000 per block, calloc) |
| Too many columns for registers | tr.c | not tried |
| Too many text block diversions | tg.c | not tried (more text blocks than names) |
| too much backup | te.c | not tried |
| couldn't find characters to use for delimiters | tc.c | not tried (a table that uses every candidate character) |

Also without a case: `-TX` only with a boxed table of two lines; the 1403 forms of the double lines and of text blocks.

Done in B3 (2026-12-20, case `limits`): too many columns (a second format line wider than the first), too long spec line,
too many columns for registers, vertical spanning in the first row (below a full line), no real lines, too many text block
diversions, no delimiters left. Not reachable (reasons in the case): tried to widen table in T&, No data in table, Too many
characters in table, too much backup. No case: no space for characters (the line where calloc fails depends on the data
size of the build).

### neqn and eqn: messages of the source without a case (entered 2026-12-07, owner)

Not a gap of the emulator. `compare/neqn/tests.txt` and `compare/eqn/tests.txt` (18 cases each, the same inputs) reach:
syntax error, missing ", Include not yet implemented, can't open file, Unexpected end of input, token too long, quoted
string too long, pushback overflow, no eqn strings left, converted token too long (measured 2026-12-07 with the
originals). Not reached, to do here:

| Message | Source | Tried, without the message |
|---|---|---|
| Bizarre delimiters at | lex.c delim | `delim` at the end of the input (Unexpected end of input comes first), `delim x`, `delim`, `delim ""` with a line behind (no message) |
| Unterminated definition at | lex.c define | a definition without its end quote, with and without a last newline (Unexpected end of input comes first: cstr reports the end itself; perhaps not reachable) |
| input line too long | io.c inline (MAXLINE 1200) | a text line of 400 in-line equations with `delim $$` |
| out of space in strsave, out of space in lookup | lex.c, lookup.c | not tried (malloc fails) |
| funny type %d in funny | funny.c | not reachable from the grammar (the default of the switch) |
| yacc stack overflow | e.c yyparse | not tried; yyerror prints nothing, only the end of the parse shows |

The three fatal cases of `delim` and `define` print `file NAME` with a name read behind the arguments (the environment of
the case: `PATH=/bin:/usr/bin`, `HOME=/`): the corpus compares it as it comes.

Done in B3 (2026-12-20, case `limits-2` of both): Bizarre delimiters (a word of 400 characters), Unterminated definition
(a quoted definition of 400 characters). Not reachable: out of space in strsave and lookup (malloc), funny type. Left out
(2026-12-21: in the machine of the checkall they differ from the single run): input line too long (a line of 1300 characters;
getline writes in[MAXLINE], behind the buffer) and the overflow of the parse stack (300 nested braces print what an earlier
program left in memory).

### nroffv7 and troffv7: cases left out (entered 2026-12-07)

`compare/nroffv7/tests.txt` (14 cases) and `compare/troffv7/tests.txt` (13 cases; troffv7 with `-t` or `-a`).

| What | Why it has no case | Needed |
|---|---|---|
| "Too many page numbers" (`-o` with more than 20 entries) | the program ends with `chmod("", 0)`: the case directory has mode 0 afterwards and corpusrun cannot remove it (KNOWLEDGE.md quirks) | the runner gives a case directory its mode back before it removes it (and compares the mode as a result) |
| `-q`, `.rd` (a prompt, the input from the terminal), `-i` (the standard input after the files) | need a terminal (`terminal: console`) | cases with the console model |
| the date registers (`\n(yr`, `mo`, `dy`, `dw`), `\n($$` | the time and the process id | Z8K_TIME; the pid of the emulator is fixed per case: to measure |
| troffv7 without `-t`: /dev/cat, "Typesetter busy.", "Waiting for Typesetter.", `-b`, `-w`, `-g`, `-s` (stop between pages), the accounting file /usr/adm/tracct | no typesetter device | a device /dev/cat in the devtab model |
| `.pi` (pipe the output: "Pipe not created.", "Cannot exec:"), `.!` | not tried | to measure: fork and exec of the case |
| "Too many string/macro names.", "Out of temp file space.", "Bad storage allocation.", "Cannot divert.", "Exception word list full.", "Zero field width.", "Excessive paper use.", "Cannot create temp file.", "Interrupt" | not tried (limits and signals) | inputs that reach the limits; a signal during the run |
| `.fp` with a font file: the widths read at offset 26 (KNOWLEDGE.md quirks) | the case typesetter mounts H: original and build alike; the wrong widths are not shown against a right table | a case that shows the widths of a mounted font against the table of the file |

Done since (A6, B2h, B3 2026-12-20): Too many page numbers (page-list-long), -q, .rd, -i, .pi (x-input, x-pipe), the
typesetter (device-cat), Too many string/macro names (x-manynames); B3 case `x-limits-2`: Exception word list full, Zero
field width, Cannot divert. Not done, with nroffv7 at 91 % and troffv7 at 93 % (aim 80 to 90 %): the date registers
(only the time of the machine), Out of temp file space, Bad storage allocation, Cannot create temp file (the limits of the
temporary file and malloc), Excessive paper use (only on the typesetter device, not with -t), Interrupt (a signal while it
formats), the widths of a mounted font against the table of the file.
Found in B3: the field lines of the cases x-fields (and of a case of tabs) began with `#`, the comment of the case file, and
never reached the program; written as `\043` now in nroff, troff, nroffv7, troffv7. The same in cref, ctags, flow, lint,
lint1, lint2, plz, zmenu (`#include`, `#define`, a `#` typed as input) and csh (the first line `#` of a csh script).

### Read and write errors of files (entered 2026-12-14, owner)

| Feature | Emulator today | Witnesses waiting for it | Needed |
|---|---|---|---|
| a write that fails (a full file system: ENOSPC; a file size limit) and a read that fails (EIO) on a file of the case | the files of the guest are host files: `machine: mount DEV DIR` only sets st_dev below DIR, it has no size; no ulimit; EIO only for a block behind the end of an md partition | /bin/as, /lib/as2, /lib/asz2 (170 3.4): the read and write errors of the intermediate and object files (diskeror and its codes); most programs of the corpora: their messages of a failed read or write have no case | to decide here: e.g. `machine: mount DEV DIR size=N` (the bytes below DIR counted, write and creat fail with ENOSPC at N) and a machine line for EIO on reads below DIR; then the cases of every program that checks its reads and writes |

### Not built (decided at the end of 175, 2026-12-21)

- stty, gtty (31, 32), bpt (40), syslock (53): no program of the tree is known to use them (A1).
- devnm: "Cannot open /dev", "/dev stat error": the machine always has /dev; not worth a machine without it.
- timex: "Can't read /dev/kmem": every machine has /dev/kmem; not worth a machine without it.
- adb: the core file of a program killed by a signal (the emulator writes none; adb reads the core files a program writes itself, B2i).

### New devices: moved to increment 176 (owner 2026-12-20)

The devices the emulator does not have, with the programs and cases waiting for them, are collected in
`176-missing-devices.md` while 175 is worked on; 176 decides whether they are built.

## Done when

- Every corpus has the cases its man page and source call for, or a recorded reason why not (in its `findings.json`).
- No case is left out for an emulator limit that no longer exists.
- The list of the emulator's missing features is in this file, each either built or recorded as not to be built, with
  the reason.
