# 235: the corpora on two systems, each built and set up for itself

Status: active (owner 2026-12-23), before the next programs of 230.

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
  host/OPEN_ZEUS, which run on WEGA only (whodo: mkmachine.py cannot make the process table of the kernel of ZEUS yet).
- Open: the first run of all corpora, then every difference of WEGA looked at and marked or repaired; one gopt case (level 5, scc: awk/b.c, cpp.c)
  was unstable once in the checkall of 2026-12-23 and in none of 24 repetitions: the runner now logs TIMEOUT with the state of the processes.
- To do together after the full run (each makes the store of the corpora cold): z8k-emu: the system calls 64 and 67 (as the kernel, `sys4.c`);
  `wegafs.py` `free_data`: the blocks of the second level of a double indirect block are not freed when a file of more than 138 blocks is replaced
  (fsck: "1 BLK(S) MISSING", 2026-12-23).
- The changelog lacks the faults that were fixed under `-DSHIPPED` before the tag `v3.1-wega` (3.1 was delivered byte-identical, so 3.21 is the first with them):
  45 open issues with the label `fixed-in-shipped`. Each: is the fix still in the source, then its line and the issue closed.
