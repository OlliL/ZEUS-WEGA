# `compare/` – everything we know about a program besides its source

*(Deutsche Fassung: [README.de.md](README.de.md))*

This tree holds ZEUS 3.3 and WEGA 3.3, the UNIX of the Zilog System 8000 and of the East German P8000 computer. The sources live in `src/`. This directory,
`compare/`, holds everything else that belongs to a program: how it is tested, what was found out while it was reconstructed (up to release 3.21 the rebuilt
programs were **byte for byte identical** to the originals), and how its source relates to UNIX System III.

`src/` must stay a clean source tree that could be copied onto a real machine and built there. That is why none of the material here lives next to the sources.

This file explains what you find here and, in most detail, how the **corpus** works and how you write one yourself.

---

## Contents

1. [What is in this directory](#1-what-is-in-this-directory)
2. [Findings: `findings.json`, `FINDINGS.md`, `SYSIII.md`](#2-findings-findingsjson-findingsmd-sysiiimd)
3. [`progcfg.py`: settings of the reconstruction tools](#3-progcfgpy-settings-of-the-reconstruction-tools)
4. [The corpus: the idea](#4-the-corpus-the-idea)
5. [Running a corpus](#5-running-a-corpus)
6. [How a case runs, step by step](#6-how-a-case-runs-step-by-step)
7. [Three ways to write cases](#7-three-ways-to-write-cases)
8. [Reference: the case file](#8-reference-the-case-file)
9. [Reference: `corpus.py`](#9-reference-corpuspy)
10. [Tutorial: a corpus from scratch](#10-tutorial-a-corpus-from-scratch)
11. [Writing good cases](#11-writing-good-cases)
12. [What the emulator can and cannot do](#12-what-the-emulator-can-and-cannot-do)
13. [Troubleshooting](#13-troubleshooting)
14. [Glossary](#14-glossary)

---

## 1. What is in this directory

There is one subdirectory per program (or per group of programs that share one corpus). The name is the name of the
program: `compare/tar/` belongs to `/bin/tar`, `compare/cpp/` to `/lib/cpp`. A program that is one source file in
`src/common/cmd` (like `rm.c`) has its own directory here too.

| File or directory | What it is | Written by |
|---|---|---|
| `corpus.py` | The definition of the program's corpus: which program, on which systems, which cases. | by hand |
| `expected.txt` | The recorded results of all its cases, in full. | `corpus.sh record` |
| `tests.txt` | Cases written as blocks of one text file (dc, rm, rmdir, mv, tar). | by hand |
| `cases/CASE/` | Cases written as one directory each: a file `case` and the starting files in `in/` (ar). | by hand |
| `fixtures.py`, `tree.py`, `test/`, `link/`, `cmdlines.txt` | Material from which a corpus makes its cases: test programs, object files, command lines. | by hand |
| `findings.json` | Per function of the program: where it lies in the original binary and whether our compiled function is identical. | tools + by hand |
| `FINDINGS.md` | A readable report made from `findings.json`. | generated |
| `SYSIII.md` | How the WEGA source relates to the System III source it was derived from. | by hand |
| `progcfg.py` | Settings of the reconstruction tools in `host/recon/` (addresses, modules, compiler). | by hand |
| `NOTES.md`, `HANDOFF.md`, `MODULES`, `ADDRESSES`, `DATA` | Working notes of a long reconstruction (popt, cas). | by hand |

Not per program:

- **`CORPORA`** – the list of programs whose corpus `checkall` runs, the slowest first. A new corpus joins by one line here; nothing is found automatically.
- **`objects/`** – the test objects, archives, libraries and small programs the corpora work on (`out/`), with their sources and `make.sh ROOT`, which makes them
  all again. They were made once and stay as they are, so that a change of the compiler or the libc does not change the input of `nm`, `ld` or `ar`.
- **`compiler/`** – the inputs of the compiler passes and of the assemblers: sources written and generated to reach the branches of the passes (`tools/`: how they were
  found), the intermediate code only a generator makes, and `passes.py`, which makes the cases of them. A file `loops` names the runs that never end.
- **`binutils/tree.py`** – a shared helper of the corpora of `size`, `strip`, `nm` and `ranlib`.

No corpus reads a source of `src/` or a file of an original system.

---

## 2. Findings: `findings.json`, `FINDINGS.md`, `SYSIII.md`

Reconstructing a program means writing C source that the *old* compiler of its time turns into exactly the original
machine code. While that work goes on, we need to know, function by function, how far we are.

**`findings.json`** has one entry per function of the program:

```json
"iputb": { "file": "ifile.c", "orig": "0x0042", "status": "exact" }
```

- `file` – the source file the function is in,
- `orig` – its address in the original binary,
- `status` – `exact` (our compiled function is identical, jump and call targets included), `masked` (identical except
  for one known difference of the old assembler, `call` against `calr`), or `open` (still different),
- `note` – only when there is something odd to know: a guessed name, dead code, an unusual source form.

The head of the file says which compiler and which comparison were used, and at which commit it was measured. The
statuses are written by `host/recon/findings.py`; the notes are written by hand.

`coverage` (increment 175) says how much of the program's own code its corpus runs on the original: the instructions
reached, the functions not run completely, and why the rest has no case (`reason` of the program, or of a function).
`host/tools/corpuscov.py` measures, `host/tools/covnotes.py` takes the measurement in (the reasons are kept) and sets
the reasons; a program without other findings has a `findings.json` with the coverage alone.

**`FINDINGS.md`** is generated from `findings.json` (`host/recon/findings.py NAME`). Never edit it by hand.

**`SYSIII.md`** compares the WEGA source with the System III source it comes from (and with the Plexus sources, a
related Z8000 UNIX): how many lines are equal, what WEGA added, and where the source had to take an unusual form to
give the original bytes.

Bugs found in an original program are *not* recorded here. They go into one central table, "Bugs and quirks of the
originals", in `host/KNOWLEDGE.md`.

---

## 3. `progcfg.py`: settings of the reconstruction tools

The tools in `host/recon/` (disassembly, function-by-function comparison, models of the old compilers) take a program
by name and read its `progcfg.py`: the path of the original, where its own code ends and the library begins, the list of
modules in link order, which compiler built it. `host/recon/README.md` explains the fields. The corpus does **not** use
this file; it has its own `corpus.py`.

---

## 4. The corpus: the idea

The corpus answers one question: **does the program still do what it did?** Its cases were written against the originals of ZEUS 3.21 and WEGA 3.1, which ran in
the emulator `host/z8k-emu/z8k-emu` beside the rebuilt programs until every difference was gone or explained (increments 110 to 300). Then the results of our programs were
**recorded**: `expected.txt` holds, for every case, what each step printed, its exit status, and every file left behind, with its contents. Since then no original is needed.

A run compares:

- the **native** program, built from `src/`, in the root of its system in the emulator, with the recorded result;
- the **host** program (the C99 ports of the compiler chain, `host/`), where there is one, with the native one on the same case. A fault both have shows against the recording, a
  fault of one of them shows between the two.

A recorded result is changed only for a change that is meant, with its reason and its issue in the commit (HOWTO_reconstruct.md, V33-7): `git diff` of `expected.txt` shows exactly what the user will see.

### A case

A **case** is one small, self-contained test: a directory with starting files and a list of **steps**. A step runs one
program with arguments. Example (the case `mv-dir` of mv):

```
-- d1/f                  ← a starting file d1/f (empty)
-- case
step: mv d1 d2           ← run mv
expect: missing d1       ← what must be true afterwards
expect: file d2/f contains ''
expect: exit 0
```

---

### Systems

`SYSTEMS` of `corpus.py` names the systems the corpus runs on (`('zeus', 'wega')`, or one of them). A case runs on every one of them, or only on those its `system: NAME ...` lines name; a
name the corpus does not declare is an error, never a skip. A result that is the same on both systems stands once in `expected.txt` (`== CASE`), else per system (`== CASE (zeus)`).

---

## 5. Running a corpus

The programs run in a **root**: the installed tree of their system. `make -C host checkall NAME=33` leaves both in its directory; a link makes them the default:

```sh
ln -s /tmp/wega_check.33/root.zeus tmp/root.zeus
ln -s /tmp/wega_check.33/root.wega tmp/root.wega
```

(or `python3 host/tools/mkroot.py INSTALL zeus OUT` from any install tree; `SHIP_ZEUS`, `SHIP_WEGA` name others). Then:

```sh
host/tools/corpus.sh tar            # the corpus of tar
host/tools/corpus.sh -f slash rm    # only the cases whose name contains "slash"
host/tools/corpus.sh                # every corpus listed in compare/CORPORA
```

A changed program goes into the root by its install target (`make install PREFIX=ROOT` in its directory, with the tools of `make -C host wbin`).

```
yacc: 36 of 36 as recorded, 18 cases on the host too, 6 s
```

A difference is shown as a diff between the recorded result (`-`) and the one of now (`+`); `HOST differs from native` is one between the two programs. Exit status 1 when there is any.

### Recording

```sh
host/tools/corpus.sh record -f slash rm     # these cases, the others stay
git diff compare/rm/expected.txt
```

Every case runs twice; one whose two results differ is reported as `UNSTABLE` and has to be repaired. To look at results without touching the recorded ones, for example while writing cases:
`REFDIR=/tmp/x host/tools/corpus.sh record rm` writes `/tmp/x/rm.txt`.

### Options and environment

| Option / variable | Meaning |
|---|---|
| `-s zeus`, `-s wega` | only that system |
| `-f TEXT` | only cases whose name contains TEXT |
| `-v` | the whole difference, not its first lines |
| `-n` | not the host program |
| `SHIP_ZEUS`, `SHIP_WEGA` | the roots (default `tmp/root.zeus`, `tmp/root.wega`) |
| `JOBS`, `CORPORA` | how many cases of a corpus, how many corpora run at the same time |
| `CORPUS_TMP` | where the work directories go (default a directory in `/dev/shm`) |
| `CORPUS_KEEP=DIR` | where native and host differ: what both left behind and printed is kept below DIR |
| `REFDIR=DIR` | `DIR/NAME.txt` instead of `compare/NAME/expected.txt` |

### `expected.txt`

```
== slash-dot
host 0: exit=0
step 1 rmdir: exit=0
d 755 d
```

The head comment of `host/recon/corpusref.py` describes the format. Everything is there in full, binary files as a hex dump; only what repeats is written once.

---

## 6. How a case runs, step by step

Knowing this helps to understand every message of the runner.

1. **Starting files.** The case's starting files are copied into a fresh directory, `CORPUS_TMP/.../prog/CASE.0`, for the host program `.../host/CASE.0`: directories **of the same
   length and name**, so that a program that prints or stores its working directory gives the same bytes everywhere.
2. **The steps run in order**, each in that directory, with `umask 022`:
   - `step: PROG ARGS` – `z8k-emu -r ROOT -0 PROG /PATH ARGS` (e.g. `/bin/tar`), for the host program the Linux binary directly. `argv[0]` is the word as typed (`-0`), as a shell would give it.
   - `step: OTHER ARGS` (a program that is not the one under test, e.g. `step: ls -l`) – `/bin/OTHER` of the root, on both sides: it is a tool of the case, not tested.
   - `host: LINE` – a line of the Linux shell (`sh -c`), for preparation: making files, setting times and modes.
3. **Recorded** per step: stdout, then stderr (marked `-- stderr`), and the exit status. After the last step: every entry of the directory (type, mode, contents, link count – not owner and
   not times) and every file the case wrote into the root: the emulator keeps those in a layer of the case, the root itself never changes. A write into the root that the case does not declare
   fails it (`ROOT_WRITES`, section 8).
4. **Expectations** (`expect:` lines) are checked on every run of the native program.
5. **Compared** with `expected.txt`, and the host program with the native one.

---

## 7. Three ways to write cases

All three produce the same kind of case; pick what fits the program.

### a) `tests.txt`: many small cases in one file (recommended for commands)

Used by dc, rm, rmdir, mv, tar. One text file, one block per case. The format is read by `host/recon/casefile.py`.

```
== interactive
# man: -i asks for every file; a line starting with y removes it
-- a
-- b
-- answers
y
n
-- case
step: rm -i a b
stdin: answers
expect: output is 'a: b: '
expect: missing a
expect: file b contains ''
```

Rules of a block:

- `== NAME` starts a case. Keep names short (they become directory names).
- The lines after `== NAME` up to the first `-- ` line are the default input file (`t.in`, or what the corpus says,
  e.g. `t.dc` for dc). Most cases use named files instead.
- `-- FILE` – the following lines are the file FILE (a path like `d/sub/f` makes the directories). A `-- FILE` with no
  lines is an empty file.
- `-- case` – the following lines are case-file lines (section 8): `host:`, `step:`, `stdin:`, `expect:` …
- `-- expect` – the following lines are the **exact** whole output of the last step (becomes `expect: output is …`).
- A line starting with `#` is a comment of `tests.txt` (dc itself has no comments).
- `\ooo` in a file line is the byte with that octal value. Use it for bytes that an editor would lose: `\040` for a
  space at the end of a line, `\011` for a tab, `\344` for a byte above 127.
- Without any `step:` the corpus's default step is added.

The `corpus.py` of such a corpus is tiny (the whole one of rmdir):

```python
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'rmdir'
ORIG = 'bin/rmdir'
PROG = 'rmdir'
SYSTEMS = ('zeus', 'wega')	# the systems of the corpus (system: of a case picks among them)
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'rmdir t.in')
```

### b) `cases/CASE/`: one directory per case

Used by ar. Good when a case needs real binary starting files (put them into `cases/CASE/in/`) or is very long.

```
compare/ar/cases/libc.a/case
```
```
# ar: the table of contents of a libc.a
host: cp $CORPUS_OBJECTS/ns/libc.a .
step: ar tv libc.a
variant:
variant: TZ=MET-1MEST
variant: TZ=PST8PDT
expect: exit 0
expect: output contains doprnt.o
```

The runner finds these directories by itself; `corpus.py` needs no `generate()` for them.

### c) A generator in `corpus.py`

Used by the compiler passes, the linkers, cas. A function `generate(g)` yields cases: `g.case(src, prep, text, name=NAME)`, where `prep(src, dir)` is a Python function that puts the starting files into
the directory `dir` and `text` is the case file. `host/recon/casefile.py` has what most need: `casefile.objects({...})` (files of `compare/objects/out`), `casefile.one(g, NAME, FILES, LINES)` (a case of these
files and lines), `casefile.Tree(DIR, FILES)` (a whole directory of test objects); in `tests.txt` the lines `-- FILE < OBJECT` and `== object FILE < OBJECT` do the same. In `host:` lines `$CORPUS_OBJECTS` is
`compare/objects/out`. The passes of the compilers take all their cases from `compare/compiler/passes.py`:

```python
NAME = 'gopt'
ORIG = 'lib/gopt'
PROG = 'gopt'
CANDIDATES = {'host': 'host/cc/gopt/gopt'}

def generate(g):
    return passes.generate(g, PROG)
```

Variants of options: popt runs each case three times, plain, with `-l` and with `-d`:

```
step: popt $V in.s out.s
variant:
variant: -l
variant: -d
```

`$V` is replaced by the words of the variant line (an empty `variant:` line means: no words).

---

## 8. Reference: the case file

One field per line; a line starting with `#` is a comment.

| Field | Meaning |
|---|---|
| `step: WORDS` | Run a WEGA program in the emulator. Words are split like a shell does (quotes work), but there is **no shell**: no `>`, `|`, `;`, `$(...)` (an unquoted one is refused); only `< FILE` at the end works, the same as a line `stdin: FILE`. A word with `*`, `?`, `[` is expanded in the case directory. `$V` is the words of the variant. The first word is `PROG` (the program under test) or a name of `ALIASES`; any other first word runs `/bin/WORD` of the root. |
| `stdin: FILE` | The standard input of the step before (a file of the case directory). Without it, stdin is empty. |
| `env: NAME=VALUE` | Environment of the step before; before the first step: of every step. (A corpus whose prefix has steps, like the dos corpora, has no such place: put the `env:` line after each step that needs it. `HOME=.` makes `./.dos` of the case directory the drive file of the dos programs.) |
| `host: LINE` | A line of the Linux shell between steps (`sh -c`): preparation, `chmod`, `touch -d`, `ln`. `$WEGA_ROOT` (the root), `$WEGA_HOST` (`host/`) and `$CORPUS_OBJECTS` are set. Its output and exit status are recorded too. |
| `variant: NAME=VALUE … WORD …` | The case runs once per `variant:` line: `NAME=VALUE` pairs go into the environment, other words into `$V`. No `variant:` line: the case runs once. |
| `system: NAME ...` | The systems the case runs on (`wega`, `zeus`); default: every system of `SYSTEMS` in `corpus.py`. A name the corpus does not declare is an error. |
| `expect: exit N` | The last step ends with status N. |
| `expect: output contains TEXT` | Some step's output contains TEXT (quote it if it has blanks: `'unable to open'`). |
| `expect: output is TEXT` | The whole output of the last step is TEXT (`\n` for a newline). Stderr appears after `-- stderr\n`. |
| `expect: file PATH contains TEXT` | The file exists afterwards and contains TEXT (`''`: it just exists). |
| `expect: file PATH same-as OTHER` | Two files of the directory are equal (or `in/FILE` of a hand-written case). |
| `expect: missing PATH` | The file is gone afterwards. |
| `expect-wega: ...`, `expect-zeus: ...` | Any `expect:` that holds on this system only (a text with its name, its files). A case that only one system can run has `system:`. |
| `machine: console [keep]` | The minimal terminal: stdin and stdout of every step are the console (`isatty`, `ttyname` give `/dev/console`, the tty ioctls work). Needed by programs that run only on the system console (getud, putud, format). Its settings belong to one process; `keep`: to the case (every process and step sees what one of them set: stty). |
| (corpus.py) `ROOT_COPY = ['etc/mnttab']` | Files of the tree a case changes: every case gets a copy of its own in its layer over ROOT. The layer is compared (the files as guest paths, `/etc/mnttab`), but `expect: file` sees the case directory only: for an expectation a further step copies the file there (`step: /bin/cp /etc/mnttab mt`). A `host:` line finds the layer at `"$PWD.overlay"` (a file without write permission: `host: chmod 444 "$PWD.overlay/etc/mnttab"` with `machine: user 100 100`). Example: `compare/setmnt`. |
| (corpus.py) `ROOT_WRITES = ['usr/spool/at/']` | Paths of the tree (a directory with a trailing `/`) that the program may write without a copy of the case. Every other write into the tree (z8k-emu `Z8K_WRITELOG`) that the case did not put into the layer itself before the step (`ROOT_COPY`, `INSTALLED`, a `host:` line writing to `"$PWD.overlay"`) and that is changed at the end of the case fails it: "writes into the tree not declared". Changed means a new file or directory, other contents or another mode than the tree's, or a name of the tree removed; a temporary file the program makes and removes again (`/usr/tmp/clintNNN` of lint) is no change. A name of the tree the case must not find: an empty `"$PWD.overlay/DIR/.wh.NAME"` (a whiteout); `rm` in the layer does not hide the tree's file. A whiteout hides only the tree's file, not a file of the layer with the same name: a file of `ROOT_COPY` (its copy lies in the layer) must also be removed, `rm "$PWD.overlay/DIR/NAME"` (`compare/cron`, no-table). |
| (corpus.py) `INSTALLED = True` | The program is also called from shells: the host program too lies at its place in the tree (`ORIG` and the paths of `ALIASES`), in the layer over the root that every case has (z8k-emu `Z8K_OVERLAY`). A shell script is run as `execvp()` of the libc does it (`whichshell`): by `/bin/csh` when its first byte is `#`, else by `/bin/sh`, with `$0` that path. What a case writes into a directory of the layer stays in the layer (the tree is not changed). |
| `machine: drive N FILE [ro]` | Floppy drive N (0..3) is the image FILE of the case directory (`ro`: write protected for the 8-bit part): every `/dev/fd*`, `/dev/rfd*` of that drive reads and writes it. A UDOS disk is made by `host: python3 $WEGA_HOST/tools/udosfs.py format FILE` (and filled with `udosfs.py put`). |
| `machine: tape ctN\|mtN FILE [size=BYTES]` | (zeus) The tape FILE of the case directory is in the drive: ct0 is `/dev/ct0`, `rct0`, `nrct0`, `tardev`, `dumpdev`; the names of mt a case makes with `step: /etc/mknod /dev/rmt0 c 3 192` (the numbers: `/etc/mkmt`). FILE is a SIMH `.tap`: `host: : > t.tap` a blank tape, `chmod 444` a write protected one, no file no tape. size: the bytes per track (the cartridge has four, a record is always written whole), for the end of the tape. `host: python3 $WEGA_HOST/tools/tapfiles.py t.tap` takes the tape apart into its files (`t.tap.0`, ...), `... t.tap make FILE[:RECORD] ...` makes one. Examples: `compare/dumpzeus`, `compare/volcopy`. |
| `operator: [at 'TEXT'] [insert driveN\|ctN\|mtN FILE] [type 'TEXT']` | (after a `step:`, any number, in order) What the operator does when TEXT has appeared in the step's output (after the text of the action before; without `at`: when the step starts): puts the disk FILE of the case into drive N (it stays there for the next steps), types TEXT on the standard input (`\n` a newline). The step's stdin stays open until the last action. Example: `compare/tar/tests.txt`, the disks cases (an archive over two disks). |
| `machine: ud` | `/dev/ud` is the 8-bit part of the P8000 (`host/z8k-emu/models/ud8.py`) with the drives of the case; what it prints on its own console appears at the end of the record as `8-bit console:`. Needs `machine: console` (as on WEGA). |
| `machine: line NAME SCRIPT [modem]` | The serial line NAME (`tty0`, `tty2` ... `tty7`) with a peer at its other end: SCRIPT is a file of the case, a command per line (`expect TEXT`, `send TEXT`, `hangup`, `system DIR PROGRAM`: a second WEGA with the line as its terminal, ...: the text of `host/z8k-emu/models/line.py`); `none`: nobody is there. What the programs sent is afterwards in `SCRIPT.log`. `modem`: the peer is the carrier (examples: `compare/{cu,ct,remote,uucico}/tests.txt`). |
| `machine: eprom FILE TYPE [board=N] [short] [busy=S]` | The EPROM programmer behind `/dev/ud` (needs `machine: ud`): the EPROM of TYPE (`e2708` ... `e27512`) in its socket is FILE (made erased, all FFH, when it is missing); `board=1` the old card, `board=2` the new one (default); `short`: the card reports a short circuit; `busy=S`: the card works S seconds on every request, so that a `signal:` reaches the program while it waits (example: `compare/pburn/tests.txt`, the signal cases). |
| `machine: device NAME BACKEND [excl] [console]` | A device of WEGA's `/dev` with a backend of the emulator (`image:FILE` of the case directory, `host:`, `proc:`, `console`; `host/z8k-emu/README.md`). The disks: `md2` and `rmd2` are one partition. |
| `machine: kernel`, `segment`, `ram`, `set`, `raw`, `proc`, `inode`, `file`, `text`, `tty`, `regs`, `dump` | The memory of the machine: the kernel's tables as the case describes them (`host/tools/mkmachine.py`: the words of each kind; the layouts of the structures measured with the kernel's compiler, `kernel_layout.json`; the symbols and the initialized data from `/wega`). `/dev/mem`, `/dev/kmem` and the swap partition read it, `dump FILE` writes it as a crash dump into the case directory (`ps -k`, `pstat`). Example: the template `dump` of `compare/ps/tests.txt`. Every machine has its memory (without such a line the kernel's data of `/wega`) and in it the live process table: the guest processes of the run. |
| `machine: segment0` | A segmented program without a segment 0 gets one of zeros: null pointers are followed, where the machine gives SIGSEGV (`compare/gopt`). |
| `machine: board SWITCH [FLAGS [DRIVE]]` | The CPU board of a System 8000 as syscon tells it, and the type of its disk drives (`compare/model`). |
| `machine: fail PROG CALL N [ERRNO]` | The Nth system call CALL (`fork`, `pipe`, `break`, or a number with its ERRNO) of PROG (the last component of its path) fails: the messages of a program without processes or memory (`host/z8k-emu/README.md`). |
| `machine: mount DEV DIR` | A file system mounted when the machine starts (the device of the files below DIR, st_dev); without one WEGA's md2 /, md0 /usr, md3 /tmp. |
| `machine: pids` | The process numbers of a step are the same in every run (100, then by the tree of forks): passwd's salt, the temporary names of a program. `pids.N/log` of the run's machine directory (`-k`, or `--show`: `CORPUS_TMP/corpusrun/NAME/show/run.0.machine`) names them. A `kill` reaches only a process of the same step (one of an earlier step goes to `kill.log` only): a daemon is started and killed in one shell step (`compare/update`). |
| `machine: time SECONDS` | The clock of the guest stands at SECONDS since 1970: times a program writes or prints do not change between the runs. |
| `signal: SIG after SECONDS` / `signal: SIG at 'TEXT'` / `signal: SIG at file NAME 'TEXT'` | (after a `step:`) The signal SIG (a WEGA name: `HUP INT QUIT ILL TRAP IOT EMT FPE KILL BUS SEGV SYS PIPE ALRM TERM USR1 USR2 CLD PWR`, or its number) goes to the process group of the step, as ^C of a terminal: after SECONDS, or as soon as TEXT has appeared in its output, or in the file NAME of the case directory (a program that writes to a device image: `compare/write`); then it waits until the processes are blocked, 3 s at most (stdout through a pipe is buffered: TEXT is found only when the program flushes it). The step's stdin stays open until then, so a program that reads waits. The program's handlers run as on WEGA. A step killed by a signal records `exit=-N` with the WEGA number N (`expect: exit -3`). Example: `compare/dc/tests.txt`, cases `interrupt` and `sigquit`. |
| `machine: user UID GID` | The steps run as the WEGA user UID with group GID (0 is root) whatever the host user is: the emulator decides permissions by the kernel's rules, the files of the case belong to UID, GID, those of the tree to root (`host/z8k-emu/README.md`, "Users"). A host program runs as the host user: it does not run these cases. Cases a host program cannot run for other reasons are named in `NATIVE_NA` of `corpus.py` (fnmatch patterns; `compare/as`: the ovl_ cases of the overlay files, which plzasmz8000 does not have). A set-user-id program (mv, rmdir) is root as on the machine. Examples: the user cases of `compare/tar/tests.txt`, `mv`, `rm`, `rmdir`, `compare/ar/cases/user*`. |
| `machine: use NAME`, `machine: drop KIND KEY` | (`tests.txt`) The machine lines of the template `== machine NAME [default]` (`host/recon/casefile.py`; `default`: of every case without a `use` line, `use none`: no template) before the case's own; a later line of the same kind and key replaces an earlier one (the template's, the prefix's of `corpus.py`), `drop` removes one. Every case runs on a machine: WEGA's `/dev`, never the host's. |

Expectations prove that a case really tests what it claims (more in section 11).

---

## 9. Reference: `corpus.py`

| Name | Required | Meaning |
|---|---|---|
| `NAME` | yes | the name of the corpus |
| `ORIG` | yes | the program, a path in the root without the leading `/` (`'bin/tar'`), or one per system: `{'zeus': ..., 'wega': ...}` |
| `PROG` | yes | the word that means "the program under test" in `step:` lines |
| `SYSTEMS` | yes | `('zeus', 'wega')`, or one of them |
| `CANDIDATES` | | `{'host': 'host/ar/ar'}` – the host program, compared with the native one |
| `HOST_KNOWN` | | `{'syntax-3': 'issue #59'}` – cases (patterns) in which the host program is known to do something else, and why. An entry whose case no longer differs fails. |
| `ALIASES` | | one program, several names: `{'cp': 'bin/cp', 'ln': 'bin/ln'}` (word → path); mv chooses its work by its name. |
| `generate(g)` | | yields generated cases (section 7c, or `casefile.generate` for `tests.txt`) |
| `normalize(what, data)` | | makes undefined parts equal before comparing: `what` is `'output'` (a step's output, a string) or a file name (its bytes). dc uses it for addresses its debug command prints. |
| `after_step(argv, rc, out, err, dir)` | | runs after every step, may cut output or remove files the program leaves undefined; returns `(out, err)`. |
| `TIMEOUT` | | seconds per step (default 600); a step that runs longer ends with exit status `-999`. When its processes only slept, the case runs once more (`RUN AGAIN` in the log), unless it expects `exit -999`. The limit is meant for an idle machine: a step that wants to compute and does not get the processor goes on, up to five times the limit. A loop that is meant to be there is recorded as such: give the corpus a short limit. |
| `IN_TMP` | | `True`: the case directory is the guest's `/tmp/CASE` (needed when a program asks `/bin/pwd` where it is, like tar). |
| `HOST_ENV`, `host_setup(dir)` | | environment and setup of the host program (the passes a driver finds beside it). |
| `host_keep(dir)`, `host_fixed(name, native, host, kept, dir)` | | for a host program that has fixes the native one lacks: the name of the fix that explains every difference, else `None` (`compare/plzsys/plzhost.py`). |

---

## 10. Tutorial: a corpus from scratch

This walks through making a corpus for a small command. We use `rmdir` (it exists already, so you can compare your
result with `compare/rmdir/`).

### Step 1: know the program

Read the **manual page** (in the root, with `pcat`):

```sh
host/z8k-emu/z8k-emu -r tmp/root.wega /usr/bin/pcat /usr/man/man1/rm.1    # rmdir is described in rm(1)
```

Then read the **source** (`src/common/cmd/rmdir.c`). Write down:

- everything the manual promises (each option, each form of call),
- every message the source can print, and how to reach it,
- everything odd: limits (buffer sizes), unusual tests, places where the source looks wrong.

For rmdir the source shows, among others: a usage message with exit status 2; "non-existent", "not a directory",
"not empty", "unreadable", "no permission", "cannot remove current directory", "cannot remove . or .."; and a
peculiar test for `.` and `..` (it looks at `strrchr(name, '/')`, which points at the slash, so `rmdir d/.` slips through).

### Step 2: make the directory and `corpus.py`

```sh
mkdir compare/rmdir
```

Copy the small `corpus.py` from section 7a and change `NAME`, `ORIG`, `PROG`.

### Step 3: write the first cases

`compare/rmdir/tests.txt`:

```
== empty
# man: rmdir removes the named directories, which must be empty
-- case
host: mkdir a b
step: rmdir a b
expect: missing a
expect: missing b
expect: exit 0

== not-empty
# src: "rmdir: NAME not empty" on the standard error, exit status 2
-- d/f
-- case
step: rmdir d
expect: output contains 'rmdir: d not empty'
expect: exit 2
```

Write the expectations **from the manual page and the source** – before you run anything.

### Step 4: look at what the program does

```sh
REFDIR=/tmp/x host/tools/corpus.sh record rmdir; less /tmp/x/rmdir.txt
```

For every case, check what the program did against what you expected:

- **Expectation holds** – fine.
- **Expectation fails** – find out why *in the source*. Either your expectation was wrong (fix it, and write in the comment what you learned), or the program has a bug: it becomes an issue
  (HOWTO_reconstruct.md, ISS-1), the case stays and expects what the program does today.
- Never copy the output into an expectation without understanding it. Then the expectation would prove nothing.

### Step 5: record

```sh
host/tools/corpus.sh record rmdir
host/tools/corpus.sh rmdir
```

Read `compare/rmdir/expected.txt` once from top to bottom before you commit it: from now on it says what is right.

### Step 6: prove the corpus finds mistakes (mutation test)

A corpus that never fails is worthless. Make a deliberately broken copy of the program, put it into a copy of the root (`SHIP_WEGA`) and run the corpus: it must report differences. For rmdir, change
`exit(Errors? 2: 0)` to `exit(Errors? 1: 0)`:

```
DIFF rmdir mixed (wega)
    -step 1 rmdir: exit=2
    +step 1 rmdir: exit=1
```

How much of the program the cases reach: `host/tools/corpuscov.py`.

### Step 7: add it to checkall

Add a line `rmdir` to `compare/CORPORA`.

---

## 11. Writing good cases

### Every case must test something real

A case that fails for a reason of its own (a feature the emulator lacks, a typing error in a `host:` line) gives the same result in every run, and nothing was tested. Example from history: a case of ar whose shell loop had a typing error made
no archive at all. Only an expectation (`expect: file x.a contains …`) revealed it.
So: **every case gets at least one expectation** that shows the program really did the thing the case is about.

### Expectations come from the manual and the source

Not from a run of the program. When it disagrees with you, manual and source decide who is right. Write what you
learned into the case's comment, e.g.:

```
# src: % is the remainder of the quotient computed with the scale k (with 2k, 7.5/2 = 3.75 leaves 0)
```

### Cover both sides of the program

- **The public interface**: every option and form of call in the manual page, the examples of the manual, every
  diagnostic it lists.
- **What the source has besides**: hidden options, every message, limits, odd paths. Mark each case in its comment
  with `man:` or `src:` and the function it is about.

### Make cases deterministic

A case runs again and again, at different moments, in different directories and on machines with a different load. Everything that
changes between runs makes it unstable:

| Danger | Remedy |
|---|---|
| **The other end of a line** (`machine: line`). How much it has read when the line closes depends on the load. | The model reads all that was sent before the line closed; behind `hangup` its log ends at the last `expect`. |
| **Times.** A file made by a `host:` line has the current time; programs that store times (tar) then differ. | Set times: `host: touch -d '1988-03-04 05:06:07 UTC' FILE`. The tar corpus does it for every file of every case. |
| **The order of directory entries** depends on the file system. | The emulator gives them sorted; a `host:` line has to sort (`LC_ALL=C`). |
| **Process ids** (temporary file names). | Do not let them into the output; use `normalize()` if a program prints them. |
| **Leftover memory** (uninitialised buffers written to files). | `machine: pids`, a fixed environment; what remains is normalised. |
| **Addresses** printed by debug commands. | `normalize()` (dc does this for `Y`). |
| **Blanks at line ends** in `tests.txt`. | Editors remove them: use `\040`. |

### What must not become a case

Behaviour that depends on the **memory layout of the binary** – writing past an array, reading memory never written: the next change of the compiler or the libc changes it. It is an issue; the case goes, or
`normalize()` cuts what is undefined. It is named in the head comment of `corpus.py` ("Not in the corpus: …"), as is behaviour the emulator cannot provide yet.

### Known bugs are recorded

If the program has a bug nobody has fixed yet, the case stays and the bug is the recorded result; the fix changes it, in the same commit. Example: dc loops for ever on a
number with two decimal points (`1.2.3`); the case `two-points` expects exactly that (`expect: exit -999`, the timeout).

---

## 12. What the emulator can and cannot do

The emulator (`host/z8k-emu/`, details in its `README.md`) runs a WEGA program as an ordinary Linux user:

**It provides:** arguments, environment, files below the WEGA tree and the working directory, `fork`/`exec`/`wait`,
pipes, directories in the WEGA format, a fixed time on request (`machine: time`), the guest `/tmp` as its own directory,
and some models built for corpora: a link to a directory (`mv dir1 dir2`), the guest `/tmp` as a mount so that
`/bin/pwd` works (`IN_TMP`), WEGA's `/dev` with floppy images and the 8-bit part behind `/dev/ud` (`machine: drive`, `ud`), and a
minimal console (`machine: console`).

**It does not provide (yet):** a terminal that acts on its settings (echo, raw mode, a screen: vi), the
owners of the original tree (with `machine: user` its files belong to root), a core file when a program dies by QUIT, SEGV and the
like. Without `machine: console`,
`isatty` is false – `rm` therefore acts as with `-f`. A program that needs one of these needs a **model** in the emulator first. Following the project's
rule, a model is built when the first program needs it, with tests of its own (as a kind of `machine:` line).

**Mounting is read only.** `mount` and `umount` of the emulator (`Z8K_MOUNTS`, used by the corpus of `mfs`) unpack a file
system image and show it; what a program writes there is lost at `umount`, the image does not change. A **writing mount**
is built when `mount` itself is rebuilt (the program that needs it). Until then a corpus lives with the limit: the corpus of
`new.install` makes the file systems with the original `mkfs` and `labelit` on images and mounts them with `mfs`, checks the
images, the boot block, the messages and the files of the layer over the tree, but not what `makelost+found /tmp` and
`/z` write into the mounted systems (only that the script reports it).

---

## 13. Troubleshooting

**`DIFF NAME CASE (SYSTEM)`** – the program does something else than recorded: a diff, `-` recorded, `+` now (the first lines; `-v`: all).

**`CASE (SYSTEM): HOST differs from native`** – the C99 port and the native program differ. `CORPUS_KEEP=DIR` keeps what both left behind.

**`CASE (SYSTEM): …` with the text of an expectation** – it does not hold. Read the source, then decide who is wrong.

**`UNSTABLE`** (while recording) – two runs gave two results. Something is not deterministic (see the table in section 11).

**`recorded, but no case` / `no recorded result`** – the cases have changed, `expected.txt` has not.

**A case fails only under load** – run it alone (`-f`). `CORPUS_SC_TRACE=NAME,...` writes the system calls of every process of the cases of these corpora beside each
case directory (`CASE.0.sctrace`: host pid, call, r0-r3, result, the host path of each open).

**`a file of compare/objects is missing`** – a `host:` line names one that is not there.

**A step ends with `exit=-999` and `timeout`** – it ran longer than `TIMEOUT`. A loop in the case? (In dc, `[lyx]sy lyx`
loops for ever: a tail call does not nest.)
The name of a case longer than 12 characters? Its directory is `NAME.0`, and UNIX keeps 14 characters of a name: `pwd` in the guest gives a path that does not
exist (mkmenu `overwrite-yes`). A list that has other files on ZEUS than on WEGA (vnews: `.contents`)? A loop that is a bug of the program: the case says `expect: exit -999`.

**`processes left running after the last step`** – the case left a process behind (a daemon); the runner kills it after
20 s, and the case is wrong. Stop it inside the case (`machine: pids`, section 8). Never `kill` a number the run does not
have: `kill 0` (a wrong word as the number) ends the whole run and leaves its processes; one that ignores TERM (update) is
ended by `kill -9` with its host PID.

**`CASE …: unknown field` / `unknown expect`** – a typing error in the case, or a quoting problem: `expect: output
contains unable to open` has too many words; write `'unable to open'`.



---

## 14. Glossary

| Term | Meaning |
|---|---|
| **native program** | The program built from `src/`, a Z8000 program, run in the emulator. |
| **host program** | The C99 port of a program of the compiler chain (`host/`), run directly. |
| **root** | The installed tree of a system, the `/` of the emulator (`host/tools/mkroot.py`). |
| **recorded result** | What `expected.txt` says a case does. |

| **case** | One test: starting files, steps, expectations. |
| **step** | One run of a program inside a case. |
| **variant** | The same case once more with other environment or options. |
| **expectation** | A statement about the run that must hold (`expect:`). |
| **checkall** | `make -C host checkall NAME=33`: builds both systems; `checkall-full`: runs every corpus on them too. |
| **model** | A part of the emulator that imitates something of the WEGA system the host does not have the same way (directory links, `/tmp` as a mount; later a terminal, devices). |

See also: `host/recon/corpusrun.py` (one run of a case; its head comment is the formal reference), `host/recon/corpusref.py` (recording and comparing), `host/recon/casefile.py`
(the `tests.txt` format), `host/increments/110-corpus-architecture.md` (the design and its decisions),
`host/z8k-emu/README.md` (the emulator).
