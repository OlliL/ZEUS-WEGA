# What a difference looks like, and what fixed it

One entry per symptom: what is seen in the comparison with the original (bincmp, odis, fnc, strictcmp), why, and the
source forms that fixed it, in the order to try. Search it first, before a trace: `grep -i WORD host/SYMPTOMS.md`
(the `Keywords:` line of each entry has the words of the diff and their synonyms) or
`python3 host/tools/symptoms.py find WORD ...` (also the notes of every `compare/*/findings.json`).

What is not here: facts of the tools and of the system (`KNOWLEDGE.md`), the state of a function (`compare/NAME/findings.json`).

The entries were written while the programs of WEGA 3.1 and ZEUS 3.21 were rebuilt byte for byte, with the compilers of their time. Those compilers
are gone since increment 302. A new program is built by the compiler of this tree (`HOWTO_reconstruct.md`, chapters 3 and 5): the remedies in the
source hold as before; where an entry names a compiler or library version (v0, ccv1, vw, libc-v6), a switch (`OLD_...`, D1 to D75), `libc.py`, `datemap.py` or
`OLDCC.md`, it says that the difference is the compiler's or the library's: leave it. What they were: `git show 99343be5c:old/OLDCC.md` (`old/OLDCC_LOG.md`, `host/recon/libc.py`).

Upkeep: every difference that is solved adds to the entry of its symptom (a remedy, a limit, a keyword) or opens a new
entry; its findings.json note names the entry: `"symptoms": ["S-..."]`. The line `Examples:` is generated
(`python3 host/tools/symptoms.py write`: every function whose note names the entry), do not edit it by hand.
`symptoms.py check` reports a note that names an unknown entry and an entry without an example. The first names of the
notes (2026-11-29) were set by patterns over the note texts: a note under a wrong entry is corrected when it is met.

When no entry fits, in this order: another compiler (S-COMP-VERSION: the same kind of difference in many functions); wrong types, parameter order and declaration order, which most register differences are (S-REG-ARGS,
S-REG-VARS, S-REG-SCRATCH); the statement forms (S-EXPR-ORDER, S-IF-LAYOUT, S-SWITCH); the frame (S-FRAME-SIZE,
S-FRAME-ORDER); plain forms first, odd forms last (S-ODD-FORM).

