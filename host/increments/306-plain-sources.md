# 306 ZEUS/WEGA 3.3: the sources written plainly again

## Status

steps 2 to 5 done 2026-12-28 (`make clean` on copies of both built trees: exactly the files of git are left); step 1 decided 2026-12-28 (the owner takes the proposals (a), (b), (c) under Decisions), to be done after the merge into `zeus40`.

## Goal

What was written only for an old compiler or for the byte identity is written plainly again.

## Done when

- The odd forms the owner has chosen are plain; no comment names an old compiler any more.
- `/usr/src` gets the sources remote, local, getfile and putfile are built from, no copies.
- `make clean` leaves no made file behind.
- All corpora as recorded.

## Steps

1. [ ] The programs written in odd forms only for an old compiler (S-ODD-FORM): which are written plainly again (owner decides).
2. [x] (2026-12-28) remote, local, getfile, putfile: one source again (owner 2026-12-25). For 3.21 `src/common/cmd/remote/usr.src/` holds copies of the four `.c` for `/usr/src`, because ZEUS delivers there another SCCS line
   than its programs have. In 3.3 byte identity no longer matters: the programs are built from the same files that `make install` puts into `/usr/src`; the copies go. The `Makefile` of `/usr/src` stays, no other file has it.
3. [x] (2026-12-28) The comments that name old compilers (also the README files of src/common/cmd/plz, the heads of the `corpus.py`: "ccv1, libc-v6" and the `CC` of `progcfg.py`).
4. [x] (2026-12-28) `make clean` left some made files (vdef, egrep.c, expr.c and others; all in .gitignore).
5. [x] (2026-12-28) The warnings of the host passes (SRC-11): host/cc/codgen gives 30 with gcc and 36 with clang (measured 2026-12-28, not new).

## Decisions

- Where to look (302): the odd forms stand in `host/ODD_FORMS.md`, `host/SYMPTOMS.md` (S-ODD-FORM) and the notes of the `findings.json` (`host/recon/oddscan.py`, `baserec.py`). What they say about an old compiler (D12, `OLD_D2Z`, ccv0z) is
  explained in the old notes, which went with `old/`: `git show 99343be5c:old/OLDCC.md`, `old/OLDCC_LOG.md`, `old/OLDCC_SWITCHES_ccv0.md`. Which compiler and libc a program had: its Makefile and `corpus.py` on the branch `zeus321`.

- 2026-12-28 (owner): an increment of its own, until then steps 4 and 5 of 300.

- 2026-12-28, step 1, the list for the owner (nothing changed yet; each group its own commit, proven by the corpora):
  - (a) files that only give the order of the variables of the original in the bss: `exbss.c`, `exrecbss.c` of ex, `advbss.c` of adventure. Proposal: they go; the programs change in their addresses only.
  - (b) locals, parameters and labels no code uses (the frame of the original): the examples of S-FRAME-SIZE in `host/SYMPTOMS.md`. Proposal: they go.
  - (c) `goto` in the place of a loop or an if, dead statements: the 62 functions at S-ODD-FORM in `host/SYMPTOMS.md`. Proposal: plain where System III or the BSD source has the plain form (it is taken over), the others stay.
- 2026-12-28, step 3: src, the heads of corpus.py, progcfg.py, the README files and the tools name no old compiler any more. `SOURCE.md`, `COMPILER.md`, `SYSIII.md` and the notes of `findings.json` stay as they are: they
  tell how a program was found (the compilers: `git show 99343be5c:old/OLDCC.md`).

## Log

- 2026-12-28: step 2: the four copies in `src/common/cmd/remote/usr.src` are deleted, `make install` puts the sources of the programs into `/usr/src` (only the SCCS line differs). Step 4: ten files (vdef of six directories, egrep.c, expr.c,
  gttytype.o, ugetty.o); after `make clean` both trees hold the files of git only. Step 5: no warning with gcc and clang; one was a fault of the port: `zzzcode`, case T of a constant, read `u` in the place of `ut`. The corpora of codgen and
  scodgen as recorded, host and native.
- 2026-12-28: `checkall.sh -b` (NAME=33i) against the build before: only the four sources in `/usr/src` differ, on both systems; no full run (CHECK-14). The native build of both systems (NAME=33i; 498 s, 476 s): all files as in the tree of the checkall; the only faults were those four sources against the lists of the release, written anew with 308.
  Open: step 1.
