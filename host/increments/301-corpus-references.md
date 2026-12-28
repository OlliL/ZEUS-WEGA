# 301 ZEUS/WEGA 3.3: the expectations of the corpora in git

## Status

done 2026-12-28. Until 2026-12-28 its number was 305 (so in the commits up to then). 302 follows.

## Goal

The corpora take what they expect no more from a run of the original ZEUS 3.21 or WEGA 3.1: it stands in git. Then neither a test nor a build needs an original binary, and a repair (310) changes an
expectation where everybody can see it (V33-7).

## Done when

- A full checkall is green without `tmp/wega31_root`, `tmp/zeus321_root`, `tmp/zeus321update_root`.
- The root a corpus runs in is made from our `make install`.
- The expectations are in git, and their size does not hurt: an upper limit, decided before anything is recorded.
- A case that fails still shows what is different, not only that something is.

## Known

- Recorded as they are, the results are far too large for git: the store `.corpus` of a checkout holds 1.6 to 6 GB (inputs and results). Something clever is needed; that is the first step here, not the recording.
- Measured 2026-12-27 on the store of the checkout ZEUS-WEGA, which holds all programs (`results/orig`: 41641 results; results of older keys may be among them): the prepared inputs are most of the store and are made
  again from the tree. The results are 66 MB as stored one by one, 278 MB as text. Files left behind are already only size and crc32 there. The texts of the steps, each different one once, as one xz per program: 8.0 MB,
  the file lists 1.0 MB. Of this the compiler chain takes 7.6 + 0.7 MB (gopt 4.0, scodgen 1.6, codgen 1.6), all other programs (about 360) 0.4 + 0.2 MB (5.6 MB of text). So the size is no obstacle, but every
  new recording adds to the history, and the compiler corpora take the sources of the tree: their expectations are out of date with every change of a source.
- A frozen set of inputs for the compiler chain is worth what it covers of the passes (owner 2026-12-27). Measured with gcov on the host passes, cc plain, -O, -O3 and scc -O, -O3, lines / branches reached:
  by the 51 sources of `compare/cparse/cases` cparse 83/70 %, codgen 80/70, popt 86/76, gopt 67/59; with all 1286 C sources of the tree 87/77, 83/74, 90/81, 68/62. The tree adds little: the gaps need sources written
  or generated for them. Not in these numbers: the own cases of the corpora of cas (58/41 here), cpp (64/62) and gopt (its levels 1, 2, 4), and runs that were stopped at 30 s (18 of 6685).
- Where the 382 corpora take their inputs from (2026-12-27, read from their corpus.py). Own cases (`cases/`, `tests.txt`, text made by the corpus itself): all but 14. From the sources of the tree: as, cas, cpp,
  cparse, scparse, gopt, codgen, scodgen, popt, spopt, cchain, scchain, plzsys, plzcg (the last two besides own cases); learn reads its `messages.h`.
- A second way in: files of the system root. 37 corpora name some (INPUT_FILES, ROOT_FILES): `libc.a` and `slibc.a` (ld, sld, gld, ar, lorder, objsu, prof, slink ...), programs as test objects (`bin/sync`, `bin/echo`: objdu,
  objhdr, prom, strings ...), `/usr/include` (cpp, cparse), `tmac.an` (nroff, troff), the compiler (adb, fc, fsc). Others may read such files without naming them (the rootlog of a result shows it). With our own root in place of the
  original these change with every repair of 310, and the expectations with them: such a file has to become a fixed one of the case.
- `cases/`, `tests.txt` and the marks `differs.SYSTEM.json` are in git already (`compare/`: 17 MB).

## Steps

1. [x] Measure (see Known and Decisions).
2. [x] The form, decided by the owner: in full, one text file per corpus (`compare/NAME/expected.txt`), no checksums.
3. [x] The root of the corpora from `make install` (`host/tools/mkroot.py`; checkall makes `root.zeus` and `root.wega`).
4. [x] The runner: `host/recon/corpusrun.py` runs a case, `host/recon/corpusref.py` records and compares; the host programs against the native ones on the same case, known differences in `HOST_KNOWN`. The store `.corpus`, the marks
   `differs.*.json`, the `fixed:` lines and the side of the originals are gone.
