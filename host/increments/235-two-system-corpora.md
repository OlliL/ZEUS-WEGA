# 235: the corpora on two systems, each built and set up for itself

Status: proposed (owner 2026-12-23: who tests corpora for ZEUS and WEGA needs both systems built apart, with their own /etc and the effects of
the `#ifdef`s). The reference of the WEGA side is open, see "To decide".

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
| root | ZEUS 3.21, over it the installed ZEUS build | WEGA 3.1, over it the installed WEGA build (its /etc, termcap, passwd, texts) |
| reference | the original of ZEUS 3.21 | to decide |

## Steps

1. checkall: a shipped tree per system (two copies, no change of VDEF in one tree), the libraries and the host programs once if their
   sources do not differ.
2. corpusrun.py: a run per system of SYSTEMS; the root, the environment, the candidate and the reference by system; the system in the key of the
   store. `system:` of a case picks one.
3. Every corpus gets its SYSTEMS. First those whose program has an `#ifdef` of the system (getty, init, su, ps, ed, m4, adb, fsck, fsdb, kdb, quot,
   timex, pstat, queuer, backend, comm.d, problems) or reads /etc; the rest follows.
4. The cases with expectations of one system get `system:` or an expectation per system.

## To decide

The reference of the WEGA side: WEGA 3.1 differs from the new programs on purpose. Proposal: the byte-identical build with -DWEGA (the old compilers)
on the root of WEGA; it shows what the shipped compiler and libraries change, and the `expect:` lines of the case say what is right on WEGA.
