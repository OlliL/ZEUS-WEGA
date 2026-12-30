# 315 ZEUS/WEGA 3.3: the corpora once more

## Status

done 2026-12-30 (begun the same day, owner); after 310, before 318.

## Goal

When the faults are fixed (310), all corpora are gone over once more: what they do not test yet, and what they leave out only because of a fault that is gone.

## Done when

- Every corpus was looked at: its gaps are closed, or stand in its `findings.json` with the reason.
- No case is left out, cut or marked because of an issue that is closed.
- The frozen inputs of the compiler passes reach 85 % of the branches, or what is missing is named as out of reach.

## Steps

1. [x] (2026-12-30, Log) What is left out today: `NATIVE_NA`, `EXCLUDE`, `PASS_UNDEF`, `GOPT_ENDS`, the marks `differs.SYSTEM.json`, the notes "no cases" of the issues; each one held against the issues closed in 310, and the case taken in.
2. [x] (2026-12-30, Log) Measured what the corpora reach of their programs, to find the weak ones. The compiler passes have host ports (gcov); how it is measured for a program that runs in the emulator only is open
   (a guess: the addresses z8k-emu runs through, held against the symbols of the program).
3. [x] (2026-12-30, Log) The weak corpora extended, the ones with the largest gaps first.
4. [x] (2026-12-30, Log) The second round for the compiler passes. A fault keeps branches out of reach until 310, as what follows it is undefined and not the same on both sides: #62 (about 170 branches of cas), #503 and #504 (codgen
   behind gopt).
5. [x] (2026-12-30, with each case) The new expectations recorded in the form of 301.

## Decisions

- 2026-12-30 (owner): it stays economical. A program is good at 85 % of its code, all corpora counted together (`corpusgap.py -p 85`); up to 90 % only where that is quite easy; where dead or unreachable places keep a program below, 85 % is not forced and the reason stands in
  `findings.json`. The emulator gets no ICP board: icpload and icpcntrl stay as they are.

## Log