5. [x] The recording, from the state of 300, step 3e, that passed against the originals: 382 corpora. The inputs: `compare/objects`, `compare/compiler`.
6. [x] The originals out of `paths.sh`, checkall and the documents (2026-12-28): `WEGA_ROOT` and `ZEUS_ROOT` are the systems built here; `versions.py` and `VERSIONS.md` are gone. What still compares with an original (`host/recon`,
   coverage.py, zeuspkg.py, wegaroot.sh, `mkexpected.py write`) goes or changes in 302 and needs it named until then.
7. [x] (2026-12-28) A full checkall in the new form, green on both systems, where the directories of the originals are empty.

## Decisions

- 2026-12-27 (owner): the expectations against ZEUS and WEGA 3.21 end; they are checked into git, in a form that does not make it huge.
- 2026-12-27 (owner): the frozen inputs of the compiler chain are taken with the coverage they have now (about 80 % of the branches); 305 fixes no issues; the coverage is raised again in 315, when the faults are fixed (310).
- 2026-12-27 (owner): no corpus uses a file of a root or a source of the tree. The compiler chain, as and plzcg get generated inputs, collected in `tmp/compiler-set` first; the programs, objects and libraries the cases
  work on are made once by us and checked in with the cases. Until the full run of 300 (3e) is through, with what has to be repeated of it, they stay in `tmp/` and nothing in `compare/` changes.
- 2026-12-27, the generated inputs, measured (`tmp/compiler-set`, not in git yet; 853 files, 4.7 MB on the disk, 230 KB as one tar.xz). No source of the tree, no file of a root. Branches (lines) of the host programs reached, gcov:

  | cpp | cparse | scparse | gopt | codgen | scodgen | popt | spopt | cas | as | plzsys | plzcg |
  |---|---|---|---|---|---|---|---|---|---|---|---|
  | 88.3 (91.0) | 82.4 (92.2) | 82.1 (92.0) | 77.5 (82.2) | 79.6 (86.3) | 78.2 (85.7) | 80.1 (88.5) | 79.7 (88.3) | 78.0 (89.2) | 85.6 (91.9) | 89.4 (95.2) | 82.2 (91.7) |

  How they came about: random programs and changed ones (`tools/gen.py`, `tools/genplz.py`), and for PLZ those of `asgen.py` and `plzgen.py`; a file is kept when it reaches a branch no other does.
  Each run was made with the host program and with the native one of 3.3; where the two differ it does not count (`tools/skip.PASS`), except plzcg and the messages of plzsys: there the differences are the kinds `plzhost.py`
  names, and the addresses of the tree in the listing of plzcg `-t`. They differ nearly always on rejected input: #62 (cas), #503 (codgen `-R`), #507 (plzsys, LONG for the Z80), #506 (gopt, a floating constant as a condition);
  gopt also with those of its debug switches that print addresses.
- 2026-12-27 (owner): the recorded results are kept in full, no checksums in their place: a difference must be seen as what it is. That holds for the files a case makes too (the store `.corpus` has only size and checksum of them).
  Measured on the generated inputs, output, messages and files of all 3048 runs: 37 MB as text, 3.4 MB as git packs it (zlib), 1.4 MB as xz; most of it gopt (17 MB of traces) and the listings of plzcg (7 MB).
  The other corpora, from a sample of the store: about 12000 results, 21 MB of output and messages, 5.4 MB packed one by one; the contents of their files are not measured yet.
  Form: one text file per corpus, sorted by case, so that `git diff` shows what a repair changes; what is the same on both systems stands once; a binary file as a hex dump.

