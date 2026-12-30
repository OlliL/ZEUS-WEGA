# 318 ZEUS/WEGA 3.3: what 310 put off

## Status

done 2026-12-30 (begun the same day, owner); after 315, before 320.

## Goal

The faults found in 310 that are too large to be mended on the way are taken up here, together. 310 enters them in the list; nothing else is planned in advance.

## Done when

- Every entry of the list is mended (ISS-3), or the owner has decided that it stays, and `CHANGELOG.md` says so when a user can notice it.

## The list

0. [x] **gopt: names for the operators, members instead of address arithmetic** (issue #865; owner 2026-12-29: before #818, whose cause is easier to find then). No other result: the corpora of the compiler stay as recorded.
   With it: `tabavail` gives the true answer, the limit of 1000 temporaries looked at (issue #867; owner 2026-12-29).
1. [x] **gopt, `-O3`, `-O4`, `-O5`: wrong results in ordinary programs with nested loops** (issue #818). Measured 2026-12-28 with 40 random programs against gcc: without `-O`, `-O1` and `-O2` all right, `-O3` 0 of cc and 4 of scc, `-O4` 24 and
   25, `-O5` 1 and 1. The system is not built with these levels. Found so far: `propagate()` (reg2.c) leaves out the load of a register at the head of a loop. A pass over the edges between the blocks (load and save where the
   way in does not bring the variable) mends that cause; it is a comment of the issue, not in the tree: with it 4 to 9 of the 40 programs stop with "cannot recreate tree". `-O4` has causes of its own (loops).
   Done (838a5df6c): the loops mended, the register allocation (reg2.c) written new. The generator is `compare/ccrun/mkrandom.py`.
2. [x] **codgen: an expression with two indexed operands and a long value runs out of registers** (issue #812), without `-O` and with `-O1`: "register jam" or "reclaim dest reg not free". Two of the 271 inputs of `compare/compiler` still show it (r_17.c line 169 with cc;
   z4_80.c line 33). The compiler stops with the line, no wrong code; splitting the expression helps.
   Done, with #896 (owner 2026-12-30: both together). What is left (4 of 3000 generated statements, before it 57) is issue #898, for 4.0.
3. [x] **script: "Script started" comes twice when the output is no terminal** (issue #885; owner 2026-12-30): `fflush(stdout)` before the first `fork` in `src/common/cmd/script.c`; the case `session` of its corpus shows it and is recorded again.

## Log

- 2026-12-28: planned (owner), with #818 as the first entry.
- 2026-12-30: #885 taken in (owner). 315 is done; the owner starts this increment in the morning of 2026-12-31, not before.
- 2026-12-30: started (owner). First host/PLZ: nothing of the port was lost, it stands on the branch `zeus33` of the submodule; one overrun more mended there (#832, d5559edaf).
- 2026-12-30: entry 3 done (#885, f00df6a28).
- 2026-12-30: entry 0 done: #865 (b9bf44cd3, 40a5714d6), #867 (f8cccd091). Found with it and mended: #886, #887 (f8cccd091), #888 (a6fac5a32). Found and open: #889 (plzsys, a long source name), #890 (codgen: a parameter changed through a pointer is
  read from its register; cc and scc without any option). For #818: behind `gopt -3` and `-5` codgen reads and writes register variables at `~L1+-1275(fp)`, the mark "no place in the frame" (comment of the issue).
- 2026-12-30: entry 1 done: #818 (838a5df6c), with it #893, #894; found on the way and mended: #890 (5a13b249b), #891, #892. From here on a new fault is only written down as an issue (owner). Open, not in this increment: #889 (plzsys),
  #895 (scc: "expression causes compiler loop"), #896 (codgen, cc -O3: a structure argument overwritten). Next: entry 2 (#812).
- 2026-12-30: entry 2 done: #812 (612b4bc32), with it #896 (cc -O3: a structure argument overwritten). Open, not in this increment: #897 (very large expressions, still "register jam"), #889, #895. All entries are done; for the end of the
  increment (END-3) checkall (CHECK-1) and the full run (CHECK-4, the owner releases it) are missing.
- 2026-12-30: taken in too (owner) and done: #889 (91223da5d) and the first part of #897 (f56b0e68d: `&`, `|`, `^`); its rest is #898. #898 and #895 are for 4.0 (owner).
- 2026-12-30: the full run (owner; on f7c5d27ea): both systems built, all corpora as recorded but popt, spopt and sysgen; they take the code of gopt and codgen as input, recorded again with the proof (34dd5e4b4) and green alone on the same build.