- 2026-12-27: planned (owner).
- 2026-12-30: begun (owner). Step 1: of the skip lists of the compiler passes only the runs are left that print addresses of the program (codgen `-eee`, debug output of gopt) and `as -f` with an option as its argument; cpp and plzsys run 10 cases more, 138 entries of cas and cparse had no file any more.
  `RC_UNDEFINED` (20 corpora did not compare the exit status) is gone: 4 programs were mended long ago, the others and 20 more with the same fault now (#874; the recorded status of getfile was 50, of uusub 255). "Too many page numbers" of nroff has its case and showed that the messages about the
  options were lost (#875). `HOST_KNOWN` and `NATIVE_NA` have no closed issue. The dead inputs of `corpusc.py` (`EXCLUDE`, `PASS_UNDEF`, `GOPT_ENDS`) are deleted.
- 2026-12-30: step 2: `host/tools/corpuscov.py` measures again; it takes the directory of the sources from the tree of the build, not from the `COVERAGE` tables deleted in 302.
- 2026-12-30: three corpora held a crash of the program as the expected result: plzsys (#876), awk by the frame of lex (#877), tbl (#878); mended, with cases. No recorded result holds a fault as a signal any more (what is left: signals a case sends, or that follow from what it tests).
  z8k-emu and the host cas are built with `-Wextra` too, no host program gives a warning with gcc or clang (owner). The host copy of plzsys is mended in the submodule PLZ, branch `zeus33`; the next `checkall -b` is the first one that builds with it.
- 2026-12-30: step 2, measured on ZEUS: 314 corpora, own code reached below 90 % in 137, below 80 % in 45. The largest gaps in bytes: gopt, scodgen, codgen, ex, dqueuer, uucico, as, csh, icpload, lex, troff. The corpora of the libraries
  (libc, libm, ...), kern and ccrun are measured at the driver cc there, so their numbers say nothing about the library.
- 2026-12-30: step 2 done. `host/tools/corpusgap.py` counts all corpora together: ed and edcrypt test one program, dqueuer and xq, the programs of uucp, cparse and scparse share their units, the driver cc runs in many. 90.2 % of the instructions of the programs are reached (453044),
  77.8 % of those of the libraries; 284 functions of the programs are never run, 3090 only in part. That list, not the table per corpus, leads step 3: first the functions never run (without a caller: dead code, an issue), then the largest gaps.
  No corpus can run the kernels and the standalone programs. Not measured: what has no symbols (fsc, fse). `checkall -b` with the new host tools and PLZ: every installed file as before.
- 2026-12-30: step 3 begun with the functions never run. Without a caller: taken out (#879; a caller can stand in a file of any ending: `errbsa` is called by a macro of `tdef.hd`). With a caller, a case now: su (envalt), ed (tstd, stdtab, expnd, lenchk), 4014 (execom), acctcon1 (fixup, bootshut:
  #880), hp (fixtty), file (refill). Next: dc (garbage, redef), cpio (postml), awk (msgfiles), cas (sgetexpr), lex (ctrans), yacc, reserv (waitplace), spell (skipv, ncy), uusend (makedir), text_nf and lp_nf (pr1, pr2), val (chkix), cparse (newsect, rmconv), the queuer (summary with requests), bcheck.
  icpload and icpcntrl need the ICP board, which the emulator does not have. The NUL that ed writes behind an expanded line on a terminal is that of System III to System V Release 4: it stays.
- 2026-12-30: step 3 done. New cases for bc, dc, cb, quot, icheck, upkeep, csh, lex, cpio, 450, ctags, bcheck, cref, objsu, dumpdir, 4014; the faults they found are mended: #881 (dc: an array as the argument of a bc function), #882 (cb: long statements, the end of the
  file in a string), #883 (ctags), #884 (bcheck: the audit trail, negative numbers); more dead code out (#879: cref, lp_nf, text_nf, gopt). Programs: 90.8 % of the instructions reached. Below 85 % stay, the reason in `findings.json`: icpload, icpcntrl (no ICP board), killall, volcopy, kdb,
  frec, ex2.13recover, UGETTY, objsu, text_nf, mmchek, dumpdir, ctags. Known and left: `bcheck -y` that mends the list of free records leaves one index node missing, a second run mends it.
- 2026-12-30: step 4 done: 136 generated programs more in `compare/compiler`, the host pass and the native one agree on each. Branches of the host passes reached (gcov), behind it without what no input reaches or need not reach
  (the macros SCAN, ADD, UNGET, SAVEREGS, debug output, `cerror` and other internal errors):

  | cpp | cparse | scparse | gopt | codgen | scodgen | popt | spopt | cas | as | plzsys | plzcg |
  |---|---|---|---|---|---|---|---|---|---|---|---|
  | 90.2 / 91.0 | 84.4 / 87.6 | 84.1 | 79.2 / 86.3 | 78.1 / 82.5 | 76.9 | 80.3 / 85.3 | 80.1 | 81.2 / 85.3 | 85.6 | 89.4 | 82.4 / 83.7 |

  codgen: what is missing are branches its table does not use (`clocal` SCONV, some letters of `zzzcode`, byte registers in `roverlap`) and conversions cparse folds before; plzcg: operators plzsys does not write (`expand4` ZJMV). Three more minutes of generated programs gave 0.4 % and 0.1 %. The lists `skip.cas` and `skip.cparse` are gone.
  `z1_91.p` of plzcg recorded again: since #876 plzsys writes other intermediate code, and plzcg says 151 (too many operations) in place of the internal error 28.
- 2026-12-30: the full run at the end (released by the owner, on 2133ebc92): both systems as expected, all corpora as recorded but one case of one system, `environment` of script on zeus: the prompt of the shell stood before the first input in place of behind it, as the load
  had it. The case was at fault, not the program: the cases of script run without a prompt now (`PS1=`), recorded again, 15 times green beside 12 busy processes. No installed file changed since the run, so no second one (CHECK-14). Found there, open: #885 (script: "Script started" twice).