## Log
- 2026-12-27, the files in place of those of a root, made (`tmp/corpus-set`, its README.md has the table; `make.sh ROOT` makes them with the native tools of 3.3, the same bytes at every run): a small library of our own (31 modules, with
  the names the cases ask for), nonsegmented and segmented, with its start-up code; small programs E707, E711, E607, E611, with symbols and without; a program with its profile (prof); macros for -man.
  ld, sld, gld, lorder, objsu and prof work on them. What only runs beside a case (sh, ar, get, bdiff, cmp, the compiler of fc and fsc) is no such file: it comes from the system built.
  The sources (`lib/`, `prog/`, `prof/`, `man/`) and `make.sh` are checked in beside the objects (owner): when a format changes on purpose, the objects are made again from them, with the recorded results in the same commit.
  Then the rest: the programs and core files of adb, an object with every instruction for its disassembler, passwd and group, items for news; prom takes two of the programs above. 130 KB together.
  Found on the way: x-core of adb makes its core files with cc; adb expects the 4-byte pointers of the kernel, so it says "bad core magic number" and the case does not test the reading. The new ones are made by scc and are read rightly.
  The kernel of `adb -k` (`machine: use kernel`) stays the one of the system built: the whole machine of z8k-emu is made from it. Also from the system built: what a program reads as its own (the skeletons of lex and yacc, the manual pages of
  makewhatis, usr/sys of sysgen).
  Open: each corpus moved to these files.
- 2026-12-27 (owner): the kernel the cases of adb, ps and the like work on comes from `src/`, never a frozen one: they must fit the kernel built here, not any kernel (V33-3). What follows from it:
  - The memory of the machine (`mkmachine.py`) takes the symbols and the data from the kernel built, but the places of the members of `struct proc`, `user`, `inode` ... from a table in git (`kernel_layout.zeus.json`), measured once with
    a compiler of `old/`. Measured again with the scc and the headers of 3.3: the same for ZEUS and WEGA, today. Ready as a patch
    (`tmp/corpus-ref/layout.patch`, to be applied when the full run of 3e is through): `mklayout.py` measures with the installed tree (its scc, its headers, no `old/`), checkall does it after the build for both systems and fails when the table
    is not as measured. The table stays in git, because z8k-emu is built before the system. trace.c of z8k-emu had 12 such places of `struct user` as numbers: they come from the same measurement now (`ulayout.h`).
    Proven: the table is the same as before; an int added to `struct user` of a copy is found; the 53 tests of z8k-emu hold; adb, ps, pstat, killall and whodo as recorded.
  - adb has a copy of `struct user` of its own (`src/common/cmd/adb/suser.h`, the pointers as long): today with the same members; the case with a core file made by the scc of the system shows it when they part.
  - The core files of adb are not frozen: `mkcore.c` is compiled in the case with the scc and the headers of the system (scc, not cc as now). The programs adb looks at stay frozen.
  - prof and sprof: the cases with `cc -p` stay (start-up code, mcount and monitor of the libc built); the frozen ptest and its mon.out are only for the cases of the listing.
  - Values that move with every kernel (addresses) are no part of a recorded result: the case takes them from the name list, or they are masked by name; the values the case itself put into the tables are compared in full.
  - The emulator is no kernel: that a real kernel and these programs fit is shown only by a boot in MAME (ps, pstat, adb -k there).
- 2026-12-27, recording and comparing tried (`tmp/corpus-ref/refrun.py record|check CORPUS ...`, over the functions of `corpusrun.py`, which is not changed): 24 corpora recorded with the programs of 3.3 in roots made of the build alone, no
  original; 22 of them run again (strip on ZEUS only; not yet dc, nm): every result as recorded. 6.5 MB as text, 0.8 MB packed file by file; most of it tar, strip and nm. Most results are the same on both systems and stand once.
  - The form holds: the steps with their output, the files with their contents, text as text, a binary file as a hex dump; a difference is shown as a diff. A file the case was given, one written above in the same block, or one of the system
    (`as /lib/libc.a`) is named, not written out: smaller, and the last kind does not change with every build. The programs a case compiles stand in full until the frozen ones are in.
  - A root for the corpora without an original: the installed tree with the modes of `host/release/expected-SYSTEM321.csv` (`mkroot.py`). `make install` into an empty root does not set them all (set-user-id of mv ...).
  - `expect:` lines written for WEGA 3.1 now fail on WEGA (killall, 5 cases): they are to be brought to 3.3 when a corpus is moved.
  - The case two-points of dc never ends (a bug of the original) and costs 30 s a run: to be repaired in 310 or run once.
