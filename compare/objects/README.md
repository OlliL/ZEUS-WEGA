The test files of the corpora that stand in for files of a system root (increment 301). Made once by `sh make.sh ROOT` with the native tools of 3.3 below ROOT; the same bytes at every run. No source of the tree in it.

| here | in place of |
|---|---|
| out/ns/crt0.o, libc.a; out/seg/crt0.o, slibc.a | lib/crt0.o, libc.a, scrt0.o, slibc.a (ar ld sld gld lorder objsu slink prof); lib/ has the sources, 31 modules, 30 segmented (without signal) |
| out/ns/tiny | bin/sync: E707, stripped, text only |
| out/ns/eco | bin/echo |
| out/ns/calci, calcs | bin/ld, usr/bin/awk: E711 (separate I & D), with symbols and without |
| out/seg/calc, calci, calcs, calcm | bin/sld, bin/fsc: E607 and E611, several segments |
| out/ns/words, wordsi | usr/bin/whoami, neqn: texts for strings, E707 and E711 |
| out/ns/ptest, ptest.mon | the programs cc -p makes and their mon.out (prof) |
| out/ns/fac, sig, tab, tabi; out/seg/fac, tab, tabi | the programs the cases of adb compile (adb/) |
| adb/mkcore.c (out/ns/core, corei, out/seg/cores: to try it only) | the core files of adb: compiled in the case with the scc and headers of the system, struct user is the kernel's (GEN-15) |
| out/ns/insns.o, out/seg/insns.o | bin/bd, bcmp, fc: every instruction at least once, for the disassembler |
| etc/passwd, group, item1 to item3 | etc/passwd, etc/group (acct, tar), usr/lib/news (news) |
| man/an | usr/lib/tmac/tmac.an |
| manpages | usr/man (makewhatis): 16 small pages, one or more of every section |
| out/trees/binutils, ld, sld, gld | the directories the corpora of size, nm, strip, ranlib, ar and of the linkers work in (`mktrees.py`, `bintree.py`) |
| ../compiler/include | usr/include (cpp, cparse) |

In place of etc/link and usr/lib/font/ftB (prom): out/ns/eco (E707 with data) and calcs (E711).
Made again only when a format changes on purpose (objects, libraries, struct user, mon.out): `sh make.sh ROOT`, then the recorded results of the corpora that use them.
