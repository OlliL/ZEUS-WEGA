# HOWTO: the rules of the project

All rules stand here and only here (owner 2026-12-24). Every rule has a number (`CHECK-3`): name it when you apply it, when one is broken, and when another
document or a script needs it; never copy its text. A number that is missing belonged to 3.21 (the rules of that time: `git show 99343be5c:host/HOWTO_reconstruct.md`).

**How to use it:** read chapter 1 always. Then find your task in the table and read that chapter in full before the first step. `grep -n 'CHECK-' host/HOWTO_reconstruct.md` lists the rules of a chapter.

| I am about to ... | Read |
|---|---|
| do anything | [1 General](#1-general-gen) |
| put a new or changed source somewhere, use `#ifdef WEGA`, `ZEUS` | [2 Source and systems](#2-source-and-systems-src) |
| reconstruct a program that exists only as a binary | [3 A program](#3-a-program-rec), then 5, 7 |
| change a library | [4 Libraries](#4-libraries-lib) |
| understand a difference to an original | [5 A difference](#5-a-difference-to-the-original-dif) |
| change the compiler, cas, ld or their host copies | [6 The compiler chain](#6-the-compiler-chain-cc) |
| write or run a corpus | [7 Corpus](#7-corpus-corp) |
| run checkall, or any check | [8 Checks](#8-checks-check) |
| fix or report a bug, close an issue, write the changelog | [9 Issues and changelog](#9-issues-and-changelog-iss) |
| write a note, a finding, a document | [10 Documents](#10-documents-doc) |
| commit | [11 Commits](#11-commits-git) |
| finish a program, a session, an increment | [12 Finishing](#12-finishing-end) |

Marks: **[script]** a script enforces it; **[could]** a script could, none does yet.

## 1 General (GEN)

- **GEN-1** The goal: ZEUS and WEGA 3.3, built from this tree by their own compiler, libraries and headers, their known bugs fixed. Byte identity with 3.21 is no goal any more; the proof is the corpora (owner 2026-12-27).
  3.21 stays buildable from its branch `zeus321` and its tag. The plan: `host/increments/README.md`.
- **GEN-15** No original binary is needed, neither to build nor to test (owner 2026-12-27). `WEGA_ROOT` and `ZEUS_ROOT` of `paths.sh` are the systems built here (`tmp/root.wega`, `tmp/root.zeus`); a root that a tool or a corpus needs is made from
  the programs of this tree. An original is looked at only to reconstruct a program that is not in the tree yet (chapter 3; `ORIG_ROOT`).
- **GEN-4** Facts only from documents or measurements; a guess is marked as a guess.
- **GEN-5** Talk with the owner in German, short. Everything in git (files, commits) in English.
- **GEN-6** Ask only when the decision is really the owner's; otherwise decide, say it in one line and go on. Always the owner's: a push, a full checkall and `nativebuild` (CHECK-4), a merge.
- **GEN-7** Two rules that contradict each other: tell the owner and correct this file, do not choose one silently.

Economy (what costs context is the output of the tools, not the thinking):

- **GEN-8** Answers short: result, changed files, open points. No recap, no repeated tables or file contents, no lists of options that will not be taken.
- **GEN-9** Read only what is needed (`grep`, `head`, `sed -n`, line ranges), never whole large files or logs; do not read a file again after editing it. Exception: a chapter of this
  file is read in full and uncut.
- **GEN-10** Tool output small (`grep`, `tail`, `| head`, `-q`). Never a whole disassembly or diff: a diff in parts, a listing only for the function in hand.
- **GEN-11** Long runs in the background with the result line only, no polling. Independent calls in one step. No subagents unless the owner asks.
- **GEN-12** Every `z8k-emu` run gets `timeout N`. After a run, and after stopping one, look for leftovers (`pgrep -x z8k-emu`); never `pkill -f` with a pattern that matches the own shell. Processes that are not ours are left alone.
- **GEN-13** No script spells a path of a machine or a user: it sources `host/tools/paths.sh` (`paths.py`).

## 2 Source and systems (SRC)

- **SRC-1** Where a source comes from: this tree (its history in git); else System III (`tmp/sys3`); then Plexus (`tmp/plexus`, above all for what is specific to the Z8000); then System V (`tmp/sysv`) and the unix-history-archive.
  All may be copied from, for libraries and commands.
- **SRC-2** V7 layout in `src/common/cmd`; exception `src/common/cmd/cc` (a tree of the driver, the passes and their shared units `mip/`, `z8000/`: its README.md).
- **SRC-3** `src/common` is the rule, for both systems; also a program only one of them had, tested on both. `src/wega`: what WEGA has of its own (tar, dump, dumpdir, restor), the one of ZEUS then in `src/zeus`. `src/zeus` otherwise only for what
  WEGA cannot use, the reason in the Makefile (crash: the tables of ZEUS's kernel; volcopy, frec: tapes). Decided before the first file is made.
- **SRC-4** One package is never split between the places.
- **SRC-14** A source of `src/zeus` copied from WEGA does not take WEGA's header comment along ("W E G A - Quelle", author, date, copyright; owner 2026-12-24).
- **SRC-6** `#ifdef WEGA`, `#ifdef ZEUS` (VDEF of `src/Makefile`) only where the content differs: what a user sees (the name zeus or wega in an output, the terminals of the P8000) and function.
- **SRC-9** One build only: the compiler, libraries, headers and start-up files (`$(CRT0)`, `$(SCRT0)`) of the system itself, by the C99 tools of `host/` or natively. No second variant of a program, no switch for one, no tool that patches a program
  after the link (owner 2026-12-27). checkall and `make release` build by the same script, `host/tools/selfbuild.sh`.
- **SRC-10** Makefiles must also work with WEGA's native `make`: `=` not `?=`, `cd dir ; $(MAKE)`. Every Makefile has `SHELL = /bin/sh`: without it the native make takes SHELL of the environment, csh, whose `||` and `&&` are the wrong way
  round. **No globs** in a Makefile (`*`, `?`, `[a-z]` for file names), not in `clean` either (owner 2026-12-27, repaired many times): name
  the files, `for f in $(LIST)`, or ``for f in `ls $$d` ``. The directory of a target stands in git (`.keep`): make reads it before the rule. A command that may end with an exit status other than 0 (cmp, grep) needs `set +e`. No file a build makes has a name
  over 14 characters: the kernel cuts it. **[could]**

## 3 A program (REC)

**When:** a program exists only as a binary, for example on another medium, and gets a source here. The compilers of its time are gone: it is built by the compiler of this tree, so its bytes are not expected.

- **REC-8** The proof: a function is done when every difference left in the masked comparison (`fnc.py`) is explained by the compiler (register choice, frame, layout of loops and jumps, reloads) and none by the program: every call, constant, string,
  member offset and condition is accounted for. The program is done when its corpus gives the results of the original (step 5). An original that our own compiler built can still be met byte for byte; then `cmp` is the shorter proof.
- **REC-1** In the running session, step by step, from `setup.py` to the commit. The state is in `compare/NAME/findings.json`, not in the conversation.
- **REC-2** At most 6 attempts per block or function; then note it and go on.
- **REC-3** No odd forms to come nearer to the bytes: the plain source that does the same. Not allowed either: changing a pass, cas or a shipped header for it.
- **REC-6** "masked-equal" hides frame layout, constants, globals and members: these are read in the listing (`odis.py`), or with `strictcmp.py` once the program is linked.
- **REC-7** Without any source: one C file per module, K&R, a draft per function from `odis.py`, compared at once by `fncheck.py DRAFT LO HI`. Names from messages, system calls, strings. The source carries no status.
- **REC-9** A bug of the original is not rebuilt: it is fixed in the source and gets its line in the notes; when the behaviour is one a user can rely on, ask the owner.

**Steps**

1. **The original:** its files below a directory of their own (`tmp/...`, not in git), named by `ORIG_ROOT`. Media: `host/tools/wegafs.py`, `udosfs.py`, `cpio_be.py`, `imd.py`, `tapfiles.py`.
2. **Setup:** `ORIG_ROOT=DIR python3 host/recon/setup.py NAME [ORIG]` (ORIG below it, default `bin/NAME`; nonsegmented programs, E707 or E711). It reports the *SCCS lines* (`@[$]`: the own source files, their order and dates), copies the *source* of
   System III when there is one, writes `compare/NAME/progcfg.py`, the inventory of the functions and the first `findings.json`. `OWN_LIM`, the end of the own code, is a proposal. A segmented program: progcfg.py by hand (SEG, CC; pattern `compare/sld`),
   `own_table_seg2.py`.
3. **The nearest source** (SRC-1): `basecmp.py` compares functions with all source trees at hand. Then the functions one by one: `odis.py FUNC`, the source, `fnc.py -v FILE.c FUNC`; the differences by chapter 5. First the types, the order of the
   parameters and the declarations, then the statements.
4. **Makefile:** pattern `dcheck`, `setmnt`; one file of `src/common/cmd`: SIMPLE, its rule, the install line with the mode of the original (`ls -l`), the `rm -f` line of clean; a directory: SUBDIRS. The product goes into `src/common/cmd/.gitignore`
   (`/NAME`, `/DIR/NAME`), the one file for all. A hard link or a 1:1 copy of another file is no program of its own: `ln` or `cp` in the install target. The new file goes into the lists of `host/release` (`mkexpected.py`).
5. **Corpus** (chapter 7): written against the man page and the source, recorded with the *original* in the root (a root of its own with the original in the place of the program, `SHIP_ZEUS` or `SHIP_WEGA`, `corpus.sh record NAME`), then checked with ours. What
   differs is a fault of ours, or a bug of the original (REC-9): then that case is recorded again with ours, the reason in the commit (CORP-4).
6. **Finish** (END-1).

**Tools:** `odis.py FUNC` or `LO HI` (nonsegmented listing), `odisc.py -s FUNC` (several code segments: calls, strings, size), `fnc.py FILE.c FUNC ...` (a line per function, the diff in `tmp/tmp/fnc/FUNC.diff`), `fnc.py -a FILE.c` (only what is not OK),
`strictcmp.py` (`RECON_PROG=NAME`; the linked program), `formtry.py`, `srctry.py`, `vt.py` (many source forms at once), `bincmp.py ORIG NEW -v`; PLZ/SYS: `plzdec.py`, `plzcmp.py`. All: `host/recon/README.md`.

**Names:** `rename.py OLD NEW [-n] [-m]` changes sources, tables, findings.json, the .md of the program and KNOWLEDGE.md (`-m`: OLD is a placeholder for a function that exists as NEW). External names must differ in their first 7 characters
(delquad and delquads clash). Sizes from address distances; names from debug strings, then System III, then Plexus.

## 4 Libraries (LIB)

- **LIB-1** The libraries are proven by the corpora of the programs that use them; a function no program uses gets a small test program with a corpus (304).
- **LIB-2** One libc: `src/common/lib/libc` builds `libc.a` and `slibc.a`. A program with a function of its own under the name of a library function has a reason for it in its source.
- **LIB-3** A library that exists only as a binary: its members (`host/tools/war.py`) are reconstructed as the functions of a program (chapter 3), the source of a member from System III by its name; Makefile after `src/common/lib/libl`.

## 5 A difference to the original (DIF)

- **DIF-1** First `host/SYMPTOMS.md` (`grep -i WORD`, `python3 host/tools/symptoms.py find WORD ...`); the order in which to try the entries when none fits is at its head. An entry that names an old compiler or a switch says: this difference is the
  compiler's, leave it.
- **DIF-2** Before trying anything on an open problem: `grep` it in the program's `findings.json`; what was tried stands there.
- **DIF-3** Plain forms only (REC-3). A difference no plain form removes is the compiler's when its kind is known (SYMPTOMS.md) and the code does the same; else it stays open in `findings.json`.
- **DIF-4** Solved: the remedy, its limits and new keywords go into the entry of the symptom (or a new entry), and the note names it (DOC-3). Symptoms and forms are described there only.

## 6 The compiler chain (CC)

- **CC-11** The chain is `src/common/cmd/cc`, `cas`, `ld`, `sld`; its host copies are `host/cc`, `host/cas`, `host/ld`; those of as, plzsys, plzcg are the submodule `host/PLZ` (a commit there on its branch `zeus33`, not pushed, and the new pointer here; owner 2026-12-30). A change of a source that has a host port (also ar, ranlib, yacc, ...) goes into the host copy in the same commit; the host build with gcc and
  clang (`make -B`, `make -B HOSTCC=clang`) without new warnings; then `host/tools/corpus.sh NAME`, which runs the native program against the recorded results and the host program against the native one.
- **CC-12** The host programs against the native ones on the same cases (`compare/compiler`), the native ones against the recorded results, which show a fault both have; the native build (CHECK-11) before a release.
- **CC-2** To see what a pass does: a temporary `printf("KDBG ...")` in a copy (codgen: rsuse in getreg and rsreturn, rbusy, a tree dump in order), never committed; popt with `-DTRACE` shows how it treats a function.

## 7 Corpus (CORP)

**How to write and run one, the case format, troubleshooting:** `compare/README.md`; the head comment of `host/recon/corpusrun.py`.

- **CORP-1** A corpus runs the program as built and compares outputs, messages, exit codes and the files left behind with the recorded results `compare/NAME/expected.txt`, in full, never only a checksum.
- **CORP-2** `compare/NAME/corpus.py` with `compare/NAME/cases/` or the blocks of `tests.txt` (`host/recon/casefile.py`; patterns: dc, rm, mv, tar, sum). Every case has an expectation from the man page or the source.
- **CORP-3** A line in `compare/CORPORA`, placed by the TIME line of its run (the list is sorted by time); only those listed run in a full checkall.
- **CORP-4** A recorded result is changed only for a change that is meant, with its reason and its issue in the commit: `corpus.sh record -f CASE NAME`. A result must not depend on the host: its file system, its user, its load.
- **CORP-5** A case fails: the cause first. A known difference between the host program and the native one stands in `HOST_KNOWN` of corpus.py with its issue.
- **CORP-6** Run alone with `host/tools/corpus.sh NAME`; a program outside the tree: a root of its own, `SHIP_ZEUS`, `SHIP_WEGA`.
- **CORP-7** A case that waits for a text of the terminal (`operator: at 'TEXT'`) has an expectation that holds only at the end of its dialogue: when the text never comes, the rest is not typed, on both sides alike.
  `host/tools/casecheck.py` finds a case without one. **[script]**
- **CORP-8** No corpus uses a source of the tree or a file of a root as its input: test objects and libraries stand in `compare/objects`, the inputs of the compiler passes in `compare/compiler`, with what made them (owner 2026-12-27).
- **CORP-9** What must fit together at run time is tested together, both parts from `src/` as built: the kernel with the programs that read its memory or its core files (adb, ps, pstat, killall, kdb, whodo, timex, crash), the start-up code of
  `cc -p` with prof. No frozen file stands in for either part (owner 2026-12-27).

## 8 Checks (CHECK)

| | What changed | Check |
|---|---|---|
| **CHECK-1** | sources, Makefiles, headers, libraries | `make -C host checkall NAME=...` (`checkall.sh -b`): each system built and installed once from the git files; collected, not per single change |
| **CHECK-3** | a program | its corpus alone (CORP-6) |
| **CHECK-4** | the end of an increment, or the owner says so | the full run: `make -C host checkall-full NAME=... WHY='REASON'`: the same build, then all corpora on it. Only when the owner has released it, as `nativebuild` (owner 2026-12-27) |

- **CHECK-14** No full run when `checkall.sh -b` gives the same files, byte for byte, for WEGA and ZEUS as the last green full run (`diff -rq --no-dereference` of `install` and `install.zeus` with those of that run, or its `expected-*.csv`): the results
  of the corpora are then the same (owner 2026-12-28). What a corpus takes besides the programs is looked at with `git diff`: for a changed host tool, emulator, runner or case the corpora it concerns run alone (CORP-6).
- **CHECK-5** A full run at any other time is a mistake, also "to be sure"; `checkall.sh` without `-b` and without a reason refuses to run. **[script]**
- **CHECK-6** Before a check is started, one line to the owner: which of CHECK-1 to CHECK-4 it is.
- **CHECK-7** What is ready while a checkall runs waits; the next one takes all changes made meanwhile together.
- **CHECK-8** A bundle fails: the failing change is found from the log, or by variants (`NAME=x PATCH=$(git stash create)`) with `-b`.
- **CHECK-9** While a run goes, `host/tools/checkall.sh` is not edited (the shell reads it piece by piece).
- **CHECK-10** checkall copies the tree with `git ls-files -co --exclude-standard`: what `.gitignore` names stays out, a file neither tracked nor ignored goes along (`git status` shows it); no `make clean` before it.
- **CHECK-11** Before a release and after larger changes of Makefiles: `make -C host nativebuild SYS=wega NAME=n`, the same with `SYS=zeus` (owner 2026-12-27): the make and sh of the system build
  the tree under the emulator, from the install trees of a checkall kept with `CHECK_KEEP=1`. It finds what GNU make and the shell of the host hide (`sh -ce`: `-e` ends at the left side of `||` too).
- **CHECK-12** The NAME always: `/tmp/wega_check` is shared by all checkouts, this one takes `33`. Never two large runs at the same time.
- **CHECK-13** The kernels are booted in MAME with the fixes of their issues (310; Claude may do it, owner 2026-12-28). The native build in MAME comes only at the very end, in 350, and the owner alone starts it (owner 2026-12-28).

## 9 Issues and changelog (ISS)

- **ISS-1** Every bug, oddity or dead code found becomes an issue of github.com/OlliL/ZEUS-WEGA while working. Title `ORIGIN/PROGRAM: ...`; labels: the origin `common`, `wega` or `zeus` (only ZEUS has it),
  `area:lib|toolchain|kernel|cmd`, `prog:NAME`. Body: what the program does, what it should do, the evidence.
- **ISS-2** What is learned later goes into the issue. A source, a corpus or a finding names it as "issue #N". A text on GitHub says only what stays true: the commit and the branch, never the state of the moment
  ("not pushed yet", "not merged"; owner 2026-12-28).
- **ISS-3** Closed only when the source no longer has the fault, on both systems, in every program it names, its corpus shows it, and it is named in `CHANGELOG.md`: every issue closed with a release stands there, dead code too (then: nothing changes in use; owner 2026-12-28). Not there: what concerns only a tool of the host that is not part of the installed system (z8k-emu, the scripts of `host/`; owner 2026-12-29). Fixed for one system or some programs only: it stays open.
- **ISS-10** An issue closed by a fix gets the label of its release, `version:3.3`; one left for ZEUS/WEGA 4.0 has `version:4.0` (owner 2026-12-28).
- **ISS-5** What changes for a user: one short line in `CHANGELOG.md` under "New Features", "Changed Behaviour", "Fixed Bugs" (with its issue) or "Known Limitations".
- **ISS-6** Its place: src/common, src/wega or src/zeus as its source ("(ZEUS only)", "(WEGA only)" in front for what an `#ifdef` makes); there cmd, lib, uts or etc; in the order of the alphabet. Issues as `#N`,
  then `host/tools/changelog_links.py`: it makes each a link where it stands (no list of links at the end; owner 2026-12-28) and sorts the chapters of the newest release. **[script]**
- **ISS-7** Written for a user who does not know the source: what he can do now, what goes wrong no more, what does not work and what happens when he tries it. Under New Features only what is new, nothing "as before".
- **ISS-8** The changelog holds the changes of each release against the one before (owner 2026-12-25, 2026-12-28): section "3.21" against WEGA 3.1, section "3.21 update" against 3.21, section "3.3" against the 3.21 update. For the section "3.21": Known Limitations are only what worked in 3.1 and fails in 3.21, measured on the build without -DSHIPPED. Not there: a fault 3.1 had too, a fault of a
  program 3.1 did not have, all of `src/zeus` (its tar, dump, restor, sysgen are new; those of WEGA are its own). Those are issues only.
- **ISS-9** A check of `CHANGELOG.md` in detail goes over all since the last one: commits, installed files and modes, the recorded results that changed, the issues. While a release is in work, date and commit of the last check stand in the
  head of `CHANGELOG.md`, and both the entries and the commit are brought up to date after every commit (owner 2026-12-28); with the release they go into the file of the increment that makes it (3.21: 275; 3.3: 350): a commit of the branch means nothing after the squashed merge (owner 2026-12-28).

## 10 Documents (DOC)

- **DOC-1** `compare/NAME/findings.json` is the only place for notes on findings, kept up to date after every function: name, file, status, note (`FINDINGS.md` is generated from it by `findings.py NAME`).
- **DOC-2** A note says only what is odd in the source: dead code, a guessed name, a bug of the original; for an open function the difference and what was tried. A cause that recurs is written once, as a cluster. A case block or tail that belongs to a
  function gets `part_of: FUNC`, no note.
- **DOC-3** A note names the entries of `host/SYMPTOMS.md` it is an example of (`"symptoms": ["S-..."]`), then `host/tools/symptoms.py write`.
- **DOC-6** `host/increments/` holds only the plan, one file per increment, kept current while working. Facts go to `host/KNOWLEDGE.md`, kept current; say which files changed.
- **DOC-7** What was changed against System III: `compare/NAME/SYSIII.md`.
- **DOC-9** One program, two systems: `compare/NAME/` is the program of `src/common`, built for both. Where WEGA and ZEUS have programs of their own under one name (SRC-3), `compare/NAME/` is the one of WEGA, `compare/NAMEzeus/` the one of ZEUS
  (tarzeus, dumpzeus, restorzeus; the kernel: uts, utszeus), each with its findings.json and corpus. A program only ZEUS has is `compare/NAME/`.
- **DOC-8** A rule goes only into this file, short and with a number; other places name the number.

## 11 Commits (GIT)

- **GIT-1** Commits are allowed, pushes are not.
- **GIT-2** Work only on the branch `zeus33`. From `zeus321update` come at most fixes, by merge (owner 2026-12-28); the owner says when. ZEUS 4.0 (3.3 plus the network of 2.11BSD) on `zeus40` in a worktree of its own, which takes
  `zeus33` by merge, and `zeus321` and `zeus321update` only through it (owner 2026-12-28), not the other way before 3.3 is out. `wega31`, `master`, `zeus321` and `zeus321update` are not changed; the one exception: the merge into `master` for the
  release (350). **[could]**
- **GIT-3** One commit per change (a module step, a program), after its own proof (CHECK-3).
- **GIT-4** What is built does not go into git (REC, step 4).

## 12 Finishing (END)

- **END-1 A program.** The proof of REC-8; its corpus with its line in `compare/CORPORA`; Makefile target and install; its line in `CHANGELOG.md` (ISS-5); `findings.json` with the names of the functions, `findings.py NAME`; report, commit.
- **END-2 A session.** The plan names what the next session finds.
- **END-3 An increment.** "Done when" of its file holds, the full run (CHECK-4) is green or not needed (CHECK-14), status and table of `increments/README.md` are updated.