- 2026-12-27, the templates (all in `tmp/`, made by scripts from `compare/`, which is only read; to take the place of the directories in `compare/` when 3e is through). `tmp/corpus-new/README.md` has the table of the
  scripts; `sh tmp/corpus-ref/new.sh record|check NAME ...` runs a changed corpus, `all.sh` those that need no change.
  - Changed so that no case takes a file of a root or a source of the tree: about 60 corpora. The compiler passes, cas, as, plzsys and plzcg run over `compiler-set`, cchain and scchain compile and link small programs, adb has
    its own programs. `casefile.py` got `-- FILE < OBJECT`, `== object FILE < OBJECT` and the class Tree. The kernel link of the corpus of sld is dropped.
  - `corpus-set/make.sh ROOT` makes all test files, the prepared directories of ld, sld, gld and binutils too, in 22 s: made a second time in an empty directory they are the same bytes.
  - What repeats is written once (`short.py`: a line, a group of lines, a long run of one character); the way back is checked for every block when recorded files are converted. All recorded so far: 39 MB before, 24 MB after,
    3.5 MB as gzip packs it file by file.
  - The kernel sysgen makes is told in words (names new and missing, the version, which members of LIB2), not as bytes: else every change of the kernel changed the result.
  - A host line of a case gets WEGA's root as `$WEGA_ROOT` on ZEUS too (`corpusrun.py`; the preparation of dqueuer in `spoolfiles.py` works around it): nq and xq took the configuration of WEGA into the run of ZEUS, one case
    of xq its dqueuer. In the recorder it is the root of the system of the run; to be done in corpusrun.py too.
  - Not stable: the exit status of a pipeline is that of the process that fails first (#768; diffmk, error, uusend): such cases do without it. The order of processes in the background (uuto): the log sorted.
  - Endless: `gopt` on 8 of the generated files, from level 1 or 3 on (#505, there also without a goto): `compiler-set/PASS/loops` names them. pm-loop of nroffv7 and two-points of dc cost their whole time limit in every run:
    a short limit of their own would do.
  - popt, spopt, codgen and scodgen need `machine: segment0`: gopt before them reads through the null pointer at a block that nothing reaches (#514), on many of the generated files.
  - csh `./d` with a directory reads it as a script: what comes out depends on the numbers of the i-nodes; the step is gone.
  - Expectations of 3.21 that no longer hold: bc src-no-file, m4 wega, dosdir (its `fixed:` lines), killall (WEGA), fsck dump-fails, newinstall (labelit),
    acctcom (in `/bin` on WEGA too).
  - ZEUS and WEGA run in different time zones (PST8PDT, EST5EDT): with one for both more results would be the same and stand once.
- 2026-12-28, in place: the templates moved from `tmp/` into `compare/` (`compiler-set` is `compare/compiler`, `corpus-set` is `compare/objects`), the runner built in, `CORPUS_NOCACHE`, `checkall-nocache` and `corpus_prune.py` gone.
  - The generators the inputs were chosen from (`asgen.py`, `plzgen.py`, `casgen.py`) stand in `compare/compiler/tools`; no corpus runs them. The sources of the test objects of the linkers moved from `compare/ld/test` to `compare/objects/ld`.
    `compare/objects/make.sh` makes the same bytes at the new place.
  - The host programs run on the same cases as the native ones, not on the sources of the tree any more. That found places where popt and spopt of the host died and the native ones went on (#167): the host port tests the pointers now, no
    finding of the sanitizers left but one, on which both die (r_11_c).
- 2026-12-28, the first full checkall in the new form: both builds and the tests of z8k-emu green, 23 of 382 corpora not as recorded. No fault of a program: the order of the entries of a directory was that of the
  file system of the host, recorded in /dev/shm (tmpfs), run in /tmp (ext4). z8k-emu now has an order of its own (by a hash of the name, not the alphabet: a program that has to sort is seen when it does not).
  The results that changed were recorded on both file systems, byte for byte the same, and compared with the old ones: only the order, and what follows from it (which file the next answer of `rm -i` meets).
  The total line of the host's `ls -l` (at, upkeep, uusend) and one empty line behind the interrupt key (learn) went for the same reason: they are the host's.
- 2026-12-28, the full checkall of `47bb8fa47` (released by the owner), the directories of the originals empty for it: both systems built (1817 and 1859 files, no name missing, none too many), the 53 tests of z8k-emu and all
  382 corpora as recorded, ALL OK. Neither the build nor a test reads an original.