Areas: [compiler](#compiler) · [frame](#frame) · [registers](#registers) · [expressions](#expressions) ·
[control flow](#control-flow) · [data](#data) · [library and link](#library-and-link) · [the original itself](#the-original-itself)

<a id="compiler"></a>
## The compiler

### S-COMP-VERSION  many functions differ in the same way
Keywords: compiler, version, ccv0, ccv0z, ccv1, ld r7,r7, move to itself, wrong compiler, neighbour version, stdio.h, oldv7, dating, crt0,
  packed strings, tight frame, loose frame, every function, all functions, D1, D12
Seen: differences in nearly every function of a program, of the same kinds (frame size, return temporary, string order).
Cause: the compiler or the stdio.h of another time (`OLDCC.md`, section 2, "Dating"; `OLDCC_DATES.md`).
Remedy: none with the compiler of this tree; the kinds are noted once per program, not per function. When the compilers of the time were there:
  1. The version whose time the date of the program lies in (`OLDCC_DATES.md`), then its neighbours; measure all of them.
  2. The stdio.h of the time (`old/head/oldv7`: `char *_ptr`, the V7 getc/putc).
  3. A program of the shipped compiler with an old libc: the libc first (S-LIB-MEMBER).
  4. One program can hold objects of two compilers: more of 05/84 has more.o of ccvm and regex.o of ccv1m. Measure each source with every version on its own (a loop over
     the drivers with the other object fixed), also when the SCCS dates are of one day.
  5. A segmented program of ZEUS 3.21 (05/84): measure sccvw, sccvz, sccvk and sccvl; the fewest blocks decide (ff: sccvl 0, sccvk 5, sccvw 10,
     sccvz 59). Magic E611 is `sld -i -z` (code in segment 0, data in 1, no segment entry for the stack), E607 `sld -z`.
  Also: segmented (yacc 06/83): sccv1 gives the packed strings and the code length; the getc/putc functions (setup,
  gettok, cpyact, cpycode, cpyunion, skipcom) became equal only with the old stdio.h (`-I old/head/oldv7`). Under the
  emulator an absolute host path in -I is not seen (only ROOT and the working directory): copy the header directory
  next to the source when compiling elsewhere.
  The Zilog programs of 1981 (plz, uimage, the C part of /bin/as): a parameter still in its argument register passed by
  `ld r7,r7`, which every v0 build drops: ccv0z (v0 and OLD_D2Z).
Examples (22, generated): acctcms ccmp, acctcms kcmp, acctcms print, acctcon2 _inflt, cu transmit, dd match, diff3prog
  getline, diff3prog duplicate, file english, libcurses makenew, od putn, pcat getdict, plz addobj, plz run, plz newsuf,
  plz zname, plz addsuf, ps getmmu, regcmp regcmp, sh await, uimage readn, unpack getdict

### S-COMP-SWITCH  a difference that no source form gives
Keywords: switch, OLD_, no source form, compiler rule, codgen, cparse, popt, scparse, scodgen, spopt, cas, trace, KDBG,
  candidate, K1, cluster
Seen: the source forms are exhausted (written down in findings.json), the same kind of difference in several functions.
Cause: a rule of the old compiler: see the switches of the version in `OLDCC_SWITCHES_<VERSION>.md` and their mechanism in
  `OLDCC.md`, section 3.
Remedy: note the kind in findings.json and leave it. A trace of the pass (`KDBG` printf in a copy) often shows a source form after all
  (a variable used for two purposes, a statement order).
Examples (55, generated): acctwtmp fseek, cas genwop, cas genbop, chkout wfprintf, chkout readchk, chkout getat, chkout
  setnames, code main, csh Dword, date main, dd match, eqn setsize, ex getone, ex setty, ex gTTY, ex dosub, gopt
  asgfold, gopt tmpsearch, gopt initallist, gopt addallist, gopt pralvars, gopt domspace, gopt initopts, gopt islive,
  gopt setlbit, gopt clrlbit, gopt linkreachdefs, gopt solvereach, gopt solvelive, gopt constfold, gopt canopt, gopt
  clearblocks, gopt marklpblocks, gopt liveonexit, gopt orderbl, gopt ceval, gopt insrtstmpmove, gopt mkconstopnd, gopt
  insrtopstmp, gopt insrtlpdef, gopt nodeno, gopt prcgraph, neqn setsize, od cput, od putn, paste main, regcmp regcmp,
  sh copy, sh assign, sh await, time main, units main, units convr, units init, units getflt

### S-COMP-LIMIT  the old compiler stops, or a name goes missing
Keywords: Symbol table out of space, Symbol redefined, empty label, /*~~:*/, _::, 8 characters, identifier length,
  same symbol, register jam, Compiler error, split the file, Not enough core, malloc
Seen: the build stops ("Symbol table out of space", "Symbol redefined", "register jam", "Compiler error"), or the `.s`
  has an empty label (`/*~~:*/`, `_::`), or two names act as one.
Cause: the limits of the old compilers (`KNOWLEDGE.md`): only 8
  characters of an identifier count (an external name is `_` + 7), the symbol table of scc holds about 560 global names,
  and near that limit a function loses its name (which one is chaotic).
Remedy:
  1. Names equal in the first 8 characters renamed (`compare/sld/check_names.py`).
  2. A large file split into the C files of the program, each compiled alone (sld); `accept.py` looks for empty labels.
  3. A jam on one expression: the expression reduced to the smallest case, then the form changed (codgen regargs: the
     cast of a long quotient on the left of a compare went away; cas: `(char *)STAB + idx` needed OLD_D13 in vc).
  4. "malloc: Not enough core" of cparse (ccvz and ccv0p are nonsegmented; ZEUS's own cparse is segmented) on codgen
     table3.c with -DSEG (2026-12-22): seven more globals in mfile3 were too many; the file that needs none of them
     skips the list (`#define TABLE3` in front of the include).
Examples: (generated) none yet

<a id="frame"></a>
## Frame

### S-FRAME-SIZE  the frame of the original is larger (or smaller)
Keywords: frame, frame size, dec r15, sub r15, unused local, spare, unused word, frame word, frame bytes, ldm,
  saved registers, register variable unused, D1, D1S, sfldc, symbol entries, spare words, int unused, int spare, header search, frame list, dummy,
  block local, nested call, segmented member, pointer spare, int u
Seen: `dec r15,#n` differs; the offsets of the locals are shifted by a constant; the original saves a register it never uses.
Cause: the original declares a local (or a register variable) that nothing uses; or the compiler gives frame words of its own
  (vm: the stale sfldc of OLD_D1S; v1: OLD_D1 gives a register variable a frame place at its declaration).
Remedy:
  1. An unused local of the size of the gap, at the place the offsets say (the first declared has the lowest offset); a
     register variable that the original saves but never uses: an unused `register` declaration (Plexus and PCC have them).
  1a. A second long temporary (`ldl %8(r15),rr6` in front of `ldl %4(r15),rr6`): an assignment inside a condition that also converts
     (unsigned long product into a long); as a statement of its own in front of the `if` it is gone (df printit, ZEUS 3.21).
  2. v1 (OLD_D1): move the `register` declaration to the free word (date main, time main).
  2a. v1 (OLD_D87): one word more above the autos, the code equal: an && without a call on the left of a || in a
     condition with a call reserves a temporary it does not use (awk cgotofn); no source form.
  3. vm (ccvm, crt0 11/16/83 or 11/18/83): the count of symbol entries in front of the function, not a spare
     (`OLDCC.md`, vm; `OLDCC_REGSLOTS.md`). When no number of declarations fits: rename one local
     of a function in front (kernel iget, sig, slp of ZEUS). A word in the wrong function (one gains it, another loses it): K extra
     `extern int` lines at the top (0 .. 40, real builds) give the count; then a declaration of a name the file does not
     use otherwise (a name used later makes its entry anyway and does not count), e.g. expr `char *ltoa();` of System III.
     Headers the file does not use count too (flow: `<sys/types.h>`, `<sys/stat.h>`; a declaration of calloc, mktemp,
     strcpy, strcat at the top does not, they are used later). A word that one K gives and another K takes from a
     function before it: move a declaration in that function (flow mktrace: the `static` behind the register locals
     gives first its word, no spare); search K and that move together.
     Many functions with words the original does not have, for every K: not vm at all. Programs of 06/84 and 08/84 (dump, restor) are of
     ccvz, whose frames are tight; the bss tells it (S-DATA-BSS: a static without a value). Measure the drivers first, then K.
  3a. The frames of v1 (a word for every register variable) with the strings of vm (padded, in front of the switch table) are no mixed compiler: vm, with an unused
     local or two headers in front (acctcom _zregex and _cat of ZEUS 3.21; the same modules in libPW gave the form; 2026-12-24).
  4. A frame smaller than ours: one local too many, or one variable used for two purposes in the original; a nested call in place of a
     local (`opsub(mknode1(3, 0L), np)`: cas opneg, opplus of ZEUS 3.21: the same code, the temporary at another offset).
  5. Frame words that are no variables: a block local shares the word of a temporary outside its block (codgen cbranch
     `int t`), a nested call as an argument takes a temporary (codgen expand `rfind(.., rclass(..))`), a return
     temporary (S-FRAME-TEMP); count these before adding a spare.
  6. Two compilers that agree on an extra word (ld and sld index16) point to an unused local of the common source
     (guess); spare words that match the number of register locals point to D1 (v1) or D1S (vm; sld, kernel lock.c).
  7. The segmented copy of a member shows the type of a spare (a pointer takes 4 bytes there) where the nonsegmented
     one cannot tell (libc ctime).
  8. The extra word is used: a loop of its own counts with it (units init: the copy loop of the dimensions with a
     fourth int `j`, the offsets told which loop; bincmp masks frame offsets, `cmp` finds it; 2026-12-09).
  9. vm, the counts per function (whois, 2026-12-09): measure with a strict per-function compare (frame offsets kept)
     and N dummy `extern int` in front of each function in turn; then replace the dummies by forward declarations of
     functions defined later, unused headers, or a local that removes a word (oldname: `copy(buf, dirname(path))`).
     What no plain form gives stays as unused externs or an unused local (an odd form, increment 171).
     The names count too (ZEUS 3.21, ld, 2026-12-23): clearst frees the entries along the hash chains, so the names of the
     locals of this and the earlier functions decide which block a register local gets; a spare that an older compiler needed
     moves the count as well. Take the names of Plexus or System III first, then search names, order and count together
     (cparse and codgen alone, `/lib/vm/cparse -E e < x.i; /lib/vl/codgen -E e < e.I`: 0.3 s a trial; hill climbing over the
     number of wrong frames). A header that declares less (ld.h without its 36 `int f();`) needs fewer dummies.
     A program built again by a newer compiler (sld of ZEUS 3.21 by vw, 2026-12-23): the spares written for the older one are the
     whole difference; take them out first (13 functions of sld).
  10. One frame word less than with a local of the function: the variable declared in the blocks that use it (codgen
     allo: `int cls;` in both loops; 2026-12-22).
  11. K differs between the nonsegmented and the segmented form (libPW cat of ZEUS 3.21: 24..26 and 23): a structure in one form only makes
     entries of its own (its members); plain locals (`char *r0, *r1;`, the address of the first passed) made both right with the same headers.
     Headers count only when the guest sees them: an absolute -I of the host is ignored, use a relative one.
  11. A few bytes too many (ZEUS 3.21, cparse clocal, 26 against 24, 2026-12-22): `return( p )` of a pointer reserves a
     temporary of 4 bytes above the locals of the block that is open. Directly behind a block with locals it lies above
     those; in a `{ }` of its own (`else { ...; return( p ); }`) codgen gets the base anew at the brace.
  12. vm, one function wrong whatever the headers give (cpio missdir, prs read_mod of ZEUS 3.21, 2026-12-23): the declarations directly in
     front of that function (one unused name there took the word), a local moved into the block that uses it (cpio gethdr), a
     register variable in front of the ints when the offsets show the free word at the bottom (prs read_mod). When a
     search changes the source by a pattern, anchor it at the definition: `name(arg)` also matches a call in front of it.
  13. Two functions want different numbers of entries: a second header (or externs) between them, in front of the later one (more ttyin: <sys/times.h> on top, <math.h> in front of readch).
  14. Many modules of one program wrong at once (sh, 5 modules, ZEUS 3.21, 2026-12-23): add N names to the header they all include and
     count the right modules for N = 0..60 (the picture repeats every 37 names). All but one right at one N: that header has a system
     header more (N is its number of names: 17 = <sgtty.h>), and the module that is wrong at N and right at 0 includes it itself.
     All right at N = 0 but a few modules (csh): the header is right, look at these modules: spares made for the older compiler (an array one longer:
     take the size of the base source), then one or two forward declarations in front of the first wrong function (N names put in front of each
     function in turn), last an unused local, whose name and place count too. The place of a new variable shows in the data (a word behind the SCCS line).
  11. vm, a whole module off (uucico pk0.c of ZEUS 3.21, 2026-12-23): write down the list of frame sizes of the original per
     function, then try sets and orders of the headers it may include against that list (cparse and codgen alone); one header
     more (`<sgtty.h>`) gave all twelve frames. First make sure of the target list: one wrong entry finds nothing.
  12. One function with a word more or less although the module is right: a block with its own locals around a part of it
     (uucp ulockf.c onelock: the message and its length declared in a block around the write).
  13. vl (sccvl): one or two functions of a module 2 to 8 bytes too large, slots of register variables (`OLD_D1S`): what the names are called
     does not matter, how many there are does: a name more (`extern int x;`) in the function or in front of it, and the autos before the register
     variables (icp_isdead, icpflush of the ZEUS kernel, 2026-12-25). Measure on the object: the frame of cparse alone does not show all of it.
  14. vl, bio and sio of the ZEUS kernel (2026-12-25): two system headers more gave all frames of bio but one; a frame that stays wrong by the
     same amount with every set of headers has an unused local of its own (physxfer, getchar). The number of globals counts like a header: in sio
     one table in place of ten arrays put three frames wrong, and a header more (text.h) hid it. So first the globals, then the headers.
     "Symbol table out of space" is the limit for the headers: when frames are measured with cparse alone, a run that stopped there looks like a
     hit; compare the number of functions.
Examples (150, generated): LOAD cksum, LOAD dsum, acctcom _zregex, acctcom (library), acctcon2 _inflt, acctwtmp fseek,
  adb chkget, adb doprnt, adb printregs, adb endpcs, at filename, awk cgotofn, bcheck check, bootzeus getb0, bootzeus
  ttyinit, bootzeus mtcommand, bootzeus mdstrategy, cas opneg, cas opplus, cas asmrel, chkin keyword, chkout putline,
  codgen allo, cparse defid, cparse argdebug, cparse buildtree, cparse tymatch, cparse efcode, cparse clocal, cparse
  tcopy, cparse tyreduce, cparse lookup, cpio gethdr, cpio missdir, crash rduarea, crash prod, csh process, csh echo,
  csh setenv, csh glob, csh dobackp, date main, datem date, datem tim, df printit, dumpzeus flusht, expr advance, flow
  mktrace, flow tmprm, get get, gopt eread, gopt talloc, gopt wrtree, gopt setposition, gopt optflow, gopt rm_deadblks,
  gopt pushblk, gopt checkloop, gopt initopts, gopt setsymtable, gopt countreachdefs, gopt initreach, gopt confluence,
  gopt indupdate, gpasswd catlist, gpasswd main, icpcntrl getports, icpload main, icpload status, ld next_entry, ld
  index16, ld chk_ranlib, ld load2, ld main, ld load1, ld middle, libPW _zregex, libPW _cat, libacu agetent, libacu
  agetstr, libcurses makenew, libdm cnvt, libdm _pdpreq, libdm symscan, more xprintf, more ttyin, passwd main, plz
  suffix, popt findcopy, prs read_mod, ps access, rm interact, scparse defid, scparse argdebug, scparse buildtree,
  scparse tymatch, scparse efcode, scparse clocal, scparse tcopy, scparse tyreduce, scparse lookup, sed fcomp, sed
  execute, sed dosub, sh await, sh e3, sh exfile, shut broadcast, sld table16_entry, sld index16, sld slookup, sld
  pslookup, spopt findcopy, spopt regof, str getseq, str listing, str append, str mailcopy, str matchsev, tarzeus main,
  tarzeus putfile, time main, ttyconfig main, ttyconfig readdev, uimage putsym, utszeus physxfer, utszeus ctstart,
  utszeus mdstart, utszeus mdint, utszeus mtclose, utszeus getchar, utszeus smdopen, utszeus smdstrategy, utszeus
  smdstart, utszeus zdstart, utszeus icpopen, uucico pkopen, uucico onelock, uucp onelock, uulog onelock, uux onelock,
  uuxqt onelock, whois newuser, whois init, whois lower, whois oldname, whois find, whois setfield, whois setstr, whois
  update

### S-FRAME-ORDER  the locals lie at other offsets
Keywords: frame order, offsets, declaration order, mirrored, swapped, inner block, block local, temporary, paroff, ~L1,
  chain, q = last = x, framemap, case block, behind the autos, struct in place of array, argument registers in the frame
Seen: the same frame size, the locals permuted; a mapping that mirrors when two declarations are swapped.
Cause: the frame layout (`KNOWLEDGE.md`, "How to read the code of the compiler": arguments area, saved register parameters, locals in declaration
  order, locals of inner blocks, temporaries, saved registers).
Remedy:
  1. The declaration order (x declared in front of c ...); `host/recon/framemap.py` gives new -> orig per function.
  2. A local into an inner block (sibling blocks share places) or out of it.
  3. A chain or statement order: `q = last = x` against `last = q = x`, or two statements.
  4. A local declared in a case block shares its place with the temporaries of codgen (cparse falloc `s`, clocal `long
     val`); a local of an inner block lies behind all autos, where a temporary would be (adb exform `THEN POS t; t =
     get(..);`).
  5. The temporaries start behind the declarations of the last block: `case QUEST: { int a1, a2, a3; ... }` (cparse
     buildtree, an odd form).
  6. ZEUS 3.21 (cparse, 2026-12-22): a `register` variable that gets no register takes its place in the frame in the order of the
     declarations, mixed with the ints: `int i; register high, low;` (dclstruct), the ints before the pointers prev, next
     (lookup), `kk` before `k` (chkstr).
  7. One variable of the function used in two places against a local in each of the two blocks (cparse optim `t1`); the reverse,
     locals of each block (cparse genswitch).
  8. An array of the argument registers against a structure (`struct { char *r0, *r1, *r2; } regs;`): the array stores by a computed
     address (`lda`, `ldl @rr6`) in a segmented program, the structure directly (libdm _pdpreq).
Examples (34, generated): bcheck check, chkin header, codgen reclaim, cparse dclstruct, cparse chkstr, cparse optim,
  cparse genswitch, cparse lookup, csh main, date main, daytime main, dfilter main, gopt main, gopt asgop2, gopt
  operand, gopt eread, gopt addblk, gopt clearflags, gopt betainit, gopt orderbl, gopt chkcalls, gopt setedges, gopt
  savecolors, gopt nodeno, libdm _pdpreq, ps przom, scparse dclstruct, scparse chkstr, scparse optim, scparse genswitch,
  scparse lookup, time main, uimage putentry, whois gmatch

### S-FRAME-TEMP  a value goes through a temporary of the frame (or not)
Keywords: temporary, return temporary, return value, frame temporary, nested call, call value, ld r2 from frame, D1R,
  D53, D14L, D14T, return(f()), slookup, return(e), return temporary per block, lookup, dead store, per statement,
  f(g()), return(yyparse()), single statement, tcc form, tccscan, v1l, inner block, behind the autos
Seen: the original stores a value into a frame slot and loads it again (or keeps it in r2 where we store it).
Cause: return temporaries (OLD_D1R, OLD_D53), the value of `&&`/`||` (OLD_D14L), the temporaries of call arguments (OLD_D14T).
Remedy:
  1. `return (f(x));` against `f(x); return;` or a variable: the form decides the temporary (adb frsize, slookup).
  2. A nested call as argument against a variable first (kpseek, setnames).
  3. The compiler of the time (v1j: no return temporary; v1l: with it).
  4. A frame of exactly the autos rules out a `return (e)` in that block: the shipped codgen takes a return temporary
     behind the autos of the block for every return with a value (adb frsize: `frsize(&b); return;`).
  5. `return (lookup());` through a function that returns the value itself: the spare word of the frame was its return
     temporary (ld and sld slookup, pslookup).
  6. `p = f(p); p = g(p);` takes no temporary (popt drops the store into the overwritten register), `g(f(p))` takes one
     (codgen order, expand); the temporaries of an expression are reset only per statement (gopt initopts).
  7. Dead code that popt deleted leaves its store: `i = 0;` behind the last return, `if (0) a = 0;` (S-REG-RELOAD).
  8. `f(g())` keeps the result of g in a frame temporary, and the temporaries of nested calls get their slots in a
     fixed order (cat, savestr: single statements); `return(yyparse());` reserves the 2-byte return slot, `yyparse();`
     none (liby main).
  9. The value of `&&`/`||` stored by `tcc` into a frame temporary and tested from there (`test @fp; jpr ne`; lex: 36
     places): the compiler v1l (`OLD_D14L`, `OLDCC.md`, v1l). `host/recon/tccscan.py` finds the binaries with this form:
     acctcom, shut, error, units, not built yet (units getflt alone with ccv1l -S has the form of the original: a hint).
  10. The return temporary lies behind the autos of the block of the return: a local that only an inner block without
     a return uses goes into that block, the frame ends at the autos (bcheck chkindex `{ long n; n = countbits(..); }`,
     ccv1p, OLD_D53). physvio of the ZEUS kernel (sccvl): `char segno` in the inner block, its exits by `goto bad` to a
     `return(1)` behind it. The frame of cparse alone does not show the temporary: measure the frame in the object.
  6. ZEUS 3.21 (popt jumpsw, 2026-12-22): a compare of two calls `abs(a) > abs(b)` spills the right one into a frame
     temporary; a variable `d1 = abs(b); if (abs(a) > d1)` adds a frame word of its own (the frame one word larger).
Examples (19, generated): adb frsize, bcheck chkindex, codgen match, codgen freereg, codgen argsize, codgen member,
  cparse clocal, gopt initopts, ld slookup, popt toofar, ps kpseek, regcmp regcmp, restorzeus doit, scodgen argsize,
  scparse clocal, sld slookup, sld pslookup, spopt toofar, str parse

### S-FRAME-ZERO  `@fp` against `0(fp)` (a frame operand at offset 0)
Keywords: @fp, 0(fp), ~L1, offset 0, frame operand, lda rN,~L1(fp), ld rN,fp, shrink.sh, D18, D18A
Seen: `ld r2,@fp` where ours has `ld r2,0(fp)` (2 bytes shorter), or the other way round.
Cause: the old compilers write the frame operand at offset 0 as `0(fp)` (OLD_D18), ex has `@fp` for the stores of the
  parameters (OLD_D18A) and shrink.sh of WEGA turns the rest into `@fp` (`OLDCC.md`, D18; `src/common/cmd/ex/shrink.sh`).
Remedy: the compiler of the version; for ex the rules of shrink.sh (`~L1+0(fp)` is left alone).
Examples (3, generated): ex listchar, ex normchar, ex vgotab

<a id="registers"></a>
## Registers

### S-REG-VARS  the register variables are other registers
Keywords: register variable, r14, r13, r12, rr12, declaration order, register parameter, ldm, saved registers, procopt,
  leaf, scratch pair, rename, saves r14, no home, procopt rename, ld r1,r7, unused register
Seen: r14 where we have r13; another `ldm` set; a parameter kept in its register in the original, spilled by ours.
Cause: register variables go from r14 (scc: r13) down in the order of declaration, a pointer of scc takes a pair, a
  `register` parameter comes first; popt `procopt` renames the registers of leaf functions.
Remedy:
  1. The declaration order and the types (long, pointer: a pair).
  2. A parameter that is not spilled is `register`; a copy `ldl rr12,rr6` of a spilled parameter is a local
     `register char *p; p = a;`.
  3. An incremented register is the pointer, not a counter.
  4. `ld r1,r7`, `ld r3,r6` in a leaf function: a register variable that procopt renamed; the source has `register`
     there, also unused (codgen ncopy, chk, init; cparse argdebug `register a;`).
  5. The original saves r14 and gives a parameter no home: a `register` parameter (cparse fhashv, vfdzero, defalign);
     it uses r7 and saves nothing: not `register` (cparse cisreg).
  6. A list walked through a register copy declared first, `for (j = 0, p = q; ...)` with q a plain parameter: the
     prologue stores all parameters by ldm and procopt renames p (cas opmatch).
  7. In a leaf function with `register y; y = yr;` (procopt: y in r4) the original uses r7 in a few places: there the
     source names the parameter, not its copy (cal jan1: `if(yr > 1800) d -= (yr-1701)/100;`, `cp r7,#%0708`).
Examples (37, generated): LOAD rdword, LOAD cksum, LOAD dsum, cal jan1, cas putrow, cas pstlook, cas ohdrinit, cas
  nlwrite, codgen efcode, codgen adrput, codgen gencall, codgen sucomp, codgen match, codgen rbusy, codgen allo, codgen
  rclass, codgen allocreg, codgen freereg, codgen rwprint, codgen regjam, codgen tabclear, codgen nxwork, codgen fcmd,
  codgen gswitch, codgen rfind, codgen regrestore, codgen regsave, gopt initopts, gopt prgraph, nroffv7 main, objhdr
  basename, plz suffix, popt regof, ps kvtop, spopt regof, troffv7 main, whois hasmeta

### S-REG-ARGS  the arguments are in other registers or spill slots
Keywords: argument, parameter, extra argument, one argument too many, useless load, rr6, rr4, r5, r3, r7, spill, spilled offsets, parameter order, type, long, int, callee
Seen: the spill of the arguments at other offsets; the caller loads other registers.
Cause: the first argument in rr6 (r7), the second in rr4 (r5), a word after them in r5 or r3: a wrong parameter order or type.
Remedy: the order and the types from the callers (mput(stream, data, n)); `long` against `int`; a struct for a mixed record.
  A register loaded in front of a call that takes fewer arguments (`ld r4,2(r15)` in front of l3tol with three): the original
  passes an argument too many (restor indblks: `l3tol(&bn, cp, 1, used)`, 2026-12-24).
Examples (11, generated): gopt tprint, gopt addaffect, gopt checkalias, objdu main, plz addobj, plz run, plz newsuf, plz
  zname, plz addsuf, restorzeus indblks, uimage readn

### S-REG-SCRATCH  the same code with another scratch register (r2 against r3, rr2 against rr4)
Keywords: scratch register, r0, r1, r2, r3, rr0, rr2, rr4, rl2, rl3, register choice, pair, getreg, allocreg, idle,
  weight, D2, parentheses, grouping, &&, ||, nested if, comma, switch value, RKTEMP, r2 busy, stored last, early return,
  else break, empty then, goto, jump out, temp of the switch, float register, f0, f1, f2, f3, flds, float copy,
  consecutive stores, member of a global, struct member, symuse, D75, local array element, argument, ld r7,@r2, D5A,
  split a pair, rr6 before rr4, D2WS, gswitch, libscreen, default last, default first, dispatch behind the arms, D6Z
Seen: one instruction or a few take another register; the rest is equal.
Cause: the register choice of codgen (`OLDCC.md`, D2) and what codgen still knows of a register at that point.
Remedy, in this order:
  1. Wrong types, parameter order, declaration order first (most register differences are these).
  2. The grouping of a condition: `a ORF (b ORF (c ORF d))` (adb getreg), `rel && (rel == r && lev == l)` (readchk);
     nested `if` where `&&` gives the registers back (lay_out, chk_ranlib).
  3. The statement form: a copy into a variable, the call as argument, the value kept in x first (p2tag).
  4. The switches of the version (D2: OLD_D2*): `OLDCC_SWITCHES_<VERSION>.md`.
  5. A copy by the comma: `x = (t = expr, t);` gives `ld r2,r0` (gopt setsymtable), `prev = t = bucket[i]` none; `l =
     lab = getlab()` and then `fprintf(..., l)`: rmove takes r2 for the slot stored last (cparse prtdcon).
  6. The switch value stays busy in r2 across the arms: `switch (lock) { case 0: ...; case ISLOCK: break; default: ...
     }` in place of nested ifs (libcisam isread); the switch temporary (`ld r2,r13` before the dispatch) stays until the
     first call, so a block reached by goto from the cases and placed behind the `break` of another case gets other
     registers (doprnt conv_int). An index computed beside the switch value (`switch (sels[j].type)`, the first case)
     takes rr0 with the TEMP in r2, rr2 in the original: no source form (an if chain, (int), +0, *&); v0 `OLD_D2PT`
     (zmprint main, m4 yyparse).
     ZEUS 3.21 (codgen mycanon, szty, tbytes; 2026-12-22): the body inside the case (`case EQ: ...: if ...`), a test
     behind the cases inside `default:`: the switch value stays busy, the test takes r3 (r7).
  7. `... ANDF (off-(base=...) < ... ANDF off >= base)` keeps off in its pair (adb stfind, findsym); `if ((a || b) &&
     c) ... else if` (perror 0_2).
  7a. sccv1 (yacc, 2026-12-09): behind `!(x & m)` as the condition of an if or a term of its && chain the registers of
     the test go back (OLD_D80: rr2 for the next pair; `ld r6,tab(r7)` behind `mult rr6`).
     v1 too (2026-12-12): without the `!` for a one-bit test (`bit`), only the registers the test loaded (awk relop,
     assign; lint2 chkcompat in its System III form `(q->decflag&LDI) && (...)`, its odd `if (!...) ; else if` gone).
  8. A conditional jump out of the block in place of a nested block or `&&` (v1): the register the condition
     loaded is free again, while its value stays known (the next value takes r2, the name is copied out first):
     `if (arg[1] != 0) return(0); { switch ... }` for `if (arg[1] == 0) { switch ... }` (backend setopt: the switch
     value in r2); `if (!a) ; else if (b)` (or a goto past it) for `if (a && b)`; the other way round
     `if (*p) { ... } else break;` for `if (*p == 0) break;` keeps p known in r2 (backend dostty). Try both directions;
     the neighbour version (v1c: D2CT, D3H) shows the same picture in one function but breaks others.
     A label in front of the statement frees the registers too (acctdusg makdlst: `goto set; ... set: dl = dp;`,
     `while (0);` the same; lint1 lprt: `lnp->lid = id; flgs: lnp->flgs = (uses&VALADDR)?0:...;` an unreferenced label
     makes codgen forget that r2 holds lnp: the value of the `?:` takes r2 and lnp is loaded again into r3, as the
     original has it; `lnp[0].flgs` and `(*lnp).flgs` change nothing).
     Solved only by the switch OLD_D3N (lint1 opact): `if ((!(a & M)) & (!(b & M)))` has the value of the second `!` in r2 as the first
     in the original (`and r2,r2`, the first value lost), r3 and `and r2,r3` in ccv1; tried without change: `&&`, operands
     swapped, `== 0` forms, nested ifs, `& 1`, `!` without parentheses, an unreferenced label in front of the statement.
  9. Float registers, consecutive stores to members of one global (v1j): `tb.ta_cpu[0] = ub[i].ut_cpu[0];
     tb.ta_cpu[1] = ...; tb.ta_kcore[0] = ...` take f0, f1, f2, f3 in the original, f0, f1, f0, f1 here: the store to a
     NAME made codgen forget every register that held that name (symuse), also an idle float register that held another
     member. No source form changes it; v1j `OLD_D75` (match3.c asg, regs3.c symuse: only the register that holds the
     same member, the same offset, is forgotten; acctprc2 output).
  10. An argument loaded from an element of a local array (`f(a[i])`, also `_filbuf` of `getc(a[i])`): the original
     computes the address in r2 and loads into r7 (`add r2,r15; ld r7,@r2`), v0 the address in r7 (`ld r7,@r7`): no source
     form; `OLD_D5A` (v0, v0a, v0p; paste main, cparse dclargs);
     the same for `f(tab[k].m[n])` of a global array of structures: about 480 forms, none (backgammon prtmov, 2026-12-24).
  11. rr4 against rr6 for a word that splits a pair (v0): a word request with r0 .. r3 busy and rr4, rr6 free takes r4 or
     r5 here, r6 or r7 in the original (libscreen-v1 wsavescrn `ld r6,%0012(r6)`). About 144 source forms, loops,
     parameter orders and file orders without change; v0 `OLD_D2WS` (getreg, d2vfirst; not in the dispatch of a switch, gswitch: that one keeps rr4).
  12. rr0 and rr6 against rr2 for a new pair right behind a store (v0): the original keeps no name in a word register after
     an assignment, so the register of the stored value is plain idle and rr2 is taken (eqn shift2, bshiftb `VERT(...)`);
     v0 `OLD_D2NW` (rnassign; v0a has it for globals only, `OLD_D2NS`; 2026-12-09).
  ZEUS 3.21 (popt, 2026-12-22): in one `||` chain of two compares the second takes r3 (`if (off > roff + 3 || roff >=
  off + n)`, `if (reg == r10 + 2 || reg == r10 + 3)`), two separate `if` give r2 twice; a call as the first term of the
  chain (`ovlap(...) || reg == r10 + 2 || ...`) gives r2 twice too: the call split into an `if` of its own gave ZEUS's
  (isused). `if (*a++ != '#' || *b++ != '#') return -1;` keeps the argument register (r6) where two `if` load r2
  (compare). `natural(l)` of the register copy `l = loc` gives `ld r7,r6`, `natural(loc)` the reload from the frame
  (setcon). `} while ((n /= 10) > 0);` divides in rr2, `n /= 10; } while (n > 0);` in rr4 (itoa_).
  13. The dispatch of a `switch` (vw, vz): codgen writes it behind all arms, so its registers depend on the last arm in the source: `default:`
     last, not first (cas iputline, exprtype, evalint, symreloc, genlop of ZEUS 3.21), the body inside the case and not behind
     the inner switch (cas exprreloc), 2026-12-23.
  14. The switch value in r0 copied to r1 (`ld r1,r0; rl r1,#2`) where we copy it to another register: the scodgen of ZEUS 3.21
     (08/28/84), `OLD_D6Z` of sccvz; no source form (cas genwop, genbop; 40 tried, 2026-12-23). Measure with ZEUS's own scc
     (`z8k-emu -r tmp/zeus321_root /bin/scc`) before searching a form.
  15. A value stored and compared (sccvl, zd and smd of the ZEUS kernel): `if ((next = d ? a : b) == &tab) { d = !d; ...`
     gives r2 for the `!d` behind it, `next = ...; if (next == &tab)` r4.
  16. A label between two statements starts the scratch registers again: `if (x) x = 0; else {...}` (no label in front of the
     store: the next register goes on) against `if (x == 0) {...} x = 0;` (a label: from r2 again) (smdint).
  17. sccvl, mtstart: the statement behind `n = min(...)` starts at r3 in the original, at r2 in ours: there was no n, the call stood in
     the argument (`out(addr, min(...))`), its value goes to a temporary of the frame, not to a variable.
  18. sccvl, mdstart: a whole block one register pair higher: `if (x == y) continue;` in front of it was `if (x != y) { ... }` round it.
  19. Statements that index tables, or globals side by side: which objects share a symbol decides, S-REG-ARRAY.
Examples (64, generated): acctdusg inblks, acctprc2 output, adb stfind, adb getreg, adb findsym, awk relop, awk assign,
  awk instat, cas iputline, cas symreloc, cas exprtype, cas evalint, cas exprreloc, cas genlop, cas genwop, cas genbop,
  chkin readchk, chkin apply, chkout wfprintf, chkout readchk, chkout getat, code main, codgen mycanon, codgen szty,
  codgen tbytes, codgen reclaim, eqn funny, eqn shift2, gopt asgfold, gopt clrmat, gopt tmpsearch, gopt initallist, gopt
  addallist, gopt pralvars, gopt setlbit, gopt clrlbit, gopt linkreachdefs, gopt solvereach, gopt solvelive, gopt
  clearblocks, gopt marklpblocks, gopt liveonexit, gopt orderbl, gopt ceval, gopt mkconstopnd, gopt nodeno, gopt
  prcgraph, join output, ld chk_ranlib, lint1 opact, lint1 lprt, lint2 chkcompat, lp_nf setopt, m4 yyparse, paste main,
  sld lay_out, text setopt, text_nf setopt, vls getwd, vls wsavescrn, vnews wsavescrn, yacc setup, yacc hideprod,
  zmprint main

### S-REG-ARRAY  another scratch register, because neighbouring globals are one array
Keywords: scratch register, r3 against r2, r3/r4 against r4/r6, neighbouring globals, consecutive addresses, array, struct, element,
  same symbol, table of constants, table as index, index with | 0, grouping of tables, #define, first statement only, known register, symdrop, fpsym1, symtab0, ZEUS 3.21
Seen: single instructions take another scratch register (S-REG-SCRATCH), always around two or three globals that lie side by side
  in the bss: a load of the second one takes the register of the first one again, or only the statement in front of a store to one
  of them has the other register.
Cause: codgen knows what a register holds by the symbol, without the offset: a store to one element of an array forgets the
  registers that hold any other element, and a load of another element takes the register of the first one.
Remedy:
  1. The globals as elements of one array (or members of one struct) with their names as `#define`: codgen `struct sym *fpsyms[3]`
     with symtab0, fpsym1, fpsym2 (acon: fpsyms[2] is loaded into r3, which held fpsyms[1]; mkhash: only the first of the
     statements behind the store has r3; 2026-12-22).
  2. The value must be known in its register first: `symtab = getmem(n); symtab0 = symtab;` (two statements), not the chain
     `symtab0 = symtab = getmem(n)` (mkhash).
  2a. The other way round, tables of constants side by side in the data that are arrays of their own (kernel of ZEUS, sio sioparam, 2026-12-25). Used as an
     index (`tab[wr4[k]]`) they gave 49 differing instructions as ten arrays and 21 as one table `x[10][2]`: the table looked right and was not.
     The index had an operator, `tab[wr4[k] | 0]`: its value holds no symbol, the index register is free again; with it the ten arrays are
     identical (the one table with it: 7). `+ 0`, casts and `* 1` change nothing. So the fewer differences do not decide the grouping: try it
     together with the forms of the index.
     How to find it: split the table in two at each place, see which statements change, and ask at each whether the original takes the register again
     (same symbol) or another one (another symbol, or none held). An odd form that mends one place of several (a `while` for an `if`) was a
     false trail: the right cause mended all at once.
  3. The way to it: the register lists of getreg and rsreturn printed (a copy of the host codgen, which gives the output of the
     original), and the question which state gives the register of the original.
Examples (4, generated): codgen mkhash, codgen acon, scodgen mkhash, scodgen acon

### S-REG-RELOAD  a value is loaded again from the frame (or kept in its register)
Keywords: reload, loaded again, from the frame, home, parameter, label, unreferenced label, unused label, static local, goto label,
  forgets, if (0), dead code, D3, D3J, D3K, D3B, knowledge, known in register, loop label, type of the use, cast,
  regforsym, (unsigned), early return, if (n <= 0) return
Seen: the original reloads a parameter or a variable from its frame home (`ld r2,%0000(r15)`) where ours uses the
  register, or the other way round.
Cause: what codgen knows of a register at a statement: at a label no jump names the old compiler forgets the parameters
  (OLD_D3K), at a label of several jumps it keeps only what all of them knew (OLD_D3J); behind `&&`, `||`; behind a store.
Remedy:
  1. v0, v0p: a static local in the function: the parameters are forgotten at its start (OLD_D3SL; col emit, m4 lookup, cpp subst). The other way
     round, the original keeps the parameter: the static belongs in front of the function (popt findbyte).
     No static: the neighbour driver first: ccv0p loads a parameter again that stands in the register it is wanted in (`ld r7,0(r15)` with r7 known), ccv0 does not (apropos, whatis, getNAME: ccv0p;
     mkstr: ccv0). A parameter in r4, r5 beside register parameters: OLD_D3KR; behind `return f(...)`: OLD_D3K2. Last an unreferenced label in front of the statement (dd main).
  2. Dead code that keeps a parameter in the frame: `if (0) a = 0;` at the start (deledge; mkleaf, qmkstore do without it now: try the plain form again after every change of the compiler).
  3. A block reached by goto: `if (0) { L: ... }` (the code behind a label is entered without the knowledge).
  4. `(p = expr)->field = 0;` reloads p behind it (mkhash, mkdomtree).
  5. A goto label clears what codgen knows, a loop label does not (sld main, read_symbols, scan_options).
  6. A use with another type than the name is reloaded (regforsym misses it): `q = (char *)p` with q a `char *` (ld
     chk_ranlib), `(unsigned char *)dictp` (libcisam open), `long *l; p = (int *)l` (longswap); kept in its register:
     `sr[0].sr_seg` in place of `sr->sr_seg` (slibc segmon); v1 wants the very type: `unsigned num; int size;` (calloc
     0_2).
  7. vc: a cast of an int parameter loads it from its home: `switch ((unsigned)n)`, `a[(unsigned)sub]` (cas error,
     optim).
  8. v0 behind `&&`/`||` (OLD_D3K2): only the first two parameters stay known, and those the condition names (neqn
     integral `if (p1 != 0 && p2 != 0) shift2(p, p1, p2)`: p2 in r5; 2026-12-08).
  9. v1l, `k++` of a parameter (OLD_D76): the register it came in stays known, its copies are forgotten; the original
     tests the old k (acctcom __getrnge, a bug of the original; 2026-12-09).
  10. v0 behind the `?:` (OLD_D3KQ): the first parameter stays known, the second unless the statement names it outside
     the `?:` (eqn move: amt from its home), and those the `?:` names; the others are forgotten (eqn paren: `rightc` from
     its home and r5 a scratch register; max, bshiftb, nrwid, m4; 2026-12-09).
  ZEUS 3.21 (codgen rdr, 2026-12-22): a parameter loaded again from the frame (`ld r3,6(r15)` where ours keeps r7)
     behind the test of the parameter: `if (n <= 0) return;` in place of `if (n > 0) { ... }` (readsyms, readnums,
     readtab, mapsym `if (p->tn.rval == 0) return;`); the label behind the return makes codgen forget the argument register.
     A condition of several calls with ||: `if (a) goto bad; if (b(p) || c(p)) { bad: return(0); }` loads p again for b, one if with || keeps it
     (restor ishead; 16 forms by script).
  11. v0p, float: a value just computed with is loaded again (`fdiv f0,f1; ...; flds f0,_words`), or the double result of a call goes through the
     frame (`fldd 134(fp),f0`): about 2300 forms, none; `OLD_D22` not segmented (hangman pscore, startnew; 2026-12-24).
Examples (51, generated): LOAD puthex, SEND substr, SEND getn, acctcom __advance, acctcom __getrnge, acctdusg inblks,
  adb stfind, adb exform, adb findsym, bcheck chkdict, codgen readsyms, codgen readtab, codgen readnums, codgen mapsym,
  eqn move, eqn paren, eqn shift2, getopt getopt, gopt cmwalk, gopt denorm, gopt prquad, gopt readmems, gopt mkhash,
  gopt testbit, gopt checkops, gopt initallist, gopt addallist, gopt deledge, gopt mkdomtree, gopt domspace, gopt
  islive, gopt vnumber, gopt canopt, gopt clropt, gopt fillindvar, gopt chklpdefs, gopt setedges, gopt canshare, ld
  chk_ranlib, neqn integral, restorzeus longt, restorzeus ishead, sh assign, sld chk_ranlib, spellprog an, spellprog
  ize, spellprog y_to_e, spellprog bility, spellprog skipv, whois getline, whois setstr

<a id="expressions"></a>
## Expressions

### S-EXPR-FOLD  a constant folded by us and computed by the original (or the other way round)
Keywords: fold, folded, OFFSET, offsetof, ldk r5,#0, sub r2,r2, constant, sizeof, x - x, zero, + 0, add r2,#0, negate, subl, cast, pointer cast, (char *), ldk,
  constant switch, optim, D23, D65, D82, ?:, then arm, ldk r2,#0, && value, long mask, high word, & 7, ~0xfff8, unsigned constant, index of a table, HASH, & 0177777
Seen: the original computes at run time what ours has as a constant (`subl rr4,rr4; subl rr4,#20`), or keeps `add r2,#0`.
Cause: cparse folds a cast of an integer constant to a pointer only in optim (`OLDCC.md`, v1, folding); codgen optim
  drops x - x and a zero addend (or not: OLD_D23, OLD_D65).
Remedy:
  1. `-(long)sizeof(x)`, `~(long)MASK` are computed by every old compiler (OLD_D82); with the shipped cc only a pointer cast in the chain
     keeps the constant: `ctob((long)(char *)USIZE)` (ps prcom).
  2. `(rv >> 8) - 1 + 1` keeps the zero addend (usable, OLD_D23). `0 - x` gives `neg r2; add r2,#0` where `-x` gives `neg` alone
     (eqn bshiftb, shift2: `0 - VERT(...)`).
  3. The difference of two arrays (`&a - &b`, `a[i] - b[i]`): v0 and v1 compute it (OLD_D65); the shipped cc folds it to 0; a constant switch
     `switch (sizeof(x))` keeps the load of its value (cas igetaddr, putrow).
  4. `t == STRTY ? (int)dimtab[s+1] : 0` (the conversion in the then arm; cparse instk); if/else in place of `?:` for
     constants written to the frame (`ld 8(r15),#1`, `clr`; codgen); `return (a && b)` gives the `ldk r2,#0` of the
     value (cparse treeeq).
  5. Solved by a compiler (dqueuer, 2026-12-01, OLDCC.md D65, ccvq) after no source form did it: the original has `ld r2,#K; sub r2,r2; ld r5,r2; exts rr4` for `OFFSET(s, m)` of the
     FIRST member of a frame struct (x - x of two equal frame ICONs, the left load stays), every other member gives
     `ld r2,#K+n; sub r2,#K` (as ours). All our compilers (shipped cc, ccv0, v0p, v0a, v1, v1c, v1j, v1l, vc, vl, vm, vz) fold
     the equal pair to `ldk r5,#0`; no form of about 250 measured does it: `(char *)&s.m - (char *)&s` with every cast
     (int, long, unsigned, char *, int *), a struct or array first member, `&s.a.b` through a typedef struct, pointer or
     array bases, `+ 0`, a variable on both sides. Only `int *` operands give a late `sub r4,r4; sra r4,#1`. The macro of the
     original is OFFSET of `<spool.h>` (`(off_t)((char *)&(struct.item) - (char *)&struct)`), the structs Dstat and ippid.
     The `sub r2,r2` is popt's form of `sub r2,#K` (no -O: `ld r2,#K; sub r2,#K`): the codgen of the original does not
     fold ICON K - ICON K; a test codgen without the x-x rule for ICONs gives setstat, not the register pair of
     `(long)OFF(s, first) + off` (`OLDCC_LOG.md`, 2026-12-01). With `OLD_D68` and the offset on the right of the
     long addend (`off + (long)OFF(s, first)`) every place is exact.
  6. A long ANDed with a small constant gets `ldk r2,#0` for its high word (`and r2,#0`, popt); the original has none:
     the mask has the high word 0xffff, whose and codgen leaves out: `n & ~0xfff8` (also `0xffff0007L`, `~0xfff8L`)
     for `n & 7` (bcheck tstbit; setbit and clrbit beside it have `n & 7`). Casts, `7L`, `7 & n` change nothing.
  7. ZEUS 3.21 (popt isjump, 2026-12-22): `if (c) return 1; return 0;` (and `c ? 1 : 0`) give `sub r2,r2` for the 0,
     `return (c);` of a condition `ldk r2,#0`.
  8. A test and its call that nothing reaches behind an unconditional `jr` (without popt): the front part of an `&&` is constant,
     `if (sizeof(char *) != sizeof(int) && n < 5) f();`: the nonsegmented object keeps the code, the segmented one runs it (the loose doprnt.o).
  9. The addresses of a few words of a table differ, all by the same amount, and the code is equal: an index folded in signed instead of
     unsigned arithmetic (nroff and troff of ZEUS 3.21, `vlist[abs(HASH(..))]`: -37 for 65499 % 300 = 99). `& 0177777` around the
     unsigned difference folds it right and gives no code where it is computed at run time; the casts to unsigned do not (2026-12-24).
  10. Two constants added one after the other to the address of a local array (`neg r3; add r3,#50; add r3,#8; add r3,r15`) where the original
     has one (`ld r3,#58; sub r3,r2; add r3,r15`): `newtry+25-first`; 286 forms, none; v0 `OLD_D5S` (backgammon eval, 2026-12-24).
Examples (14, generated): bcheck tstbit, cas igetaddr, cas putrow, cas ohdrinit, dqueuer backmgr, dqueuer summary,
  dqueuer setstat, eqn bshiftb, ex dosub, gopt vnumber, nroff findr, ps prcom, reserv lockpid, troff findr

### S-EXPR-BYTE  byte against word, signed against unsigned
Keywords: byte, word, char, unsigned, signed, extsb, sign extension, logical shift, sra, srl, compare without sign, rl2,
  lobyte, hibyte, param.h, ldb, (unsigned char), &= 0377, -=, int arithmetic, D8, tcc, extsb r2, (char)(a == b), daddr_t, (long) cast, cpb,
  ldb rl,rh, ule, ugt, zero extension, exts, PLZ, BYTE constant, mult, ldb immediate
Seen: `ldb`/`extsb` where ours has `ld`; an arithmetic shift for a logical one; a byte subtraction.
Cause: the types of the source (`OLDCC.md`, D8).
Remedy:
  1. The type: `unsigned` parameter (putbits), `unsigned` char (asmimm), `register unsigned i`.
  2. `code = code - 0x3C` (int) against `code -= 0x3C` (byte) (asmfield); `(unsigned char)5` as argument (opsub).
  3. `c1 &= 0377` on a char loads and stores it back (bcmp); a char compared with 0x80 is a byte compare with -128 (file).
  4. `tcc; extsb r2` for the value of a compare of a char: every old compiler up to ccvm does it (OLD_D8L), not ccvz (sign of 06/84 to 11/84: cu.c 3.8 transmit) and the shipped cc (there `(char)(a == b)`); `(char)n + '0'` narrows
     before the add (popt findbyte).
  5. A compare signed in the original where the type is unsigned: an older header: daddr_t is a long in the sys/param.h up to 04/83 (`old/head/oldv7/sys`; df, icheck).
     A `ldb` of the other byte of a word (`4(r15)` for `5(r15)`): `lobyte` of the older sys/param.h names the high byte (`old/head/oldlobyte`; fsdb get, put; issue #610).
  6. `(char)f(x) == 'c'` gives `cpb`; `x >> 8` on an int gives `ldb rl,rh; extsb` (an additional `(int)(char)` gives a
     second `extsb`, dqueuer backmgr); `putc((int)*str++, f)` gives `extsb
     r6; ld r7,r6`; `if ((c = *str++) < '0' || c > '9')` keeps c in rl3 (doprnt).
  7. Struct fields declared `unsigned` give `ule`/`ugt` branches; `(unsigned)x` in `long += x` gives `ldk r4,#0` (zero
     extension), a plain int `exts` (sld).
  8. PLZ/SYS: a constant times a BYTE variable: `16 * b` gives `ldb rl6,#%10; xorb rh6,rh6; mult rr6,r6`, `b * 16`
     gives `sllb`, `WORD b * WORD (BYTE 16)` gives `ld r6,#%0010`, `BYTE 16 * b` loads the constant first (as oseek).
Examples (21, generated): adb within, bcmp main, cas ohdrinit, cas asmfield, cas asmimm, cas putbits, codgen efcode, cu
  transmit, file english, fsdb get, fsdb put, gopt aliasm, more checkf, more readch, od cput, ps within, setlp number,
  sld setupout, units get, whois oldname, whois gmatch

### S-EXPR-BIT  `bit` against `and; test`, and other test forms
Keywords: bit, and, test, tcc, testl, comparison, ld r2,r3, switch, case 0, != 0, == 0, mask, flag test, cp, compare as statement, testb, addl,
  !*b++, testb rl2, testb @r14, & 0xff00, precedence
Seen: `bit rN,#k` where the original has `and; test` (or the other way round), or a `tcc`.
Remedy: `if ((p[4] & 0x80) != 0)` gives `and; test`, `if (p[4] & 0x80)` gives `bit` (chk_ranlib); `(x >> 2 & 1) == 0`
  (mapregs); `ferror(fp) != 0` gives the tcc of the original; `if (s == 0) ;` for a lone `cp` without jump (symreg).
  Also: `if (!*b++)` gives `testb @r2`, `*b++ == 0` gives `ldb; testb` (popt equstr); no `!= 0` behind an `addl` (the
  flags are used directly, the comparison writes `testl`; codgen); `(x & m) != 0` (ranlib); `if (x) ; else {...}`
  (libcisam isexit).
  Also: `if ((a[i] = *cp) != 0) cp++;` gives `testb rl2`, `a[i] = *cp; if (*cp) cp++;` gives `testb @r14` (ar); `if
  ((ch = *s) & 0x80)` avoids a copy (sld unpack_run); `cursym.sseg << 8` without a mask, `if ((w12 = ...) & 0xff00)`,
  `if (!(a & b & c))` give the `and` forms (sld load2td); `!c & 0x20` (a precedence bug of the original) gives `ldk 1/0;
  bit` (sld warn_sym_redef).
  Also: a long `&` as the condition of an `if` is copied through a new pair by the shipped cc (`ldl rr4,rr2; and r4,r6; and r5,r7; ldl rr2,rr4; testl rr4`), the old
  compilers and in place (OLD_D2X); with the shipped cc the comparison `!= 0` does it.
  Also: `extsb r3; and r3,#7; ld r2,r3; test r3; jr eq`: a `switch` on the masked value with an empty `case 0` and a `default` (ranlib of
  ZEUS 3.21: `switch (sym.sn_type & N_TYPE) { case N_UNDF: break; default: stash(&sym); }`); no form of `if` gives the copy.
Examples (6, generated): chkin copyfile, chkout wfprintf, gopt sameopnd, ranlib main, ranlib nextel, upkeep modify

### S-EXPR-ORDER  the operands, the address arithmetic or the stores in another order
Keywords: operand order, order of evaluation, commutative, address arithmetic, index, base, (char *)TAB + offset,
  one expression, chain, a = b = c, two statements, store order, D19, D19P, D19K, D5, assignment in an argument,
  increment, postfix, max, min, .extern, first use, multiplication order, struct on the stack, constant offsets, row,
  post-increment, address twice, x++
Seen: the same instructions with the operands swapped; the index added before the base; two stores in another order.
Cause: the order of the operands in the source (`OLDCC.md`, D19), the address forms of codgen (D5).
Remedy:
  1. The operand order of the source: `q == defs[*pk]`, `betatbl[x].x1 == betatbl[q].x1` (initreach, srchdflist).
  2. An element of an array of arrays stays in its plain form `a[i][j]`, `p->a[i][j]`: the order of row, column and
     address is the compiler's, not a source form (OLD_D5G: global (column + row) + address, behind a pointer pointer +
     (row + column); OLD_D5GR, v0: global (row + column) + address; OLD_D2M: the product in the pair of the index
     register; banner, cb, join 2026-12-05). Do not bend it (`p->a[0][i*N+j]`, `(tab + g * 5)[k]`, `*(int *)((char *)tab
     + ...)`): such forms of older work (cas stalloc, gopt initlive) are candidates to be written plainly again.
     The address as one expression `(char *)TAB + offset` only where the source has a byte offset.
  3. A chain `x = y = z` against two statements (deltmplpdefs, fixtemp, newnode).
  4. The store order is the source order: `p->type` before `p->rval` (cparse conval), `r = t = talloc()`; the chains
     `p->left = l = l->left` against `l = p->left = l->left` (cparse clocal, all 8 combinations measured).
  5. An assignment inside an argument is evaluated first: `sectfull(DATA, size = X)`, `block(SCONV, q = p->left, ...)`,
     `ncopy(t = talloc(), ...)` (cparse).
  6. Increments: the right one of a statement first (`taglist[ntaglist++] = ...dimtab[i++]`); `++cnt[x]` against
     `cnt[x]++` (the postfix form computes the address twice); `for (i = 0; c > 1; ++i) c >>= 1`; `n += 1; n &= ~1`
     (inc, res); `} while ((i = i + 1) <= *nsegs);` (load, add, store).
  7. `max`/`min` as macros in PCC's argument order (the harder side first gives the turned compare; codgen sucomp); the
     mask as a statement of its own (`wx &= 0x7fffffff;`, adb exform); `if ((i = a - b) < c)` against two statements
     (libcisam itpress); a comma inside a switch or if expression (cparse yylex).
  8. The `.extern` list of the original object names the externals in the order of their first use: the order of the
     statements (libcisam isaddindex).
  9. `BLOCKS * disks` gives `ld r3,BLOCKS; mult rr2,disks`, `disks * BLOCKS` the reverse (tar); `x = n; x >>= 1;` gives
     `ld r9,r5; sra r9,#1` (sld mget).
  10. A stack array read with constant offsets (`|C|(r15)`) is a struct in the source, not a `char tmp[16]` with casts
     (sld load2seg, put_sym, read_entry_hdr); a row of a table is a struct field `reslist[x].d`, not `*(int *)(tab + x *
     8)`; the offset of a field is `(char *)&h.f - (char *)&h` (sld patch_hdr).
  11. `return *(*(int **)(q + 6))++;` keeps the old value in a local; `if (--*(int *)(q + 4) < 0)` is the pre-decrement
     test (sld get).
  12. `x = a + b; x /= 8;` against `x = (a + b) / 8` (codgen efcode: `sz = parmax + maxoff; sz /= 8;` gives the sum in
     rr2 and the move to rr6, as PCC writes `spoff /= SZCHAR`).
  13. `lseek(fd, boff + (long)OFF(req, rq_state), 0)` with a long global `boff` gives `ld r3,#K; sub r3,#M; ld r5,r3; exts
     rr4; addl rr4,boff` (the long on the left, the cast sum in rr4); `(long)OFF(...) + boff` goes via rr6 and `ldl rr4,rr6`
     (dqueuer backmgr).
  Limit: an assignment operator (`x += e`) takes the address of x first when its need su is larger than that of e
     (codgen setasop `sul > sur`); a float e loaded from memory has su 0, so `ub[i].f += (double)l/c` cannot get the
     right side first by a source form (acctprc2 enter).
  14. ZEUS 3.21 (popt memreg, 2026-12-22): `&regs[i][len + 1]` gives `lda r3,1(r12); add r2,r3`, `&regs[i][len] + 1`
     gives `add r2,r12; inc r2,#1`.
  16. ZEUS 3.21 (conval, 2026-12-22): `p->tn.lval + (unsigned)val` and `(unsigned)val + p->tn.lval` give another code; the same
     line of the shared file optim.2.5 has the one order in cparse and the other in codgen.
  15. ZEUS 3.21 (codgen zzzcode, argplace; 2026-12-22): the address of an lvalue computed twice (`inc r3,#12` thrown
     away, `lda r4,cnt` twice) comes from a postfix increment: `x->tn.lval++` for `+= 1`, `cnt[i]++` for `++cnt[i]`.
Examples (32, generated): banner banfil, banner banset, banner banprt, cas exprval, chkout setnames, cparse conval,
  cparse genswitch, dqueuer backmgr, dumpzeus main, ex getone, frec getblk, gopt almap, gopt dfs, gopt initlive, gopt
  killdefs, gopt initreach, gopt clearflags, gopt srchdflist, gopt deltmplpdefs, join output, libdm atoi, objdu main,
  objdu dump, objhdr main, objhdr lookup, objsu objsu, plz doload, scparse conval, scparse genswitch, sprof main, whois
  setfield, whois prefix

### S-EXPR-CALL  a call, its arguments and its value
Keywords: call, argument, call as argument, variable, temporary, ?: argument, one call, return value, r2, no return,
  falls off the end, stack arguments, printf, five arguments, nested call, assignment in an argument, widened result,
  undeclared, implicit int, cut to int, K&R argument, putc
Seen: an extra copy before a call, two calls where the original has one, a value left in r2.
Remedy:
  1. The call as argument instead of a variable (setnames); `flag ? "a" : "b"` as argument gives one call (tcreat).
  2. The copy of the parameter as argument: `r = p; ... getfile(r)` (load1arg).
  3. No `return` at the end leaves r2 as it is (put_pad, sgetnode, domloops).
  4. An assignment inside an argument (S-EXPR-ORDER); a nested call as argument takes a temporary, a variable in
     between does not (codgen expand `p = argprep(p, c); p = canon(p);`); `defalign(talign(..))` without a local the
     original does not store (cparse beginit, endinit); `(long)(unsigned)(idx = f(..)) == 0` widens the result from r2
     into rr0 (cas yylex).
  5. A function that returns a long or a pointer and is not declared: the result is cut to an int (cas.h: symreloc,
     italloc, stalloc, namalloc, mkseg); an argument must have the type of the parameter (K&R: `(long)(unsigned)` for a
     long; cas asmins); the segmented member shows `index()` not declared `char *` and `execl(..., (char *)0)` (libc
     execvp, popen, system). The sign in a listing: `ld r5,r2; exts rr4` behind the call and rr4 stored, where the original stores rr2 (ff
     seer: `long lseek();`).
  6. A `?:` as the argument of a call can give the call in both arms (tail merge brings one back): `if`/`else` with two
     calls (sld); the stdio macro as an expression statement, `--p->cnt < 0 ? f(c, p) : (int)(*p->ptr++ = c)`, not an
     `if`/`else` (sld printf core).
Examples (7, generated): adb frsize, chkout setnames, ff seer, gopt dotree, gopt domloops, gopt markall, more printf

<a id="control-flow"></a>
## Control flow

### S-POPT-MOVE  popt moves a block (or keeps it) other than the original
Keywords: popt, codemove, block, moved, moved up, moved down, behind, in front of, exit, ret, return, tail, common tail,
  jpr, jump to the next label, goto, label, comjump, xjump, tend, D20, D45, D49, D50, D51, D52, merge, loop inversion,
  switch head, dispatch, random search, block order, raw code, every popt, return (v), workaround, cold block, error block, goto lib, done(2), v1j, v1p, ccv1p, poptrace, 24 nodes,
  jump back, done block, common exit
Seen: the same instructions in another order; a block (often a `return`) stands behind the exit in one and in front of
  it in the other; an error block in a gap behind a `break`.
Cause: codemove of popt moves a block behind a jump to the site of a jump to it (`OLDCC.md`, D20; the old popt: OLD_D20,
  OLD_D20S, OLD_D45 ... OLD_D52).
Remedy, in this order:
  1. Whether a jump stands in front of the target decides: `if (c) goto L; L:` leaves `jpr L2; L:` and codemove takes
     the block, `if (!c) { L: ... }` does not.
  2. A block reached by goto: `if (0) { L: ... }` behind the code it belongs in front of (gopt checkops, clropt). First the plain form with a
     `continue;` at the end of every arm of the loop body, or an else-if chain with one behind it (aliasm, buildgraph, vnumber, 2026-12-17).
  3. The goto skeleton of the original's physical order (codgen match, getreg, regjam).
  4. The combinations by script, not by hand (codgen sucomp); the version's popt switches.
  5. Whether a label has a jump in front of it decides between xjump (merge) and codemove (move): the common tail
     inside the last case, the other cases `goto` it (codgen getreg, regjam); the then part jumps into the call of the
     else part when the label behind the else part holds no jump, behind `break` or `goto` the jump is followed first:
     `x += n; return;` in place of `break` (cparse cinit); a case falls into the next in place of a `goto` (popt rmove).
  6. `if (a || b) goto x;` directly in front of a label that the code at x names goes to the loop inversion branch of
     codemove (z21.c, within 24 nodes); a label inside the block without a goto from there: `else if (...) { zapright:
     ... return; }` (optim).
  7. Cases that end with `return (v)` in place of `break` (cas symreloc: else the return block behind the switch is
     moved); `default: error(...); break;` as the first case (cas exprtype, evalint).
  8. A load or clear stands in front of the jump to a common `return` and the original has it at the target: write the
     return out (`return 0;` for `goto done`, a `return p;` in the inner branch; ld load1, ensure_buf, 2026-12-23).
  9. Method: the raw codgen output (`-S` without -O) through every popt (v0, v0p, shipped, v1 with and without its
     switches): the popt that gives the layout names the pass (od putn, dd match). An odd form found against a popt rule
     can hide a rule that is too wide: sh getch `goto dq`, inout `break` and csh Dword became plain forms when OLD_D20
     was narrowed (`OLDCC_LOG.md`, 2026-11-28). prs printflags and objsu longsym (v1, 01/83 and 03/83): byte-identical
     with the popt of v1j, the driver ccv1p (`OLDCC.md`, v1p; measured with poptrace.sh, gone since increment 210; 2026-12-08).
     The same for odd forms that were made for ccv1: bcheck chkdict (a plain for with break), error substitute (ccv1l
     was taken for the file), lint1 chkstr (the three `return( 1 )` of System III) are plain forms by ccv1p; OLD_D20 is
     what moves them (popt built with OLD_D20 or OLD_D52 alone, 2026-12-08).
  8b. A `return` that the original has behind an `exit(1)` of a usage check: the rest of the function in the else
     part, `if (bad) { fprintf(...); exit(1); } else { ... }`; the jump behind exit(1) takes the return block there and
     changes the layout of the loops behind it (quot main, 2026-12-08).
  9. A cold block at the end of the loop body: `if (s[0] != '-') goto lib; ... lib: call; next: i++` puts the loop head
     and the dispatch behind the entry jump (sld main, endload); popt moves an error block into the gap behind an
     earlier `break` and shares its tail with the other error calls (sld scan_m_opt: a goto stub gives the code but puts
     the string in the wrong place of the pool).
  10. A `goto` or `done(n)` written in several places is not merged: the shared `done(2)` comes from `if (...) { ...;
     goto writeblock; } done(2);` (tar writearchiv); a `goto` into an `if` chain (libc fltioc, odd form).
  12. The order of the moves decides: `if (A || B) x++; else if (C) {...}` keeps the later `x++` (the last arm falls into
     the label) and the chain inline; with `} else ;` behind the chain the first `x++` stays and the chain goes behind
     the next jump, but a codemove in the first iteration can spoil a loop inversion that needs the exit label behind
     the back jump (`goto next` to a step in front of the body keeps it: dqueuer dispatch; trace: popt with -DTRACE, the
     CM lines per iteration).
  11. Two error blocks `fprintf(...); exit(-1);` in a row are merged (xjump/comjump: the second jumps into the tail of the
     first, `exit(-1)` shares the `call exit` of `exit(0)`) only when written as `if {A; exit(-1);} else {...; if (k) {B;
     exit(-1);} else exit(0);}`; a `return;` after `exit(-1)` in the other error blocks keeps them separate (dqueuer main).
  13. comjump keeps the EARLIER of two equal tails (the later copy becomes a jump into it), so a `return (1);` written in
     several places stays at the first one, in front of the loop, and the other blocks move around it. To get the copy at the
     END of the function (the original has `ldk r2,#1` falling into the epilogue, the other returns jump to it), write the
     early ones as `goto yes;` and put `yes: return (1);` behind the last `return (0);`: the return of 0 then moves up
     behind the call that jumps to it (codemove, D20: a block of one instruction that runs into the exit stays only when
     it has no jump of its own) and the dispatch of a switch inside the loop stays in front of the case bodies. Its only
     witness, lint1 chkstr, is gone: with the popt without OLD_D20 (ccv1p) the plain returns of System III fit
     (2026-12-08); check the popt of the version before using this form.
  14. A statement behind a switch that the breaks of the cases share (`found = 1;` of man manual) is the target codemove
     takes to the FIRST break: the block with it, the increment and the jump back of a loop move there, and the jumps
     xjump leaves dead behind the merged increment invert the loop. The statement written in each case (behind the
     -w printfs, behind `if (!nocat) showcat(tmp);` of the default, behind case 0) keeps the loop with its test on top
     (man manual, 2026-12-08). Method when no form is found: every block order of the raw `cc -S` output through the
     shipped popt (a script; the orders that come out exact show what the input must have), then source forms by
     script; a popt with a print at the loop inversion (z21.c, behind `n = 24` the CJP found) shows which jump turns it.
Tools: popt built with `-DTRACE` (the CM trace: `tend 1xxxx`; poptrace.sh went away in increment 210). For ccv1: build popt of v1 with `-DTRACE -DOLD_D20
  -DOLD_D52` in a copy of src/common/cmd/cc/popt/build/nonsegv1 (CFLAGS as in src/common/cmd/cc/popt/Makefile, a `head` link for
  `-I../../../../../head/oldv7`), run it on the raw `ccv1 -S` (without -O) of the function cut out from `_f::` to `/* _f */`.
  A `-I` of the old cc must be RELATIVE to the working directory (the guest does not see host paths: an absolute path
  silently takes the stdio.h of the WEGA root, scan.c then differs everywhere).
  ZEUS 3.21 (codgen, 2026-12-22): codemove moves a block only up to a jump: an explicit `return;` as the last statement of a
     void function lets the block of `done:` go behind the dispatch (reclaim). A small block (`k = 1; jp`) far in front
     of its test: the same call written in several arms, merged by popt, then loop inversion (regargs: nested ifs, each
     with its own `cls = rclass(...)`, in place of one call with `?:`).
  7. A block and the head of a switch lie together in front of the code behind the switch, its dispatch far in front of them (codgen argscan,
     ZEUS 3.21): not found by hand or by 5000 C forms. Search at the input of popt, not in C: take the code codgen wrote for a near form,
     cut it into blocks, arrange them at random (order, goto against copy, jump inside against outside), run the host popt and compare the
     order of the instructions: 600 forms a second against 20 to 40 through the whole compiler, three hits in 25000; then write the hit in C.
  15. An exit block (`done: switch (tok) ...`) that popt carries to an arm behind it: the jump of that arm goes back to the block and the
     label behind the jump is the target of a conditional jump within 24 nodes of the block, so codemove inverts it as a loop. The arm
     must not end in the jump to the exit: `goto number;` to one common tail (`number: tok = 0x56; goto done;`) that stands in front
     of the block (cas yylex of ZEUS 3.21, 2026-12-23). How it was found: the original's own code given to popt again as .s (does it
     stay as it is?), then the jumps of the original listed with target and the label behind each: the arm that does not jump to
     the exit itself. 80 other forms of the exit block and of the tests had no effect.
Examples (33, generated): adb doprnt, adb runpcs, cas yylex, cas igetexpr, chkout nextcmd, chmog change, codgen
  rsfreeall, codgen clocal, codgen reclaim, codgen regargs, codgen argscan, csh Dword, dd match, dqueuer main, dqueuer
  dispatch, error substitute, gopt clropt, ld ensure_buf, ld load1, man manual, objsu longsym, od putn, prs printflags,
  quot main, scodgen regargs, scodgen argscan, sh copy, spellprog vowel, ttyconfig lookup, upkeep change, vls command,
  whois modify, zmprint phelp

### S-LOOP-LAYOUT  the loop tests at the bottom (or at the top)
Keywords: loop, while, for, do, test at the bottom, test on top, loop inversion, inverted, goto skeleton, body, test, dead jump, xjump, break target,
  continue, back jump, D7, D49, D50, for (;;), while (c) continue, goto done, break label, rotated, without -O
Seen: `jr test; body; test: ...; jr cc,body` against `jr ncc,end; body; jr top`.
Cause: the loop layout of the compiler and the loop inversion of popt (`OLDCC.md`, D7, D49, D50).
Remedy:
  1. A goto skeleton: `goto test; body: ...; test: if (c) goto body;` (str chktype: the original keeps `jpr eq,out; jpr
     body` at the bottom, no popt makes that of a while). Try the plain while/for first: the skeletons of ld (ccv1) and
     sld (shipped scc) were plain loops all the time (2026-12-08).
  2. `while ((p = p->back) && c) continue;`: `continue;` as the empty body keeps the back jump, `;` does not (popt xjump, backjmp: the loop of c2 but for this word; see 5).
     Try it before any skeleton with goto or break. The same block written twice for `goto` into the one copy: popt merges them and places
     the rest as the original (csh donice, execute; ls _doprnt). The step in each arm, `if (c) { ...; i++; } else i++;`, does the same for a step (csh main).
  3. `for (;;)` with the break on top is turned by the compiler; a `top:` label with `goto end` keeps the order.
  4. for against while: another target for continue (rsmerge).
  5. `for (; c; )` against `while (c)` (the entry jump, the test behind the body; codgen mainp2); `while (c) continue;`
     against `while (c) ;` (two jumps in front of the label); `i = 0; goto t; n: i++; t: if (...) goto n;` (libcisam
     itpress).
  6. `for (p = list; ; p = p->next) { if (p == 0) goto done; ... } done:`: the break label is named by no jump (cas
     jpr).
  7. A loop that goes back behind a statement: that statement stands in front of the loop head (adb command); `for
     (;;)` with the end test as its first statement and a copy in each arm (doscopy dosout); `for (;;) { while (c) {...}
     if (!flag) break; ... }` for a goto skeleton (sld main).
  8. With -O the loops with the test at the head (while, for, goto) are turned; without -O the head stays on top.
  9. An error path that sets the loop variable and jumps into the store of the step (`subl rr2,rr2; jr` to the `ldl
     off,rr2` of `off = p->next`), then through the test: `while (off) { ...; if (bad) { ...; off = 0; continue; } ...;
     off = p->next; }`, not `for (; off; off = p->next)` with `off = 0; break;` (popt merges the two stores; dqueuer
     dispatch).
  10. The step in front of the body: `if (skip) { next: off = p->next; continue; }` at the top of the body, the step at
     the loop end merges into it; a block that ends with `goto next` jumps there without a copy of its own (`off =
     p->next; continue;` there takes rr4, no merge). Found by script over about 120 forms (dqueuer dispatch).
  11. A loop entered at its end (`goto start; do { ... start: i = 0; } while (c);`, cc: "loop not entered at top"),
     with `return;` behind the loop: no jump stands in front of the loop head, so popt inverts the loop where the
     block of the loop end lands instead of moving the loop head (codemove); the explicit return gives that block an
     end jump, so it moves behind the first jumps of the switch (upkeep change).
  12. No form of the file turns it: the neighbour compiler for that one file (error errorsubr.c by ccv1l: substitute's
     `while (*cp)` keeps its test at the top, every other function of the file is the same by ccv1 and ccv1l; as auxf
     of the SCCS block by ccv1l).
  13. A loop inside the arms of an if turns (or not) by which arm it is in: `if (strncmp(...) == 0) { found } skip loop` keeps the test of the
     skip loop on top, `if (strncmp(...) != 0) { skip loop } else { found }` turns it and carries it in front of the found part (libacu
     agetflag, agetnum, agetchar, agetstr; 126 forms by script).
  14. A search loop with two ends: `while (c1) { if (c2) {...; goto done;} step; } ...` puts the code behind the whole loop first, `for (;;) { if (!c1)
     { ...; break; } if (c2) { ...; break; } step; }` leaves both ends behind it (libacu getconfig; 72 forms).
  15. Reading characters (`getchar` in line, so a block of its own): `ch = getchar(); while (c(ch)) ch = getchar();`, `while (c(ch = getchar())) ;`, `do ch = getchar(); while
     (c(ch));` and the comma form give four orders of the blocks; the end of a counted read loop as a `break` in the body (`for (i = 1; i < N; i++) { if ((ch = getchar()) == '\n')
     break; ... }`) against the test in the for; the `return(1)` of the arms left to the one behind the if (tar checkw of ZEUS 3.21; 72 forms by script, a score of the masked instructions).
  16. A loop with `continue` in the middle: `if (found) continue; rest` lets popt turn the loops around it, `if (!found) { rest }` leaves the
     test of the outer and of the inner loop on top and the step behind the body (restor doit; 108 forms by script).
  17. The code behind a loop stands directly behind its test, in front of the body, and the `break`s of the body jump back to it: it is written
     inside the loop, `for (;;) { if (end) { done: ...; break; } ...; if (bad) goto done; ... }`. No while, for, do or else form gives it, nor the
     same block at the end of the body behind a `continue` (volcopy fcopy). How it was found: the blocks of the raw code permuted at the input of
     popt until the layout of the original came out; that showed which jump popt must not fold.
Examples (26, generated): cas putrow, cas pstcmp, cas stlook, cas stabout, cas nlwrite, chkout keyword, codgen mainp2,
  cparse optim, dd match, dqueuer main, dqueuer dispatch, gopt chkcalls, libacu getconfig, libacu agetchar, libacu
  agetflag, libacu agetnum, libacu agetstr, man manual, quot main, restorzeus doit, scparse optim, str chktype, tarzeus
  checkw, upkeep change, volcopy fcopy, zmprint phelp

### S-SWITCH  the switch is dispatched or laid out otherwise
Keywords: switch, case, default, jump table, table, cpir, compares, dispatch, case order, case values, empty case,
  holes, range check, constant switch, fall through, D6, D29, default first, bodies in front of the dispatch, dense,
  6 labels, merged case, swcmp
Seen: a jump table where the original compares one by one (or cpir), the bodies in another order, an extra range check.
Cause: the switch forms of codgen (`OLDCC.md`, D6, D29).
Remedy:
  1. The real case values (`switch (ep[4])` with 0x20.. instead of `switch (ep[4] - 0x20)`); case order is code order.
  2. Explicit empty cases for the holes of a table, default only for values out of range (nxwork).
  3. Cases jumping by goto to bodies behind the switch (sld endload, argscan); a case falls through (opact).
  4. The case order of the source decides the code (cparse clocal, usesreg; popt dest: 30 orders measured; codgen
     tshape); default first (codgen expand) or `default: error(...); break;` first (cas exprtype).
  5. Cases that fall through give the jump table where separate arms make popt move a block: `case 10: w12 = swap(w12);
     case 9: case 11: flag++; break;` (ld load2td).
  6. The bodies in front of the dispatch, reached by `goto sw` (cparse argregs, odd form); the switch head behind the
     bodies (codgen mapregs).
  7. The shipped cc: a switch of 6 or more labels in a dense range gets a jump table, fewer or sparse ones a `cpir`
     search; with three case constants `cpir` and a jump table, the tests ascending, the bodies in source order (sld). A
     case body equal to an earlier one is merged by popt: the later copy stays for `if` arms with a shared then block,
     the earlier one for `goto` targets.
  8. The case labels of a switch with a jump table are read from the table (`tools/swcmp.py` compares the switches of
     two programs); the table of a switch follows the switch in the data.
  9. A dead `cp r2,#1; jr END` in front of the exit comes from `switch (mode) { case 0: ...; break; case 1: break; }`
     in place of `if (mode == 0) {...}`: the case 1 jump is turned into a plain jump, the compare stays (dqueuer summary).
Examples (56, generated): adb frsize, adb exform, adb doprnt, adb runpcs, cas igetaddr, cas iputline, cas putins, cas
  putrow, cas yylex, cas symreloc, cas exprtype, cas evalint, cas exprreloc, cas p2tag, cas genlop, cas seekout, cas
  igetexpr, cas sgetnode, chkin apply, chkout apply, clist main, cparse opact, cparse argregs, csh Dword, csh search,
  dqueuer summary, gopt main, gopt operand, gopt map, gopt propnd, gopt writeil, gopt mktree, gopt mkleaf, gopt wrtree,
  gopt treeeq, gopt setposition, gopt almap, gopt initopts, gopt setsym, gopt bitpos, gopt vnumber, gopt chkfamindvar,
  more xprintf, nm main, popt dest, ps main, scparse opact, scparse argregs, sld endload, sld ins_block, spopt dest,
  spopt movedat, uusend main, uusend makedir, whois gmatch, zmprint main

### S-IF-LAYOUT  the arms of an if/else stand in another order
Keywords: if, else, then part, else part, arm, block order, else if, chain, return, nested, condition, negated, D15,
  ELIF, written out, bad:, error branch
Seen: the then and the else part swapped in the code, or a block in front of a test.
Cause: the block layout of if/else (`OLDCC.md`, D15) and what popt does with it.
Remedy:
  1. The arm order: the short case last (oreg2), the error first or last; `if (A) { both: ... } else if (B) goto both;`
     (oalloc).
  2. else chain against returns (sucomp); if/else if/else against goto (regargs, allocreg).
  3. An ELIF of its own so that popt merges its tail (adb runpcs).
  4. The case written out in place of an inner test: `IF a THEN .. ELIF b THEN .. ELSE .. FI` (adb runpcs: comjump
     merges the tails); `if (A) { zapleft: ... } if (B) goto zapleft;` (optim); `bad:` inside the error branch (libcisam
     btdelitem).
  5. The same skip block after several conditions of a loop (`d = d->next; close(fd); continue;`): the original keeps the
     first copy, one `if (A) {skip} else if (B) {skip} else if (C) {skip}` chain gives that; `A || B || C` or a goto lay it out
     elsewhere (dqueuer sched); also chmog change: `if (A && chmod()) perror; else if (chown()) perror; else continue;`.
  6. ZEUS 3.21 (cparse, 2026-12-22): only the target of a jump differs: an inner if without its else (putsym: `if( i >= 0 ){ .. }`,
     the variable stays undefined otherwise); `return( c ? EOF : count )` against if and two returns (doprnt); two ifs that
     exclude each other in the other order (nidcl: STATIC in front of EXTDEF); `if( A ) k = x; else k = y;` for `?:` (newsect).
  7. A block of a loop far behind it, between the arms of a later if (smdopen of the ZEUS kernel): in the source it stands
     behind a `return;` there and is reached by goto from the loop; inside the loop popt cannot make this layout.
  8. `jp` to a common tail stands where a body should be, with other blocks moved in behind it (icpcmd of the ZEUS kernel): the source had the
     tail written out each time (`icpnq(...); rvi(s); return(2);` three times), popt joined them; a goto in the source does not give this.
Examples (22, generated): adb stfind, adb runpcs, adb findsym, cas defsym, cas rangechk, chmog change, cparse newsect,
  cparse nidcl, cparse putsym, dqueuer sched, gopt map, gopt aliasm, gopt prmat, gopt checkops, gopt initaffect, gopt
  vnumber, gopt buildgraph, scparse newsect, scparse nidcl, scparse putsym, sh assign, sld ins_block

### S-TAIL  a common tail is shared (or kept twice)
Keywords: tail merging, common tail, shared tail, merged, copy, which copy stays, comjump, xjump, rmove, D11,
  return (p), goto ret, cross-jump, return (-1)
Seen: one copy of a tail where ours has two, or the other copy stays.
Cause: tail merging of popt: which copy stays depends on iterate, comjump, rmove (`OLDCC.md`, D11, D20).
Remedy: the number of jumps behind a statement decides (sucomp); `m->reg = n->reg = x` merges behind the first load
  (newnode); the combinations by script.
  Also: `p = l; return (p);` and `p = f(..); return (p);` in the arms cross-jump to the common return (cparse clocal);
  `goto ret` into the last case without a default (codgen rsfreeall); `for (;;)` with a copy in each arm: comjump keeps
  the earlier copy (doscopy dosout).
  An arm that jumps to the end without loading the value (`cpl rr2,#-1; jr eq,END`): `if ((p = f()) == -1) return (p);`, not
  `return (-1);`, which jumps to the load of another -1 (crash kseek, 2026-12-24).
Examples (9, generated): adb runpcs, cas stenter, dqueuer dispatch, gopt operand, gopt bsize, gopt settmptable, gopt
  vnumber, look main, man main

### S-CALL-MERGED  one call in the original, two (or more) in the source
Keywords: merged call, one call site, two calls, tail merging, comjump, ld r3,r2, ld r2,r3, copy and back, value stored twice, temporary
  of ?:, conditional expression, argument in two arms, frame word, block far in front of its test, loop inversion, ZEUS 3.21, jump over an if, no match
Seen: one call whose argument register is loaded in two arms (`ldk r7,#7; jr; ld r7,4(r14); call`), and something odd around it: the
  value goes into a frame temporary and a variable with a copy in between (`ld 4(r15),r2; ld r3,r2; ld 2(r15),r2; ld r2,r3`), or a
  small block (`ld k,#1; jr`) stands far in front of its test.
Cause: the source calls the function in each arm; popt merges the equal tails (comjump), and what it does with the rest of the arms
  (loop inversion, reloads made copies) shows.
Remedy:
  1. `t = c ? f(a) : f(b); return t;` against `t = f(c ? a : b)`: the value of the `?:` has a temporary behind the locals, loaded again
     for the store and for the return (codgen, cparse argsize; one local, the frame is not larger; 2026-12-22).
  2. Nested ifs with the call in every arm against one call with `?:` in the argument (codgen regargs, three calls of rclass).
  3. The way to it: many small forms compiled by the compiler of the original in one file and searched for the instructions
     (random bodies, 24000 in 76 s: argsize), then the shortest hit read.
  4. An arm that jumps to the call of a LATER statement than expected (crash `ds`: "no match" jumps to the second printf, over its `if`):
     the later statement stands inside the else, not behind the if (crash main, 2026-12-24).
  5. `ld 2E(r15),r2; ld r3,r2; ld 1A(r15),r2; ld r7,r3` with no jump between store and call: `v = c ? f(a) : -1; g(v);`; with
     `g(v = c ? f(a) : -1)` one copy is missing (crash main).
Examples (5, generated): codgen argsize, codgen regargs, crash main, scodgen regargs, scodgen argsize

### S-JUMP-FORM  jp against jr, call against calr
Keywords: jp, jr, call, calr, calr target, wrong function called, masked, long jump, short jump, old cas, module, file, another file, reach, D17, module boundary,
  defined in the same file, jr against jp, scc, jump to the next instruction, return twice, jr eq next
Seen: `jp` where ours has `jr`, `call` where `calr` would reach.
Cause: the old cas (`/lib/old/cas`, D17) decides the long forms; `calr` reaches only a function of the same assembly file.
Remedy: the cas of the version (v0, v0a, v0p, vc: the old one); a backward `call` in reach means another file: split the
  module (sputc, typeof).
  The other way round: a `calr` across what looked like a module boundary means the boundary lies elsewhere (cas makes
  calr only for a label of the same assembly, `jpr.c`; cas takes one source file, and two `static sccsid` cannot share
  one C file): move the functions between the files. Functions without data (no strings, no statics) can sit on either
  side of the sccsid of the next module (dqueuer: seqno, getlkpid, signalq belong to icom.c, found by delreq's calr).
  Also: scc: whether a variable is defined in the same file changes a `jr` into a `jp` in some places (sld, `ext.c`);
  the file that defines a variable can be found by this.
  Also: the default arm of a switch ends in a jump to the next instruction and each arm loads the value of the return: a second
  `return(ret);` behind the first (libdm read, write by v1; ZEUS 3.21, 2026-12-23).
  Also: the target of a `calr` is a number, not a symbol: a comparison that masks jump targets calls two objects equal although one calls another
  function (bio bdwrite of the ZEUS kernel: bwrite, not bawrite, 2026-12-25). `cmp` shows it: a byte or two behind a `df`/`d0`.
Examples (10, generated): bc xbundle, cparse sputc, dqueuer delreq, gopt itfind, libdm read, libdm write, login typeof,
  popt rmove, scparse sputc, spopt rmove

<a id="data"></a>
## Data

### S-DATA-STRINGS  the strings (or the initialized data) lie in another order
Keywords: strings, string literals, string pool, data order, data, order of the strings, duplicate, merged, usage[],
  initialized array, sccsid, padding, D12, statement order, SCCS string, module of a function, pointer initialiser,
  yacc, end of the module, token numbers, %token, %union, YYSTYPE, yypv
Seen: the data of a module in another order; one string where we have two; a string at the start of the data; the yacc
  tables and a table of token values differ in a few bytes.
Cause: the compiler emits the literals of a file in source order and does not merge equal ones (`OLDCC.md`, D12;
  `KNOWLEDGE.md`, sld strings).
Remedy:
  1. The statement order of the source (the k-th literal of a function is its k-th string address).
  2. An initialized global array instead of a literal (`usage[]`, `ddname[] = "dd"`), used by name.
  3. One literal where the original has one (error called from one place).
  4. Reordering the statements to the order of the strings improves the code too (sld scan_m_opt 145 to 49 lines,
     scan_options, load2td); a function belongs to the file whose strings it uses, the SCCS strings start the data of
     each file in link order (`compare/sld/module_map.py`).
  5. The initialized variables of a file come first, in the order of their definition, then the strings of the
     functions; a pointer initialized with a string is followed by its string, an array of pointers by its strings;
     `static char nullstr[]` declared behind the function that uses it (doprnt).
  6. The shipped scc puts the strings of a function in front of the data that follow, the old one at the end of the
     module (cas parser.c, yacc output).
  7. Strings made by xstr (ex; keywords: xstr, mkstr, strings file, end of a string): the data equal, but a reference goes to the same text
     at the end of another, later string: the sources went through xstr again with the file `strings` already full (it finds the newest
     string with that end first). The reference that goes to a middle string says what the file held at that time. Texts no source uses
     are debugging code of a former build: the file is never emptied. They are kept in a file of their own that only xstr reads
     (exdebug.c, exdebug2.c of ex, 2026-12-23).
  7. The same literal several times in one module, each in a function of its own with the same body: the original has
     copies of a function (yacc: "\n fatal error: " four times: error() of System III split by the type of the
     argument, pointer, int, char, two ints, because a pointer is 32 bits in the segmented model); the callers choose
     the copy by their argument (count the calls of each copy against the source).
  8. yacc: the token numbers follow the order of the `%token` lines (read them from a table of token values, as expr's
     `op[]`); a token with a type (`%token <s> A_STRING`) on a line of its own moves to the end. `yyval = yypv[1]` of
     yyparse as `lda; ld @` (a copy of a struct) instead of one `ld`: YYSTYPE is a `%union` (expr).
  ZEUS 3.21 (2026-12-22): the SCCS string of a libc member linked into a binary of ZEUS is Zilog's (`- Zilog Inc`) where
  WEGA's binaries have `- 87wega3.2` (the WEGA developers rewrote them; malloc 3.3 of the libc of 09/83, old/lib/libc
  malloc.c); the strings of ZEUS's own sources have the form `@(#)NAME\t1.2  8/27/84 - Zilog Inc` (cpp, popt; cparse and
  codgen 8/28/84).
Examples (12, generated): SEND getch, chkin main, chkwhat main, cparse getword, dd chkres, dqueuer summary, ex commands,
  expr yyparse, gopt setsym, scparse getword, xq main, yacc error

### S-DATA-BSS  the globals lie at other addresses
Keywords: bss, globals, common, .comm, order of the globals, first mention, link order, declaration order, static,
  address distance, array size, initialised, = 0 is data, forward extern, last segment, 8 characters, symbol order,
  PLZ order, hash order, slot, -H, PLZ variable, old cas, v0, v0p, increasing runs, hole, callout, coremap, header common, setret, ret_buf, sjbuf
Seen: the variables of the bss in another order; an array size off.
Cause: commons are allocated in the order of first mention in link order (`KNOWLEDGE.md`, sld layout).
First look whether the original has its symbols (`file`, or `nm`: a program of ZEUS that was not stripped): names, order and the module names
  are then given; the whole file is compared, the symbol table too (volcopy: scrt0.o from its PLZ source, one global declared between two functions).
Remedy: the declarations in the order of the bss of the original (dcheck, sum, mkstr); array sizes are address distances;
  a static with an initialiser goes to the data, not the bss (chkin header, more initterm).
  A static without a value: in the data (zeros) by ccvw, ccvl and WEGA's cc, in the bss by ccvz and ZEUS's cc: the size of data and
  bss, off by the same number, names the compiler (cc of ZEUS 3.21: 148 bytes, 2026-12-22).
  Same size, only addresses of the bss differ: link ours once without strip, take its variables (`nm -n`) and pair the addresses of the
  two listings (`diff` of `sdis.py`): that is the order of the original at once (ranlib, atrun, file of ZEUS 3.21, 2026-12-23).
  The original is not stripped (magic E7xx with a symbol size in the header, bytes 12 and 13): read its table first (`nm -n` of a copy): a
  function or variable that is not in it is static. The table itself: `ld -X` and no strip in the install; the names of the objects are in it
  (link `crt0.o`, not `crt0-NAME.o`); an order of `__callex, _exit, _environ, _main` is kind `old` in crt0.list; a name too early in it
  is a tentative `char x[];` where the original has `extern` (backend.c of ZEUS 3.21, 2026-12-23).
  The pairs of numbers can also be counted without a listing, from the two binaries word by word; a number that is the same in both by
  chance gives a wrong vote: the sizes must fill the bss without an overlap or a gap (ex, 280 variables, 2026-12-23).
  Data short by 2 bytes between two known tables: the members of the libc with data between them in the link (`nm -n`); another version
  of one has that size (sleep with a jump buffer of 10 words in place of 9: ex of ZEUS 3.21, 2026-12-23).
  Also: Initialised globals (also with 0) are data, uninitialised ones bss: a `= 1` adds a data word and moves the bss
  (tar disks); a forward `extern char buf[];` in front of a pointer initialiser keeps buf last; the order of the `.comm`
  lines of a module matters (cc: `_rc` before `__pfile`; doprnt: `_pfile` declared between `_align` and `_doprnt`).
  Also: the data of the original smaller by a round number (gopt 2048 bytes with the padding, 2000 without; 2026-12-22): the size
  of a table in a header that several programs share was changed for one of them (`MAXASCII` in cc/mip/rdr.h, 6500 in ZEUS's
  codgen, 4500 in ZEUS's gopt). Compare the sizes of the objects with those of the last good build.
  Also: sld fills the commons from the last segment of the chain on (segment 2 first, then segment 1); two names equal
  in the first 8 characters are one symbol (`compare/sld/check_names.py`); two bytes used apart can be one 2-byte
  variable.
  Measured 2026-11-29 (dcheck, cpp): cparse (ccv0 too) writes a `.comm` at each declaration, cas (old and shipped) keeps that
  order in the symbol table of the object (`nm -p`), and ld allocates the commons in the order of its symbol table (the
  shipped ld; V7 ld.c and Plexus ld.z8000.c do the same by their source). The odd orders of the originals (dcheck, the
  57 commons of cpp) follow none of: the declaration order of any historical source (24 dcheck.c, every cpp.c of the
  unix-history-archive, Plexus, System III), the first use in our byte-identical code, the hash order of cparse (sum of
  the characters), of cas (subr.c hash, 1000 and 503) or of ld (V7 and WEGA, every table size), cpy.o in front of cpp.o.
  The rule is the assembler: the PLZ assembler /bin/as writes the symbols in the slot order of its hash table, and so did
  the assembler of many programs of v0 and v0p: the old cas `-H` (`PLZ` of the Makefiles; OLDCC.md D17).
  Remedy for those: the historical declaration order and `$(PLZ)` in the rule (dcheck, cpp, pwd, tail, file, find, mkstr,
  whereis, bc, chmod, clri, sum, cron); `host/recon/asorder.py FILE.s NAMES` tells the order a source gives. A program whose
  bss is not the PLZ order in any layout (more increasing runs of slots than modules: ranlib, chkout, clist, cparse,
  codgen, popt) keeps the declarations in the order of the original, without `-H`.
  Also: every variable of the commons segment (segmented: segment 2) 4 bytes lower than in the original, the rest equal:
  the original has the common `_environ` (4 bytes, `/lib/scrt0.o`) first there, where the start-up code stores the
  environment (`ldl <<2>>%0000,rr2`); the scrt0 template has `.comm 4,_environ` since 2026-12-05 (yacc; sld had it as
  `spare0`, ps and pstat stay identical). A segment whose data+bss end is not a multiple of 256 where the original's is
  (yacc segment 1: 0xD0A6 against 0xD100): an older sld pads the segment that a bss block (the commons) does not fit
  behind; sldo (src/common/cmd/sld, make old) has it as OLD_SLDP, yacc is linked by it (2026-12-09).
  ZEUS 3.21 (cpp, 2026-12-22): a shift that starts at one variable (`addresses new -> orig` of bincmp) comes from an array
  in front of it that changed its size: cpp `buffer[8+BUFSIZ+BUFSIZ+8]` became 64 (the significant characters); the same
  number then stands in the code too (`(p2-p1)>8`, `buffer+8`), which bincmp masks: read the small constant pairs of
  `addresses` (`0008 -> 0040`). yacc's own order yylval, yyval, yyv (WEGA's Makefile of cpp had moved yylval behind yyv by
  sed; ZEUS keeps yacc's order).
  A hole in the commons where no variable of the program lies: a header that defines a table (`struct callo callout[NCALL];`, `map.h`,
  `utsname.h`), unused by the program; its size tells the constant of the header of that day (crash: 600 bytes = NCALL 20, 2 maps of 50;
  the header of 3.21 has 100). The order of the commons is that of their first mention in the objects, for those of one module the order
  of the definitions: with this order the names need not be known (crash, 2026-12-24).
  The commons lie 14 bytes too low: a buffer of setret as `int x[3]` (the jmp_buf of System III) against `ret_buf` (10 words; nroff
  n1.c of ZEUS 3.21, 2026-12-24).
  A data file that a program writes from its own memory (nroff, troff `-k`: cmp.n.d.m, cmp.t.d.m) holds addresses of its functions and the date: made by our
  byte-identical program with the clock of the original (`Z8K_MACHINE`, `time`; the year, month and day stand in the file) it is identical; when addresses
  still differ, the original file is of another build of the program. A shipped build must write its own file: with that of the original it ends with a
  memory fault or never (mm, 2026-12-24).
Examples (23, generated): adb printtrace, atrun main, chkin header, clist main, crash prcallout, crash init, dcheck
  main, file type, gopt readmems, lp main, lp_ban main, lp_nf main, more initterm, newgrp done, pcat getdict, ranlib
  main, script main, split main, sum main, talk main, text main, text_nf main, unpack getdict

<a id="library-and-link"></a>
## Library and link

### S-LIB-MEMBER  a libc function differs, or the library code is at other addresses
Keywords: libc, library, member, libc-vN, oldlibc, libc.py, walk, place, printf, doprnt, _doprnt, link order, gap,
  common pulls member, crt0, call target, C name, fegcvt, archive order, entry in the middle, s_codesz, EPU encoding, 41B0, 41B4, 8221, 8241, no __callex, 1981, 1982, games, member sizes, not stripped, symbol table, nm, cc.PID, csystem, entry of a member
Seen: the own code exact, the library part not; a member missing or one too many.
Cause: the libc of the time; ld takes a member for an undefined name,
  not for a common (`KNOWLEDGE.md`, ld).
Remedy: none in the source: the program is linked with the libc of this tree, the end of its own code (`OWN_LIM`) is what counts; the printf/_doprnt of the program's own time (ls, csh,
  adb have their own).
  Also: A call target differs: the C name of the callee (`fegcvt` against `_fegcvt`, adb doprnt).
  Also: The member sizes of the library fill the address gaps of the original exactly (`compare/sld/libc_names.txt`);
  ld takes members in archive order, so a real library (`old/lib/oldlibc`) also gives the original order of the members.
  Also (segmented, oldslibc): a member of a library cut from another program can carry its neighbours: malloc 0_2
  (from cas) has calloc and cfree in front, so a program without calloc gets 108 bytes too many; the original's own
  version is cut with `host/recon/libc.py cut -s` (verify: 0 differing words) and its data addresses become D labels
  with the data block of the member (malloc 0_4 from yacc, 2026-12-05). A program longer than the original by a whole
  member: look for that member in the original first (it may be missing there, the code segment padded with zeros to 256).
  Also: one member of the library compiled without -O (longer code, a jump to the next instruction) while the rest has it:
  doprnt of slibc-v15 (cparse, scparse of ZEUS 3.21, 2026-12-22; old/lib/oldslibc/doprnt/0_4.c by sccvl).
  Also: an original that is not stripped: compare the symbols first (`nm -n`: the addresses name the member with another length, `nm -p`: the
  order). A longer symbol table: `ld -X`, as cc gives it. The file symbols are the names of the objects (cc.PID.o, crt0.o: copy them to these names
  for ld). The externs of crt0 in another order: the kind `old` of crt0.list. A member at the same address in another place: its place in the
  old library (clear of ZEUS 3.21: ctype_ in libc-v4; only an unstripped program shows a member without code).
  Also: the floating point output: codgen writes `.extern __fltuse` for a module that uses floats, so the real fltioc
  must stand in front of the members that reference the dummy (units: fltioc 0_4 first in libc-v3).
  No difference in the instructions, but one word of a call differs: another entry of the same member (crash: `csystem`, 16 bytes behind
  `system`); compare the bytes when the listing says 0 differences (2026-12-24).
  An unstripped program of 1982 (learn's tee, count, fetch; zmenu): `ld -X`, crt0 kind `old`, the names cut to 8 letters by `symcut`
  (src/common/cmd/zmenu), the globals in the order of `-:a-H` (2026-12-24).
  The gaps of `libc.py walk` in a program without a date in its start-up: look at the members of ../libc too (`+/NAME.o` in the lists; the walk of a program of
  ZEUS found only the cut ones): craps of 07/82 had no gap in the end, libc-v1 took it as it is. 05/82 and before: no __callex (crt0 kind `zilog`), brk behind
  read (libc-v24). 08/81 (wump, arithmetic): the entry in the header lies in the middle, the start-up is a member of the library (libc-v25, crt0 0_1);
  the word s_codesz of the header is 739; EPU operations between registers end in 4 (`%8E04,%41B4`, not `%41B0`), the conversion to
  a long is `%8F00,%8221`, which rounds, not `%8241` (another assembler; a sed on the .s file, src/common/cmd/games/Makefile) (2026-12-24).
Examples (19, generated): acctcms _fltuse, acctdusg fgets, acctmerg _fltuse, acctprc1 _fltuse, acctprc2 _fltuse, adb
  printf, adb doprnt, adb acnvt, ex printf, ex _align, fwtmp fgets, gopt f4_0000, gopt nullfn, makekey main, mkstr
  f0000, mkstr f0010, mkstr f0018, sh e3, wtmpfix ftell

<a id="the-original-itself"></a>
## The original itself

### S-ODD-FORM  only an odd form gives the bytes
Keywords: odd form, goto, dead code, if (0), unused label, unused variable, forced form, guess, not plain, inc of a pointer's segment word, struct argument, 0(r15) against @r15, ldk r4,#0 jr eq, & 0, flag 0, B_WRITE
Seen: no plain form fits; the bytes need a goto, a dead statement, an unused label or variable.
Seen also: texts in the data that no code uses, at the place of a function: `while (0) { printf(...); }` leaves the strings and no code (volcopy tapeck).
Remedy: plain forms first; an odd form that fits is recorded as such in findings.json (and stays possible to replace by a
  plainer form or a switch later). See S-REG-RELOAD, S-POPT-MOVE, S-LOOP-LAYOUT for the forms that recur.
  Before that the whole file without the odd form by every neighbour driver (lp: ccv0, not ccv0p, 2026-12-16); for an unused label in an `if (c) { ... }`
  the early return (`if (c == 0) return;`, LOAD puthex); for a goto into a loop `for (;;)` with the test and the return inside (upkeep change).
  Also (libdm by v1, 2026-12-23): `inc next,#1` on the segment word of a static pointer: `(*(int *)&next)++`; an argument register
  stored by `ld 0(r15),r7`, not `ld @r15,r7`: the parameter is a structure of two characters (swap).
  `ldk r4,#0; jr eq` with no instruction that sets the flags between: `x & 0 ? a : b` (a flag that is defined as 0, B_WRITE); popt
  makes the ldk of `and r4,#0` and loses the flags (issue #668; crash prbufhdr, 2026-12-24).
Examples (62, generated): LOAD cksum, SEND substr, SEND getn, bcheck chkdict, bcheck tstbit, cc main, cc compile, codgen
  zzzcode, codgen argscan, codgen argplace, cparse buildtree, cparse optim, crash init, dfilter main, eqn bshiftb, eqn
  shift2, gopt genquads, gopt mktree, gopt ind, gopt checkops, gopt almap, gopt deledge, gopt insrtlive, gopt setsym,
  gopt tstlbit, gopt clropt, gopt updatelooplist, gopt fillindvar, gopt chklpdefs, ld next_entry, ld index16, ld load2,
  libdm _intty, libdm read, libdm write, libdm swap, passwd main, popt rmove, popt usesreg, ps prcom, ps access, scodgen
  argscan, scparse buildtree, scparse optim, script main, sed fcomp, sed execute, sed dosub, sld endload, sld setupout,
  sld ins_block, sld lay_out, standalone sarestor main, strings main, tarzeus dorep, uimage putsym, uimage readhdr,
  uimage setsects, uimage process, upkeep readc, volcopy tapeck, whois setstr

### S-QUIRK  the original has a bug
Keywords: bug, quirk, kept, sic, typo, uninitialized, dead code, never true, original behaviour, shipped build differs, corpus, interrupt, isdigit, ctype, negative index, VMIN, VTIME, getty, login, memory fault, segmentation violation, null pointer, address 0, copyright, 21f7, unstable, now and then, kernel differs
Seen: the original does something wrong or useless; the right code would differ.
Remedy: rebuild the bug and enter it as an issue; fixed only when the owner says so.
  A corpus case where the shipped build differs while the ZEUS build has the bytes: the original may depend by luck on what lies beside its
  data. ctype.h with a value below -1 (vi: ATTN, -2, in isdigit; issue #633) takes the byte in front of `_ctype`, another one in every link.
  To find it: make the case independent of the time first (`operator: at 'TEXT'`: TEXT may hold control characters themselves, not \ooo), then
  `z8k-emu -t` of the shipped program, the addresses turned into functions (`nm`), from the signal handler on. The shipped build must
  behave as the original: corrected there under `#ifdef SHIPPED`.
  "Memory fault" of the shipped program only, where the original ends well: it goes through a null pointer. At address 0 of the original stands the
  copyright text (`e80b "COPR. ..."`), in the shipped build at once the code of crt0 (`21f7`), another number and so another way (val, an empty queue,
  issue #451). In the trace the wrong pointer has the value 21f7. The program that dies may be one that the tested one starts (admin -h runs val).
  A correction under `#ifdef SHIPPED` that changes nothing: look into the log for `-DSHIPPED` in the line of its compiler (a CFLAGS84 of its own without $(SHIP)).
  A fault that does not show on ZEUS can show on WEGA, since the kernels differ: a read with VMIN 0 and VTIME 0 sleeps in the kernel of ZEUS and
  returns 0 at once in that of WEGA (getty, issue #615). The correction is then `#ifdef WEGA`, not SHIPPED: that one
  is set by `make shipped` only, not by the usual WEGA build. An EXPECT that fails on the original only now and then, or an UNSTABLE original, is
  worth the same look: let the peer of the case wait before it types; when it then fails always, it is the program and not the machine.
Examples (124, generated): acctcom _zregex, adb readsym, adb frsize, adb chgdmap, bc yyinit, bcmp main, bd main, cas
  yyparse, cas sgetnode, chkin doit, chkin newfile, chkwhat main, chkwhat dowhat, codgen regargs, codgen uerror2, codgen
  cerror2, codgen werror2, cparse putsym, cpio chartobin, crash prbufhdr, crash prcallout, crash prinode, crash hextol,
  crash search, crash pseek, csh texec, csh unsetenv, csplit compile, ctags pfnote, ctags yylex, cu main, datem main,
  datem date, daytime main, dumpzeus putitime, error unquote, ex dosub, expr rel, expr compile, ff readdirs, ff
  monikers, ff format, ff error, file plzcom, file english, frec main, frec datablk, frec saveblks, frec make, frec
  pave, gopt main, gopt pr, gopt prtbl, gopt delquad, gopt readsyms, gopt tfree1, gopt cleartrees, gopt clrbit, gopt
  setsymtable, gopt bitpos, gpasswd main, head copyout, kdb main, killall main, learn dounit, libcurses wdelch, libdm
  _intty, libdm symscan, look main, ls lsprintf, m4 doshift, more checkf, nm datasize, nroff nextfile, nroff casenx,
  nroff caseso, nroffv7 dilook, passwd main, plz main, plz doload, plz mv, plz rm, plz salloc, popt dest, ps within, ps
  kvseek, quot main, quot getnmount, restorzeus main, restorzeus checkw, restorzeus setfree, restorzeus indblks, scodgen
  regargs, scparse putsym, script main, sh rplnode, sh execscr, spopt dest, spopt movedat, strings main, talk main,
  tarzeus putfile, tarzeus doxtract, tarzeus backtape, troff nextfile, troff casenx, troff caseso, troffv7 casefp,
  troffv7 dilook, uimage readhdr, uimage setsects, uimage process, uimage args, volcopy main, volcopy copy, volcopy
  fcopy, volcopy piperr, whois cpfile, whois modify, whois field, whois any, whois update, whois unlock, xq parseopt
