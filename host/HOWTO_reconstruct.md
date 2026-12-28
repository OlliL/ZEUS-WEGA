# HOWTO: the rules of the project

All rules stand here and only here (owner 2026-12-24). Every rule has a number (`CHECK-2`): name it when you apply it, when one is broken, and when another
document or a script needs it; never copy its text.

**How to use it:** read chapter 1 always. Then find your task in the table and read that chapter in full before the first step. `grep -n 'CHECK-' host/HOWTO_reconstruct.md` lists the rules of a chapter.

| I am about to ... | Read |
|---|---|
| do anything | [1 General](#1-general-gen) |
| work on the branch `zeus33` (ZEUS/WEGA 3.3) | [13 Release 3.3](#13-release-33-v33), it replaces rules of the other chapters |
| put a new or changed source somewhere, use `#ifdef WEGA`, `ZEUS`, `SHIPPED` | [2 Source and systems](#2-source-and-systems-src) |
| reconstruct a program | [3 A program](#3-a-program-rec), then 5, 7 |
| reconstruct a library, or choose the libc of a program | [4 Libraries](#4-libraries-lib) |
| understand a difference to the original | [5 A difference](#5-a-difference-to-the-original-dif) |
| add or change a switch or a version of an old compiler | [6 The old compilers](#6-the-old-compilers-cc) |
| write or run a corpus | [7 Corpus](#7-corpus-corp) |
| run checkall, or any check | [8 Checks](#8-checks-check) |
| report a bug of the original, close an issue, write the changelog | [9 Issues and changelog](#9-issues-and-changelog-iss) |
| write a note, a finding, a document | [10 Documents](#10-documents-doc) |
| commit | [11 Commits](#11-commits-git) |
| finish a program, a session, an increment | [12 Finishing](#12-finishing-end) |

Marks: **[script]** a script enforces it; **[could]** a script could, none does yet. The names of the chapters before 2026-12-24, as older documents use them: "Evidence rules" = 6, "Phase A" = 3,
"Phase B" = 5 and 6, "Which check" = 8, "The place of a program" = SRC-3, "No source" = REC-7, "Which compiler" = CC-4.

## 1 General (GEN)

- **GEN-1** The goal: `make install` of the ZEUS build gives the original of ZEUS 3.21, on `zeus321update` with its update installed (`ZEUS_ROOT`, made by `host/tools/zeusupdate.py`; 280); `cmp` is the only proof. Files not yet identical stand in
  `host/OPEN_ZEUS`; the plan: `host/increments/README.md`, the work list: `host/ZEUSPKG.md`.
- **GEN-14** Of the media only the official ones are byte-identical with their original (ZEUS 3.21: the installation tape). A disk has no original: comparing disks is a means to find faults in our
  parts, never a goal or a condition of an increment (owner 2026-12-25).
- **GEN-2** WEGA is built from the same tree (`src/common`, `src/wega`) and checked by its corpora, not byte by byte (WEGA 3.1 byte-identical is the tag `v3.1-wega`). `host/release/expected-wega321.csv` holds the size and checksum of every file of WEGA as it is built now, so that a change nobody meant is seen (owner 2026-12-26): a difference is no fault by itself; one that is meant is written into the list (`mkexpected.py write TREE`) in the commit that makes it.
- **GEN-3** Byte identity comes before repairing: a bug of the original is rebuilt first, becomes an issue (ISS-1), and is fixed only when the owner says so (SRC-7).
- **GEN-4** Facts only from documents or measurements; a guess is marked as a guess.
- **GEN-5** Talk with the owner in German, short. Everything in git (files, commits) in English.
- **GEN-6** Ask only when the decision is really the owner's; otherwise decide, say it in one line and go on. Always the owner's: a push, a new compiler version, any change of a pass
  or a switch (CC-1), a new or extended libc-vN (LIB-5), fixing a bug of the original, a full checkall out of turn (CHECK-4).
- **GEN-7** Two rules that contradict each other: tell the owner and correct this file, do not choose one silently.

Economy (what costs context is the output of the tools, not the thinking):

- **GEN-8** Answers short: result, changed files, open points. No recap, no repeated tables or file contents, no lists of options that will not be taken.
- **GEN-9** Read only what is needed (`grep`, `head`, `sed -n`, line ranges), never whole large files or logs; do not read a file again after editing it. Exception: a chapter of this
  file is read in full and uncut.
- **GEN-10** Tool output small (`grep`, `tail`, `| head`, `-q`). Never a whole disassembly or diff: a diff in parts, a listing only for the function in hand.
- **GEN-11** Long runs in the background with the result line only, no polling. Independent calls in one step. No subagents unless the owner asks.
- **GEN-12** Every `z8k-emu` run gets `timeout N`. After a run, and after stopping one, look for leftovers (`pgrep -x z8k-emu`); never `pkill -f` with a pattern that matches the own shell.
- **GEN-13** No script spells a path of a machine or a user: it sources `host/tools/paths.sh` (`paths.py`). The tools take the root of WEGA by default; for ZEUS `WEGA=$ZEUS_ROOT`
  (setup.py, libc.py, datemap.py: as argument or from WEGA).

## 2 Source and systems (SRC)

**Where it comes from**

- **SRC-1** The start of a program of ZEUS: the source of WEGA in this tree (its history in git), also when ZEUS has a newer SCCS revision; else System III (`tmp/sys3`); then Plexus (`tmp/plexus`, above all for
  what is specific to the Z8000); then System V (`tmp/sysv`) and the unix-history-archive. All may be copied from, for libraries and commands.
- **SRC-2** V7 layout in `src/common/cmd`; exception `src/common/cmd/cc` (a tree of the driver, the passes and their shared units `mip/`, `z8000/`: its README.md).

**Where it goes**

- **SRC-3** `src/common` is the rule. Decided before the first file is made (owner 2026-12-24):
  1. The version of WEGA stands in `src/common`: it is brought to 3.21 there, for both systems (uucp, nroff), also when ZEUS has another program under the name.
  2. Only ZEUS has it: `src/common` too, and WEGA gets it (300, last, which, learn, ff), tested on both systems.
  3. WEGA has its own in `src/wega` (tar, dump, dumpdir, restor): that stays, the one of ZEUS goes to `src/zeus`.
  4. `src/zeus` otherwise only for what WEGA cannot use, the reason in the Makefile (crash: the tables of ZEUS's kernel; volcopy, frec: tapes, open until the end).
- **SRC-4** One package is never split between the places. What moves between them later is decided at the end of the project.
- **SRC-14** A source of `src/zeus` copied from WEGA does not take WEGA's header comment along ("W E G A - Quelle", author, date, copyright; owner 2026-12-24).

**The systems in one source**

- **SRC-5** ZEUS 3.21 leads (owner 2026-12-22): the SCCS lines, crt0 stamps and copyright strings are ZEUS's in every source, for both systems: no variable, no `#ifdef` for them.
- **SRC-6** `#ifdef WEGA`, `#ifdef ZEUS` (VDEF of `src/Makefile`) only where the content differs: what a user sees (the name zeus or wega in an output, the terminals of the P8000) and function.
- **SRC-7** `#ifdef SHIPPED` never fixes a bug of the original before 3.3 (owner 2026-12-23, 2026-12-24). Two reasons only, and the comment beside it names which one:
  (a) it hinders the corpora (values of the stack in a file, no stable output); (b) the fault comes only with the shipped compilers (a variable not set, another layout).
- **SRC-8** Before an `#ifdef SHIPPED`: run the corpus without it. When it passes, or a mark in `differs.SYSTEM.json` explains the case, there is no fix.

**How it is built**

- **SRC-9** `src/common` builds with vw (ccvw, sccvw, casvw, ldvw, sldvw, libc-v21, slibc-v14: the tool chain of WEGA 3.1) or an older version of `old/` (vx: the tool chain of ZEUS 3.21 without its update; 282); with the compiler of the system where
  the ZEUS binary was built by it (measured: `host/recon/datemap.py $ZEUS_ROOT`, the crt0 stamps, the libc of 09/83, D12, D1). `src/wega` always builds with the compiler of the system;
  `make shipped` takes the shipped tools of the system.
- **SRC-15** WEGA 3.1 is dead (owner 2026-12-26): no build takes a tool, a library or a file of `tmp/wega31_root` or `tmp/zeus321_root`, they are only compared with. The system that builds is 3.21: the C99
  tools of `host/`, or natively those of ZEUS or WEGA 3.21. What needs a part of 3.1 takes it from `old/`: every old compiler its passes, cpp, gopt, cas, ld and libc from `/lib/vN` or `/lib/vw`, never from the
  system; `old/lib` builds with ccvw and casvw. checkall and `make release` build by the same script, `host/tools/selfbuild.sh`. A `cc`, `cas`, `ld` in a Makefile of `src/common` or `old/lib` means the system: right only where its output is the same.
- **SRC-10** Makefiles must also work with WEGA's native `make`: `=` not `?=`, `cd dir ; $(MAKE)`. Every Makefile has `SHELL = /bin/sh`: without it the native make takes SHELL of the environment, csh, whose `||` and `&&` are the wrong way
  round. **No globs** in a Makefile (`*`, `?`, `[a-z]` for file names), not in `clean` either (owner 2026-12-27, repaired many times): name
  the files, `for f in $(LIST)`, or ``for f in `ls $$d` ``. The directory of a target stands in git (`.keep`): make reads it before the rule. A command that may end with an exit status other than 0 (cmp, grep) needs `set +e`. No file a build makes has a name
  over 14 characters: the kernel cuts it, and `crt0-backgammon.s` and `.o` are one file (short names: `mkcrt0.sh`). A rule that does not take `CFLAGS` carries `$(SHIP)` (`-DSHIPPED` in `make shipped`). **[could]**
- **SRC-11** A program with a host port (`host/cc/*`, `host/cas`, ld, ar, ...): a change of its source goes into the host copy in the same commit; the host build without warnings with gcc and clang
  (`make -B`, `make -B HOSTCC=clang`), then `host/tools/corpus.sh --host NAME`.

**The releases (owner 2026-12-23)**

- **SRC-12** 3.21 is delivered without -DSHIPPED: ZEUS byte-identical, WEGA with the same faults as ZEUS 3.21. In WEGA 3.21 only that is repaired what the step to 3.21 itself breaks there
  (the VMIN of getty with WEGA's kernel, `#ifdef WEGA`), not what was wrong in 3.1 already or is wrong in ZEUS 3.21 too. Exception (owner 2026-12-26): sa.mkfs, issue #757.
- **SRC-13** 3.3 (WEGA and ZEUS) delivers the shipped build; all bugs still open are fixed for it. The corpora test the shipped build so that its own faults do not pile up until then.

## 3 A program (REC)

**When:** a program is rebuilt for the first time or brought to 3.21. Steps 1 to 5 look for changes of the source only (forms, options, headers); what no source change removes goes on in chapters 5 and 6.

**Rules**

- **REC-1** In the running session, step by step, from `setup.py` to the commit. The state is in `compare/NAME/findings.json`, not in the conversation.
- **REC-2** At most 6 attempts per block or function; then note it and go on. A function left open is a normal result here (not of chapter 6: CC-3).
- **REC-3** Not allowed in these steps: changing a compiler pass or a switch, changing cas, editing a shipped header, odd forms to force bytes, a trace of a pass (KDBG).
- **REC-4** What no source change removes is kept in `findings.json`, grouped into clusters where several functions show the same kind of difference: the functions, what was tried, the findings and guesses.
- **REC-5** Every program ends with three things, identical or not (owner 2026-11-30): its corpus with its line in `compare/CORPORA`, its Makefile target, its install.
- **REC-6** `fnc.py` "masked-equal" is not done: it hides frame layout, constants, globals and members. Link and compare strictly (`host/tools/bincmp.py`; segmented `host/recon/framemap.py`).
- **REC-7** Without any source: one C file per module, K&R, a draft per function from `odis.py`, compared at once by `fncheck.py DRAFT LO HI` (progcfg CC under `WEGA_ROOT`; an old compiler: `CC = '/bin/ccv1'`
  and `WEGA_ROOT=$OLDROOT`). Names from messages, system calls, strings. The source carries no status.

**Steps**

1. **Setup:** `python3 host/recon/setup.py NAME [ORIG]` (ORIG below the root, default `bin/NAME`; nonsegmented programs, E707 or E711). It keeps an existing source, `progcfg.py`, `findings.json`, and reports:
   - *SCCS lines* (`@[$]`): the own source files, their order and dates; several lines are several files; a date other than System III's: changed.
   - *Source* from System III (`tmp/sys3/usr/src`), copied unchanged to the same place: a file to `src/common/cmd/NAME.c`, a directory to `src/common/cmd/NAME/` with its own Makefile (pattern `dc/Makefile`).
   - *Date and compiler* (`old/OLDCC_DATES.md`, `old/OLDCC.md` section 2): a candidate only; the decision measures the neighbours too (CC-4). `candidate ?` (too small for D1 and D12): the date of the SCCS line.
   - *`compare/NAME/`*: `progcfg.py` (NAME, ORIG, OWN_LIM, ORIG_LIM when stripped, CC; segmented: SEG and CC by hand, pattern `compare/sld`), the inventory (`tmp/tmp/NAME/inv.json`), the first `findings.json`.
   - *The libc and OWN_LIM*: chapter 4.
2. **Build:** the own code with the stdio.h of the time for ccv0 and ccv1 (`old/head/oldv7`), the start-up file from `crt0.list`, linked with its LIBC. The old compilers need `make -C host oldroot` once;
   the emulator sees only paths below its root and the working directory. `E="z8k-emu -r $OLDROOT"; $E /bin/ccv1 -O -I../head/oldv7 -c x.c`
3. **Compare:** `host/tools/bincmp.py ORIG NEW -v` (NEW stripped when ORIG is), in this order, as each one moves the rest:
   1. Data size, then data bytes (`SYMPTOMS.md`, S-DATA-STRINGS).
   2. Bss (S-DATA-BSS; `-v` shows new -> original): the declarations in the order of the original. Several modules: the globals in a header the first module linked includes (cparse `mfile1`, codgen `mfile3`,
      popt `z2.h`, gopt `gdata.h`), no `bss*.c`. ccv0, ccv0p: first the PLZ order (`host/recon/asorder.py`, `OLDCC.md` D17): the order of the historical source and `$(PLZ)` in the rule (never in `make shipped` **[script]**).
      "invalid option -H": the OLDROOT is older than the old cas (`make oldinstall PREFIX=$OLDROOT` in `old/cas`).
   3. Code: the blocks of `bincmp.py`, each by chapter 5.
4. **Makefile:** pattern `dcheck`, `setmnt`; one file of `src/common/cmd` takes seven places of its Makefile: SIMPLE, its rules (`NAME.o`, `NAME` with `crt0-NAME.o` and its LIBC), the two lists of the crt0 rules
   (`crt0-NAME.s`, `crt0-NAME.o`), the install line, the `rm -f` lines of clean.
   - `install` strips when the original is stripped and sets the mode of the original (`ls -l` of the root: setmnt 700, clri 4750); `make install` of `src/common/cmd` must reach it (a directory: SUBDIRS, `shipped`).
   - The product goes into `src/common/cmd/.gitignore` (`/NAME`, `/DIR/NAME`), the one file for all; no `.gitignore` in a subdirectory.
   - A hard link or a 1:1 copy of another file is no program of its own: `ln` or `cp` in the install target of the original.
5. **Corpus** (chapter 7), then **finish** (END-1).

**Tools:** `odis.py FUNC` or `LO HI` (nonsegmented listing), `odisc.py -s FUNC` (segmented: calls, strings, size), `odisc.py -o FUNC` (to a file), `fnc.py FILE.c FUNC ...` (a line per function, the diff in
`tmp/tmp/fnc/FUNC.diff`), `fnc.py -a FILE.c` (only what is not OK), `strictcmp.py` (`RECON_PROG=NAME`; `-c` call forms, `STRICT_CTX=12 ... -v FUNC` context).

**Names, when the bytes stand:** `rename.py OLD NEW [-n] [-m]` changes sources, tables, findings.json, the .md of the program and KNOWLEDGE.md (`-m`: OLD is a placeholder for a function that exists as NEW). External names
must differ in their first 7 characters (delquad and delquads clash). Sizes from address distances; names from debug strings, then System III, then Plexus. The exact count must not drop.

## 4 Libraries (LIB)

**The libc of a program** (the tool `host/recon/libc.py` and all details: `host/recon/README.md`, "Work with the libc")

- **LIB-1** The walk (`libc.py walk`, run by setup.py) proposes; a member is exact only after a byte comparison, and only the link and `cmp` decide.
- **LIB-2** No gap: that library is LIBC; when several cover it alike (a small program), the one of a program of the same date. `crt0.list` must have the program.
- **LIB-3** A gap is a module of another version or a program of another library: measured with `libc.py place`, not guessed.
- **LIB-4** A move of members is derived from `host/LIBC_MEMBERS.md` (WEGA) and `host/LIBC_MEMBERS_ZEUS.md` (the position of every member in every user, per system), not tried: one change, then the build of all users.
- **LIB-5** Which library takes a program with gaps, and every new or extended libc-vN: only with the owner.
- **LIB-6** What was added or moved for a program, and the users measured unchanged, goes into the comment at the head of `old/lib/oldlibc/Makefile`; a module cut from an original is named in `old/lib/oldlibc/README.md`.

**A library of `/lib` or `/usr/lib`** (`libX.a` and its segmented `slibX.a`; pattern `src/common/lib/libl`)

1. **Setup:** `python3 host/recon/libsetup.py libX`: the source of every member from System III, else the unix-history-archive (by name, else by its object: `libmai.c` is `main.c`) to `src/common/lib/libX/`;
   `mkar.sh`, `arhdr_libX.s`, `arhdr_slibX.s` (the member headers; an odd last member: its padding byte), `Library.SC`; per member the best compiler, with the headers of the guest, `old/head/oldv7` and `old/head/oldcptr` (EXACT or the bytes that differ).
   A library without any source directory is skipped.
2. **Makefile** after `src/common/lib/libl/Makefile` (build/nonseg, build/seg): the compiler of the time (`Library.SC` dates the sources), the members in the order of the archive, `install` to `lib` or `usr/lib`;
   `src/common/lib/Makefile` must reach it.
3. **Members:** each to EXACT as in chapter 3 (REC-2 holds); one that stays open: `findings.json` of `compare/libX`, the archive in `host/OPEN_ZEUS`. A member without a source: note it.
4. **Done:** the archive byte-identical (`cmp`), the tables of END-2, commit. A library has no corpus: the programs that link it are its test.

## 5 A difference to the original (DIF)

- **DIF-1** First `host/SYMPTOMS.md` (`grep -i WORD`, `python3 host/tools/symptoms.py find WORD ...`), before any trace; the order in which to try the entries when none fits is at its head.
- **DIF-2** Before trying anything on an open problem: `grep` it in `old/OLDCC_LOG.md` and the program's `findings.json`; what was tried stands there.
- **DIF-3** Plain forms first. `goto`, unused labels and spare locals only when nothing plain fits, marked as an odd form (S-ODD-FORM). The odder a form, the less likely it was written, even when the bytes fit;
  a plainer form or a switch stays possible.
- **DIF-4** Solved: the remedy, its limits and new keywords go into the entry of the symptom (or a new entry), and the note names it (DOC-3). Symptoms and forms are described there only.
- **DIF-5** Not solved by any source form: not fixed at once but collected in `compare/NAME/SWITCH_CANDIDATES.md`, a row per kind of behaviour (K1, K2, ...): the guessed mechanism and pass, the open witnesses with
  their differing lines, the status (candidate, built, refuted). A new difference of the kind joins its row; a witness that becomes exact leaves it; an empty row goes.
- **DIF-6** Only when the source phase of all functions is through are the candidates worked, the one with the most witnesses first, each with all its witnesses at once: chapter 6.
- **DIF-7** When the program is done the file is deleted: the switches it led to go to `compare/NAME/COMPILER.md` (switch, pass, mechanism, witnesses), the rest to `old/OLDCC_LOG.md`.

## 6 The old compilers (CC)

**When:** no source form gives the bytes (chapter 5 is through), or a program needs an old version. **The sources:** `old/cc/{cparse,codgen,popt}`, `old/cas`; the switches of a version: `old/cc/oldcc.h` and the `build/nonsegVER` rules of the
pass Makefile. **The facts:** `old/OLDCC.md`; attempts: `old/OLDCC_LOG.md`.

**Rules**

- **CC-1** The order of the remedies: 1. source forms, each one tried and written down; 2. a trace; 3. an existing switch extended, whose rule the finding refines (grep `old/cc/oldcc.h` and `OLDCC.md` first);
  4. a new switch, only when none covers the mechanism or extending one changes other users; 5. a new version. Ask the owner before touching a pass (3 to 5).
- **CC-2** A trace before any change: a temporary `printf("KDBG ...")` in the pass (codgen: rsuse in getreg and rsreturn, rbusy, a tree dump in order), run in a copy of OLDROOT (`FNC_ROOT`), never committed.
  It often shows the source form (a variable used for two purposes, a statement order) instead of a switch.
- **CC-3** This phase ends only with the program byte-identical, never with it in `host/OPEN_ZEUS` (owner 2026-12-12). When only a fitted mechanism gives the bytes, it is taken with the owner's exception (CC-6) and marked as fitted.
- **CC-4** Which version: the date (`old/OLDCC_DATES.md`) names the candidate, the version whose time it lies in; always measure the neighbours too. A new rule goes into the existing version first.
- **CC-5** A new version only when two programs or modules provably contradict each other, or when a rule would break the users of a version. It fits the time line and differs from its neighbour by as few switches as possible;
  time and witnesses stand in `OLDCC.md`. No run-time option of a pass to choose a rule per Makefile (like `ccv0 -:2-z`; owner 2026-12-13).
- **CC-6** A switch needs two independent functions, preferably in different programs; a function and its segmented copy are one. One witness is a suspect source form: an exception only by the owner, noted at the switch in `OLDCC.md`, section 3.
- **CC-7** No regression: every exact function stays exact in every program of the same version. A program of another time is no counter-witness.
- **CC-8** The old passes are done (owner 2026-12-22): a switch is changed only for what lies between WEGA 3.1 and ZEUS 3.21.
- **CC-9** The shipped passes stay byte-identical: changes only inside `#ifdef OLD_*`. A cosmetic change (names, macros) is compared against a fixed good commit, every variant and `/lib`.
- **CC-10** A switch name has at most 8 characters: the cpp of the old compilers reads no more (`OLD_D2POV` was `OLD_D2PO`). **[could]**

**Steps, before the commit of a switch**

1. The change measured alone: the witness identical, and every other user of the version unchanged. 2 or 3 switch changes per checkall, each measured alone first.
2. `checkall.sh -b` on it (CHECK-1); as a variant: `R=$(git stash create); make -C host checkall ... NAME=x PATCH=$R`.
3. The tables: `host/recon/oldcc.sh matrix log`, `matrix VERSION` (every version whose pass builds the switch is in), `matrix check`, and do what it says. The same when a program or module of a version is new.
   The `crt0.o` of cparse and codgen must be there (`make crt0.o` in each; `make clean` removes them), or the pass is silently missing; popt has none of its own.
4. `old/OLDCC.md`, section 3, describes the switch; `old/OLDCC_LOG.md` gets the attempts.
5. The vc scodgen: its text stays below 64 KiB (**[script]**; measure after each change); `MATRIX_VER=vc oldcc.sh matrix OLD_X`.

**Tools:** popt with `-DTRACE` shows how it treats a function (which copy of a tail stays: the order iterate, comjump, rmove; `OLDCC.md`, D20); mechanism clear but not the form: try the combinations by script. A vc pass alone:
`cd old/cc/codgen; rm build/segvc/*.o; PATH=<wbin>:$PATH make build/segvc/scodgen` (spopt: `old/cc/popt`, `build/segvc/spopt`), then into OLDROOT/lib/vc of a copy. `OLDCC_SWITCHES_<VERSION>.md` are generated
(`host/recon/matrixrun.py`): every switch of a version taken out alone, every module compared function by function.

## 7 Corpus (CORP)

**How to write and run one, the case format, troubleshooting:** `compare/README.md`; the head comment of `host/recon/corpusrun.py`.

- **CORP-1** The original and ours run on the same cases; outputs, messages, exit codes and the files left behind are compared. The candidate is the program made by the shipped compilers (`make shipped`).
- **CORP-2** `compare/NAME/corpus.py` with `compare/NAME/cases/` or the blocks of `tests.txt` (`host/recon/casefile.py`; patterns: dc, rm, mv, tar, sum). Every case has an expectation from the man page or the source.
- **CORP-3** A line in `compare/CORPORA`, placed by the TIME line of its run (the list is sorted by time); only those listed run in a full checkall.
- **CORP-4** A program of 3.21: `SYSTEMS = ('zeus', 'wega')`, `VERSION = '3.21'` in its corpus.py. Differences from WEGA 3.1 that are meant are marked with their reason (`corpusrun.py -s wega --mark 'REASON' [-f CASE]`: `differs.wega.json`).
- **CORP-5** A case fails on the shipped build: the cause first, per corpus. A fix only by SRC-7 and SRC-8; then a `fixed:` line (or `fixed()` in corpus.py) and the issue (ISS-1).
- **CORP-6** Run alone with `host/tools/corpus.sh NAME`; a program outside the tree: `CORPUS_BIN_WEGA=FILE`.
- **CORP-7** A case that waits for a text of the terminal (`operator: at 'TEXT'`) has an expectation that holds only at the end of its dialogue: when the text never comes, the rest is not typed, on both sides alike.
  `host/tools/casecheck.py` finds a case without one. **[script]**

## 8 Checks (CHECK)

| | What changed | Check |
|---|---|---|
| **CHECK-1** | an old compiler (`old/`: a switch, a version; not the shipped one) | `checkall.sh -b`, nothing more: the corpora run with the shipped compilers, an old one cannot change them |
| **CHECK-2** | programs, an existing libc | each alone with `cmp` against the original; collected; after several of them ONE `checkall.sh -b` for all |
| **CHECK-3** | the corpus of a changed program | that corpus alone (CORP-6), against the program made by the shipped compilers |
| **CHECK-4** | the end of an increment or of a session, or the owner says so | the full run: `CHECK_FULL='REASON' checkall.sh` |

- **CHECK-5** A full run at any other time is a mistake, also "to be sure" or as a variant; `checkall.sh` without `-b` and without a reason refuses to run. **[script]**
- **CHECK-6** Before a check is started, one line to the owner: which of CHECK-1 to CHECK-4 it is.
- **CHECK-7** What is ready while a checkall runs waits; the next one takes all changes made meanwhile together. No checkall per single change.
- **CHECK-8** A bundle fails: the failing change is found from the log, or by variants (`CHECK_NAME=x CHECK_PATCH=$(git stash create)`) with `-b` in parallel.
- **CHECK-9** While a run goes, `host/tools/checkall.sh` is not edited (the shell reads it piece by piece) and `host/OPEN_ZEUS` not changed.
- **CHECK-10** checkall copies the tree with `git ls-files -co --exclude-standard`: what `.gitignore` names stays out, a file neither tracked nor ignored goes along (`git status` shows it); no `make clean` before it.

- **CHECK-11** Before a release and after larger changes of Makefiles: `make -C host nativebuild SYS=wega NAME=n`, the same with `SYS=zeus` (owner 2026-12-27): the make and sh of 3.21 build
  the tree under the emulator, from the install trees of a checkall kept with `CHECK_KEEP=1`. It finds what GNU make and the shell of the host hide (`sh -ce`: `-e` ends at the left side of `||` too).

`make -C host checkall` is `-b`, `make -C host checkall-full WHY='REASON'` the full run.

## 9 Issues and changelog (ISS)

- **ISS-1** Every bug, oddity or dead code found in an original program becomes an issue of github.com/OlliL/ZEUS-WEGA while working. Title `ORIGIN/PROGRAM: ...`; labels: the origin `common`, `wega` or `zeus` (only ZEUS has it),
  `area:lib|toolchain|kernel|cmd`, `prog:NAME`, `fixed-in-shipped` when the shipped build fixes it. Body: what the original does, how the rebuild and the shipped build handle it, the evidence.
- **ISS-2** What is learned later goes into the issue. A source, a corpus or a finding names it as "issue #N".
- **ISS-3** Closed only when the source without -DSHIPPED no longer has the fault, on both systems, in every program it names, and its line stands in `CHANGELOG.md`. Fixed for one system or some programs only: it stays open.
- **ISS-4** Fixed under -DSHIPPED only: it stays open with the label `fixed-in-shipped`, no line in the changelog. When the fix is taken back, the label and the words go too.
- **ISS-5** What a program of ZEUS changes against WEGA 3.1 in content and function: one short line in `CHANGELOG.md` under "New Features", "Changed Behaviour", "Fixed Bugs" (with its issue) or "Known Limitations" (ISS-8).
- **ISS-6** Its place: src/common, src/wega or src/zeus as its source ("(ZEUS only)", "(WEGA only)" in front for what an `#ifdef` makes); there cmd, lib, uts or etc; in the order of the alphabet. Issues as `#N`,
  then `host/tools/changelog_links.py`.
- **ISS-7** Written for a user who does not know the source: what he can do now, what goes wrong no more, what does not work and what happens when he tries it. Under New Features only what is new, nothing "as before".
- **ISS-8** The changelog holds changes against 3.1 only (owner 2026-12-25). Known Limitations: only what worked in 3.1 and fails in 3.21, measured on the build without -DSHIPPED. Not there: a fault 3.1 had too, a fault of a
  program 3.1 did not have, all of `src/zeus` (its tar, dump, restor, sysgen are new; those of WEGA are its own). Those are issues only.
- **ISS-9** The head of `CHANGELOG.md` names date and commit of the last check in detail; a check goes over all since then (commits, installed files and modes, the marks of `differs.wega.json`, the issues) and moves both on.

## 10 Documents (DOC)

- **DOC-1** `compare/NAME/findings.json` is the only place for notes on findings, kept up to date after every function: name, file, status, note (`FINDINGS.md` is generated from it by `findings.py NAME`).
- **DOC-2** A note says only what is odd in the source: dead code, an unused local, a goto form, a guessed name, a bug of the original; for an open function the difference. Attempts that concern the compiler go to `OLDCC_LOG.md`, others
  nowhere. A cause that recurs is written once, as a cluster. A case block or tail that belongs to a function gets `part_of: FUNC`, no note.
- **DOC-3** A note names the entries of `host/SYMPTOMS.md` it is an example of (`"symptoms": ["S-..."]`), then `host/tools/symptoms.py write`.
- **DOC-4** `old/OLDCC.md` holds only what is fact now: rewritten, not appended to; no removed switches, refuted ideas or counts on the way. Measurements, attempts and what went away: dated entries in `old/OLDCC_LOG.md`.
  Other documents do not repeat this knowledge.
- **DOC-5** Which switch acts on which function is not kept by hand: the generated `old/OLDCC_SWITCHES*.md` hold it.
- **DOC-6** `host/increments/` holds only the plan, one file per increment, kept current while working. Facts go to `host/KNOWLEDGE.md`, kept current; say which files changed.
- **DOC-7** What was changed against System III: `compare/NAME/SYSIII.md`.
- **DOC-9** One program, two systems: `compare/NAME/` is the program of `src/common`, built for both (its findings.json describes 3.21, SRC-5). Where WEGA and ZEUS have programs of their own under one name
  (SRC-3, 3.), `compare/NAME/` is the one of WEGA, `compare/NAMEzeus/` the one of ZEUS (tarzeus, dumpzeus, restorzeus; the kernel: uts, utszeus), each with its findings.json and corpus. A program only ZEUS has is `compare/NAME/`.
- **DOC-8** A rule goes only into this file, short and with a number; other places name the number.

## 11 Commits (GIT)

- **GIT-1** Commits are allowed, pushes are not.
- **GIT-2** Work only on the branch `zeus321`; increment 280 (ZEUS 3.21 UPDATE) on `zeus321update`, which takes the corrections of `zeus321` by merge (owner 2026-12-26). Increment 300 (ZEUS/WEGA 3.3) on `zeus33`, which takes the corrections by merge from `zeus321update`; these merges the owner makes (owner 2026-12-27). `wega31` and `master` are not changed; the one exception: the squashed merge of `zeus321` into `master` for the release (owner 2026-12-26; 275). **[could]**
- **GIT-3** One commit per change (a module step, a program, a switch), after its own proof: `cmp` and, for a program, its corpus alone (CHECK-2, CHECK-3). A switch: after the steps of chapter 6.
- **GIT-4** What is built does not go into git (REC step 4).

## 12 Finishing (END)

- **END-1 A program.** Identical:
  - out of `host/OPEN_ZEUS` (kept by hand; checkall says so **[script]**); its corpus as CORP-4; `host/tools/versions.py`; its line in `CHANGELOG.md` (ISS-5);
  - `findings.json`: the names of the functions (`nm -n` of the unstripped build, or `rename.py`), status `exact` (start-up code `crt0`); `findings.py NAME`;
  - `cmp` and its corpus pass, report, commit.

  Not identical: in `host/OPEN_ZEUS`, the open functions and clusters in `findings.json`, corpus and Makefile all the same (REC-5).
- **END-2 A session.** The last `checkall.sh -b` runs as `CHECK_KEEP=1 oldcc.sh matrix log` and keeps its trees in `/tmp/wega_check.mx`: `INSTALL=/tmp/wega_check.mx/install python3 host/tools/coverage.py`, the same with
  `--zeus` and `install.zeus` (`host/COVERAGE.md`, `COVERAGE_ZEUS.md`), `host/recon/libc.py table` (`host/LIBC_MEMBERS.md`, `LIBC_MEMBERS_ZEUS.md`: one table per system), one commit; not after each program.
  The plan names what the next session finds.
- **END-3 An increment.** The full run (CHECK-4; the increments of the update, 280 to 290: only `checkall.sh -b`, one full run at the very end, in 292; owner 2026-12-27) is green, "Done when" of its file holds, status and table of `increments/README.md` are updated. A program is at version 3.21 only then (`host/VERSIONS.md`).

## 13 Release 3.3 (V33)

Only on the branch `zeus33` (increments 300 to 350); there these rules come before those they name. They stand in a chapter of their own as long as `zeus321` and `zeus321update` are worked on, so that the merges stay
without conflicts; in 302 they go into the other chapters and what they replace goes. What is not named here holds as before.

- **V33-1** Byte identity with ZEUS 3.21 is no goal any more, `cmp` with an original no proof (owner 2026-12-27; replaces GEN-1, GEN-3, CHECK-2, `host/OPEN_ZEUS`). The proof is the corpora. 3.21 stays buildable from its tag.
- **V33-2** One build only: the compiler, libraries, headers and start-up files of the system itself, by the C99 tools of `host/` or natively (replaces SRC-9). There is no shipped build beside it and no `SHIPPED`: what stood under it becomes the
  only text or goes (replaces SRC-7, SRC-8, SRC-12, SRC-13, ISS-4). A program is linked with the start-up file of the system (`$(CRT0)`, `$(SCRT0)`): no `crt0-NAME`, no
  `crt0.list`, no tool that patches a program after the link. No new use of `old/`; `old/` itself is deleted in 302. Chapters 3, 4 and 6 are for 3.21.
- **V33-3** The aim: no original binary is needed, neither to build nor to test (owner 2026-12-27). A root that a tool or a corpus needs is made from the programs of 3.3. The corpora compare with the recorded results `compare/NAME/expected.txt` (301).
  No corpus uses a source of the tree or a file of a root as its input: test objects and libraries stand in `compare/objects`, the inputs of the compiler passes in `compare/compiler`, with what made them (owner 2026-12-27).
  What must fit together at run time is tested together, both parts from `src/` as built: the kernel with the programs that read its memory or its core files (adb, ps, pstat, killall, kdb, whodo, timex, crash), the start-up code of
  `cc -p` with prof. No frozen file stands in for either part (owner 2026-12-27).
  `WEGA_ROOT` and `ZEUS_ROOT` of `paths.sh` are the systems built here (`tmp/root.wega`, `tmp/root.zeus`; replaces GEN-13, second sentence). There is no `host/VERSIONS.md` any more (END-1, END-3).
- **V33-4** checkall builds, each system once, then the corpora run on that very build; nothing is built again in between, nothing compared by `cmp`. `-b`: only the build (owner 2026-12-27; replaces CHECK-1 to CHECK-3).
  A changed program: its corpus alone (CORP-6).
- **V33-5** The compiler chain: the host programs against the native ones on the same cases (`compare/compiler`), the native ones against the recorded results, which show a fault both have; the native build (CHECK-11) before a release. In SRC-11 it is `host/tools/corpus.sh NAME`,
  which runs both; there is no `--host`.
- **V33-6** The libraries are proven by the corpora of the programs that use them; a function no program uses gets a small test program with a corpus (304). The kernels are booted in MAME in 310, with the fixes of
  their issues (Claude may do it; owner 2026-12-28).
- **V33-7** A recorded result (`compare/NAME/expected.txt`, in full, never only a checksum) is changed only for a change that is meant, with its reason and its issue in the commit: `corpus.sh record -f CASE NAME`
  (replaces CORP-1, CORP-4, the `fixed:` lines and marks of CORP-5, the marks in ISS-9). A result must not depend on the host: its file system, its user, its load. A program outside the tree (CORP-6): a root of its own, `SHIP_ZEUS`, `SHIP_WEGA`. A difference between the host program and the native one that is known stands in `HOST_KNOWN` of corpus.py with its issue.
- **V33-8** checkall always with `NAME=33`: `/tmp/wega_check` is shared by all checkouts. Never two large runs at the same time; a full run and `nativebuild` only when the owner has released it (owner 2026-12-27; replaces the full run of CHECK-4, END-3).
  Processes that are not ours are left alone. The native build in MAME comes only at the very end, in 350, and the owner alone starts it (owner 2026-12-28).
