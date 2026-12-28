# 302 ZEUS/WEGA 3.3: `old/` is deleted

## Status

done 2026-12-28.

## Goal

The whole directory `old/` goes: every old compiler (`ccvN`, `sccvN`, vw, their passes and switches), every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...), the headers of `old/head`, and the tools that serve only it
or work only on the originals.

## Done when

- `old/` is gone; nothing in `src/`, `host/` and the Makefiles names it, `OLDROOT` or an old version; checkall without them is green.
- The `#ifdef OLD_*` are out of the passes of the shipped compiler; the passes stay byte-identical with those before.
- The release scripts run in the new form; both systems build themselves under the emulator (`make -C host nativebuild`).

## Steps

1. [x] (2026-12-28) Who still uses `old/` (nobody any more): Makefiles, `host/tools` (oldroot.sh, wbin.sh, checkall.sh), `host/recon` (oldcc.sh, matrix, libc.py).
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them (`old/OLDCC_LOG.md`, 2026-12-23).
2. [x] (2026-12-28) The deletion: `old/`, the tools that serve only it, `make oldroot`, the targets of checkall.
3. [x] (2026-12-28) The documents: `old/OLDCC.md` and its log go with it (they stay in the history, the branch `zeus321`); chapter 6 of HOWTO_reconstruct.md, `CLAUDE.md`, `host/KNOWLEDGE.md`.
4. [x] (2026-12-28) Chapter 13 of HOWTO_reconstruct.md goes into the other chapters; it stands alone to keep the merges from `zeus321update` free of conflicts, so ask the owner first whether more of them come.
5. [x] (2026-12-28) `host/release`: release.sh, zeus-images.sh, nativebuild.sh, the disk with the sources run in the new form; `expected-*321.csv` (sizes, checksums) and `images-zeus321.sha256` written anew.
6. [x] (2026-12-28) `make -C host nativebuild` for both systems (when the owner has released it).

## Decisions

- 2026-12-28 (owner): an increment of its own, until then steps 7 to 9 of 300; done next, not at the very end.
- 2026-12-28 (owner): from `zeus321` come at most fixes, no changes of rules any more. The knowledge how a program is reconstructed stays: more programs, from other media, are to follow, without the old compilers. So the general tools
  of `host/recon` came back (setup.py, odis.py, fnc.py, strictcmp.py, plzdec.py ..., freed of old compilers; `ORIG_ROOT` names the tree of the original), with `SYMPTOMS.md` and the method sections of `KNOWLEDGE.md`; HOWTO chapters 3 and 5
  say how it goes with the compiler of this tree. Gone for good: everything of oldcc, oldlibc, libc.py, the dating, coverage and their tables; also libsetup.py (libraries), asorder.py, plz2c.py.
- What 306 needs of `old/` (which form was written for which compiler) stands in `host/SYMPTOMS.md` (S-ODD-FORM) and the `findings.json`: looked at before the deletion.
- 2026-12-28 (owner): no MAME here, it costs too much time: the boot is tested in 310, the native build in MAME only at the very end, in 350.

## Log
- 2026-12-28: `old/` (827 files) and 136 files that served only it or the originals are deleted: the recon tools but the corpora, `basecmp.py`, `baserec.py`, `basetry.py`, `oddscan.py`, `findings.py`; coverage.py, zeuspkg.py, zeusupdate.py,
  wegaroot.sh, wbin.sh and others of `host/tools`; COVERAGE*.md, LIBC_MEMBERS*.md, ZEUSPKG.md, OPEN_ZEUS. The last commit that has them: `99343be5c`. The OLD_* of the passes were gone since 300, only comments and one dead condition of the host
  copy were left. Proof: `checkall -b`, all 1817 and 1859 installed files byte for byte those of the full run before; the corpora getopt, flow, ld, sld, cas, cchain, scchain as recorded.
- 2026-12-28: HOWTO_reconstruct.md written anew (chapter 13 into the others, the rules of 3.21 out). `checkall -b` again: all installed files the same. setup.py tried on five programs of WEGA 3.1: with an older libc it proposes the end of the own
  code too far behind (wc 0x0e8e, it is 0x0270); fnc.py of wc main: 141 instructions against 138, only registers differ.
- 2026-12-28, `make -C host release` (79 s): both systems as in the new lists, the tape with its checksum, 4 disks, the floppies. Found by it: mktape.py cut the packages of ZEUS behind the first file whose size is not that of 3.21 (the padding of the
  original tape), repaired in `host/tapes/zeustape.py`. The images were not booted (310).
- 2026-12-28, `nativebuild` of both systems (WEGA 671 s, ZEUS 565 s, a second make 45 and 37 s): the same as `checkall -b` but for dates (heads of archives, /wega, cmp.n.d.m, cmp.t.d.m, which nativecmp.py did not know yet) and the saved memory of
  adventure. The kernel of WEGA, whose file cannot be compared (the text of the date has another length): of its objects only ver.o, the date, differs.
- 2026-12-28: no full checkall (CHECK-14): all installed files are those of the full run of `47bb8fa47`; of the changed host copy of the compiler the corpora cc, scc, cparse, scparse, codgen, scodgen as recorded.
