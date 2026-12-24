# 255 Extensions of the emulator and of the corpora, collected; the coverage on ZEUS 3.21

## Status

open (after 250; planned 2026-12-24, owner). **Entries are added all the time**, by every increment that meets one; the work is done here in one go. It is for ZEUS 3.21 what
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

- `host/tools/corpuscov.py BUILD OUT [NAME ...]`: every corpus on the original alone with `Z8K_COVER`; counted are the instructions of the program's own modules, `OUT/NAME.funcs` lists for each function
  what is not reached. BUILD is the tree of `checkall.sh -b` with `CHECK_KEEP=1`. All corpora took 35 min for WEGA.
- `host/tools/covnotes.py OUT [NAME ...]` takes it into `compare/NAME/findings.json`; `-r NAME 'REASON' [FUNC ...]` sets a reason, `-l` lists what has none.
- Limits: a process ended by SIGKILL leaves no record; code of the shipped build only (`#ifdef SHIPPED`) is not counted.
- State: 72 % at the start of 175, 87.5 % at its end (WEGA 3.1). In `findings.json` today: 273 programs, 49889 instructions not reached, each program with a reason (measured 2026-12-21 and before,
  on the programs of WEGA 3.1). But 221 of them (39540 instructions) have one common reason: above the aim of 80 to 90 % of a program (owner
  2026-12-20), the rest not looked at function by function. Whether that aim holds for ZEUS too is the owner's decision in phase 1.

## Phases (175: the emulator first, because every change of it or of the runner makes the store `.corpus` cold, about 2 hours)

0. The tool: corpuscov.py knows WEGA only (`ROOT = WEGA_ROOT`, `--show` without a system): it needs the system (ZEUS), its build and COVERAGE_ZEUS.md. Then the measurement on ZEUS, all corpora.
1. The list: go through the reasons in `findings.json` and what the measurement shows as new; complete the tables below, sorted by the instructions an entry opens. The owner decides what is built.
2. Phase A: all changes of the emulator, the models and the runner, each with a test of the emulator (`host/z8k-emu/tests`), tried with the corpora concerned; one cold checkall closes the phase.
3. Phase B: the cases, the corpora with the lowest coverage first. Each function not reached gets a case or a recorded reason; one commit per package. The emulator and the runner are not touched;
   what is missing is collected for one more change at the end (as B5, B6 of 175).
4. Measure again, `covnotes.py`, checkall.

## Emulator (`host/z8k-emu`)

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| a system call made to fail on purpose: fork, pipe, brk (malloc) without memory (e.g. `machine: fail CALL N`, not designed yet) | not counted: the common reason of 221 programs (below) names such calls as most of the rest, without a look at the single functions (a guess until phase 1); named for themselves: the SCCS commands, cc and scc | `findings.json` |
| the core file of a process that dies by a signal | adb (reads only core files a program writes itself) | 175 "Not built" |
| read and write errors of a floppy (files have them: `machine: space`, `machine: bad`; whether `bad` on the image is enough is not measured) | dosmkdir (1017 instructions not reached in all), dosrmdir (292), tar readarchiv | `findings.json` |
| formatting a floppy (the format program of the 8-bit part) | tar writearchiv | 176, `findings.json` |
| a record of coverage for a process ended by SIGKILL | update (all its code runs in one), timeouts | 175, `findings.json` |
| the search permission of the directories along a path, for the user of the machine | no witness yet | README, "Users" |
| the limit of all the memory of a process (umemory); the traps of the MMU for other reasons; EDEADLOCK; ".." above a mounted directory, writing to a mounted file system | no witness yet | README |

## Runner, models, tools and cases

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| `mkmachine.py` for the kernel of ZEUS: the memory of the machine (process table and the rest) | whodo, mandbmgr, killall: run on WEGA only; later every program that reads /dev/kmem on ZEUS (ps, pstat, crash: its corpus has only the way of a dump) | 235 |
| `corpusrun.py`: `<` in a line `step:` is no redirection (the program gets `<` and the name as arguments); refuse it, or do it | about 24 corpora have such lines (300, 450, LOAD, SEND, more, uucico, uux, ...: `grep "^step:.* < " compare/*/tests.txt`): what they test today is a message about the arguments, to be looked through one by one; nroffzeus, troffzeus take the cases of nroff, troff with it | 230 |
| a tape (streamer, cartridge) in the emulator: rewind (ioctl MTIOSB), the block mode of the streamer (MTIOBLKF), the devices rct0 and frmt0 and the numbers of ZEUS's /dev (rmd is 4 there), the system calls 65 and 66 (sread, swrite: a read or write of which another process is told); end of the tape (EIO with the code 6 of the driver, `deverr`), file marks, ioctl CTIOFF/CTIOFR | volcopy (the streamer, the way back from a tape; compare/volcopy works with `ln /dev/rmd2 /dev/rct0`); dump, restor, tar of ZEUS: the change of the tape, `restor d`, `tar` with several archives have no case | 230 |
| an answering peer (`machine: line tty2 SCRIPT` could play it; a case, perhaps nothing to build) | talk (timout, ex) | 176, `findings.json` |
| tar "insert previous disk" (r and u over the start of a disk): a case or the floppy model, not measured | tar backarchiv, diskend | 176, `findings.json` |
| `settle` (corpusrun.py) takes a daemon for done when its processes sleep twice 0.1 s apart: under load a chain of processes can stand still that long and go on (seen about once in 1000 cases) | dqueuer `reparse`, `request-dispatched` (they wait in a host line now); every case with a daemon | checkall of 2026-12-24 |
| more terminals than the console in a broadcast (the lines exist since 175 A5: perhaps only a case) | shut | `findings.json` |
| files larger than ten blocks on an image (a case) | icheck pass1 | `findings.json` |
| `corpusrun.py` ends with a UnicodeEncodeError when it prints a DIFF whose bytes are not text (remedy so far: `PYTHONIOENCODING=utf-8:surrogateescape`) | fortune, backgammon and every program with binary output | games, 2026-12-24 |
| `corpusrun.py` stopped from outside (`timeout`, TaskStop) leaves its emulators running; a program that never ends then uses a processor for hours | wump, arithmetic, learn | games, 2026-12-24 |
| learn on WEGA has no corpus: the original of ZEUS speaks English, ours German. The cases of compare/learn with the texts taken out, or the walk over all lessons and the sample programs of the course C as answers (done by hand 2026-12-24) | learn | 240 |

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
