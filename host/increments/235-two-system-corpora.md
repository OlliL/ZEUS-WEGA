# 235: the corpora on two systems, each built and set up for itself

Status: done (2026-12-24). What is left (mandbmgr and whodo on ZEUS) is in 255.

## Decided (owner 2026-12-23)

- Two complete trees, ZEUS and WEGA, both by the shipped tools (`make shipped`) and by the install target, so with /etc, the texts and all the rest
  of the system and the effects of its `#ifdef`s.
- Each is compared with the root of its own original in `tmp/`: ZEUS with `zeus321_root`, WEGA with `wega31_root`.
- This holds until the increment that puts the expectations into the tree and no longer takes them from the original binaries.
- WEGA departs from WEGA 3.1 more and more as the programs of ZEUS 3.21 come in. Each such difference is marked in the corpus as allowed
  and expected for WEGA; one that is not marked fails, and so does a mark whose difference is gone.

## What is wrong today

- `checkall` makes one shipped build only, the one for WEGA (`-DWEGA`). 281 of the 342 corpora compare the original of ZEUS 3.21 with it, on
  the root of ZEUS.
- So a program for WEGA runs with the /etc of ZEUS, and no corpus runs the `#ifdef ZEUS` side of the shipped sources.
- Seen on 2026-12-23: getty for WEGA ended the login and only an unsteady case of ct showed it (#615); `ex -r` of ex2.13preserve skipped its
  commands, since the termcap of ZEUS has no P8, and both sides ran into the time limit; adduser gives another uid on another /etc/passwd.
- `corpusrun.py` has the names already (SYSTEM, SYSTEMS, `system:` of a case), but refuses every system but wega in `case_systems`.

## The aim

| | ZEUS | WEGA |
| --- | --- | --- |
| candidate | `make shipped`, VDEF=-DZEUS | `make shipped`, VDEF=-DWEGA |
| root of the candidate | the installed ZEUS tree (shipped) | the installed WEGA tree (shipped) |
| reference | the original of ZEUS 3.21 on its root | the original of WEGA 3.1 on its root, but for the marked differences |

## Steps

1. checkall: a shipped tree per system (two copies, no change of VDEF in one tree), the libraries and the host programs once if their
   sources do not differ.
2. corpusrun.py: a run per system of SYSTEMS; the root, the environment, the candidate and the reference by system; the system in the key of the
   store. `system:` of a case picks one.
3. Every corpus gets its SYSTEMS. First those whose program has an `#ifdef` of the system (getty, init, su, ps, ed, m4, adb, fsck, fsdb, kdb, quot,
   timex, pstat, queuer, backend, comm.d, problems) or reads /etc; the rest follows.
4. The cases with expectations of one system get `system:` or an expectation per system; the marks of the allowed differences of WEGA, each
   with its reason (the line of CHANGELOG or the issue).

## State

- 2026-12-23: src `make shipinstall` (both systems build and install, about 7 minutes side by side); checkall makes the two trees (not run as a
  whole yet); corpusrun.py runs both systems, the marks work as in "Decided". The emulator reads with VMIN 0 as the kernel of its root (#615) and judges the right
  to execute by the modes of the tree.
- Programs WEGA 3.1 does not have (300, 300s, 450, clear, last, leave, uustat, uusub) run on ZEUS only; so do not whodo and the programs of
  host/OPEN_ZEUS, which run on WEGA only (whodo: mkmachine.py cannot make the process table of the kernel of ZEUS yet; done in 255).
- Open: the first run of all corpora, then every difference of WEGA looked at and marked or repaired; one gopt case (level 5, scc: awk/b.c, cpp.c)
  was unstable once in the checkall of 2026-12-23 and in none of 24 repetitions: the runner now logs TIMEOUT with the state of the processes.
- To do together after the full run (each makes the store of the corpora cold): z8k-emu: the system calls 64 and 67 (as the kernel, `sys4.c`);
  `wegafs.py` `free_data`: the blocks of the second level of a double indirect block are not freed when a file of more than 138 blocks is replaced
  (fsck: "1 BLK(S) MISSING", 2026-12-23).
- The result of the candidate of ZEUS taken over for WEGA (owner 2026-12-23), case by case and without a list by hand: when every path the case looked up
  below its root (Z8K_ROOTLOG, the missing ones too) is the same in both trees (`deps_ok`: contents, mode, names of a directory, or missing in both), the
  output is compared with the original of WEGA without a run. Not for cases with a machine: (terminal, processes: the kernels differ); `checkall-nocache` takes nothing over.
  What a case writes itself does not count: /tmp and /dev are left out, any other file it makes lies in its layer or directory, and the state of the *trees* is compared,
  where it is missing on both sides. A path with a process number must be missing in both, too. Measured with `cc -o a a.c`: the passes, crt0.o equal; libc.a differs
  (tzset under `#ifdef WEGA`), so a link runs on both, a compile (-c, -S) need not. Together with the two items above.
- First results of ZEUS (2026-12-23): what differed in halt, mail, login, down, mvdir were the modes of our install (now `host/tools/keepmodes.py` in checkall: a file the system has
  keeps its mode, as with cp over it). mv: `make install` made mv, cp and ln one file; cp would have become setuid root with mv (corrected in Make.bin.1; the 3.1 disks are right).
  Open: ld, sld, prof, sprof, objdu work on files of the tree (libc.a is ours with -DSHIPPED): their input has to be the same on both sides; nq, xq, dqueuer
  (activeconfig, the backend `be`), admin broken, prs no-get, xstr (exit status of od).
- Done 2026-12-23: system calls 64, 67 in z8k-emu; `wegafs.py` free_data; the take-over (`takes_over` in corpusrun.py). It only proves a case identical: with any difference the case runs. The TZ differs
  between the systems (PST8PDT, EST5EDT), so no case is taken over that has the text TZ in its files or in a program it looked up. Not for corpora with after_step (cas). The first try:
  popt 105 of 105 cases of WEGA without a run, cpp and cparse all their identical ones.
- INPUT_FILES (files of the tree the program only works on: the original's on both sides) and exit statuses of programs whose main ends without exit (RC_UNDEFINED of their own corpus counts in every corpus).
- The first full run, both systems (9.6 h of single runs): ZEUS 230 of 270 corpora identical, 21834 of 22143 cases. All differences looked at so far were the harness (modes, input files, exit statuses, stack
  left over) but one: val died in the shipped build (issue #451, corrected there; it was compiled without -DSHIPPED). ld r129 is marked (issue #79). WEGA: 214 of 324 corpora, 18723 of 24785 cases; to be judged.
- The trees have the modes of the original system, WEGA then those of ZEUS (keepmodes.py twice).
- Owner 2026-12-23: no marks for the cases made from our own sources (4600 of the 6000 differences of WEGA: the compiler of 3.21 against that of 3.1; a mark holds the exact difference, so every change of
  a source would make checkall fail). They run on ZEUS only, as long as the program is the same file in both trees (`proved_on_zeus`, measured in each run; a native program is the same anyhow); when it
  differs, they run on WEGA again. The cases written by hand stay on both systems, with marks for what is intended.
- First complete checkall with both trees (2026-12-23, 2 h 7 min, the corpora 1 h 56 min): ZEUS identical in all 270 corpora (vnews and uucico corrected afterwards), 11042 cases of WEGA left to
  ZEUS, 5873 taken over. WEGA: 224 of 323 corpora identical, 1296 of 13502 cases differ (556 of them codgen, scodgen, cparse, scparse), unmarked yet. Looked at one of each corpus. Intended: the texts
  "Wega", the modes 644 of /etc/mnttab and the logfile, the uucp of ZEUS, fsck checks the free counts (#285), the zone of uuxqt from the kernel. Of ZEUS 3.21 itself: admin -ax dies (#622).
  To look at before marking: lp_nf, text_nf (banner-from), man show, code eighth-bit, local, nroff and troff x-options, reset from-raw, su root-dash-longshell, ex filter, pwck, sh script-binary.
- WEGA judged (2026-12-23): every difference of a case from WEGA 3.1 is in `compare/NAME/differs.wega.json` (89 files). Where the result is that of the original of ZEUS 3.21 the mark says only so
  ('as ZEUS 3.21') and is compared with the stored result of that original, so it does not go stale with a change of a source. The others (398) hold the difference and the reason; compared with the
  original of ZEUS with the name of the system and the time zone masked, only what comes from files of WEGA (passwd, mnttab, checklist, L.sys, whois, the news) was left. No new fault of our
  programs. `corpusrun.py --mark 'REASON'` writes marks for what is new.
- The emulator let a user start a program without the x bit for them when it was the first one of a case (clri, link, dqueuer, sysgen, kdb ...); now "Permission denied", exit status 126, and the
  runner starts a script of the tree so that the exec is refused. The cases of 20 programs expected the old behaviour and are corrected.
- Files the cases only work on are the original's on both sides (INPUT_FILES) in adb, gld, LOAD, fc, fsc, news, nroff, troff too; the memory image `core` counts by its size.
- Open: mandbmgr and whodo run on WEGA only, mkmachine.py cannot make the memory of the kernel of ZEUS (collected in 255; done there 2026-12-25).
- The complete checkall of the night 2026-12-24 said FAILED: its judging line took "NAME SYSTEM" for one word (every corpus failed; corrected), and three cases held the time of the day or of the build
  (newinstall yes-small, tar absolute, uux none; corrected). The corpora with marks run again on the next day without the store, to find such cases: the same results.
- 2026-12-24: two spooler cases held a race of the original (issue #641; corrected), then the complete checkall passed, both systems. Everything marked "Open" or "To do" above
  is done but mandbmgr and whodo on ZEUS (255).
