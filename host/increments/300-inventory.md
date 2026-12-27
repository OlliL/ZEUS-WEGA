# 300: the inventory (steps 1 and 2, 2026-12-27)

Read from the sources and Makefiles of `508c84669`; nothing was built. The compilers called were counted in a dry run (`make -n -k`) of `make shipinstall`, part by part, in a copy, for both systems; what stands behind an object
that the dry run did not make is not proven by it (parts of the passes and of plz/cg).

## 1 What builds with `old/`

**The shipped build uses nothing of `old/` but for the kernels.** The variables of `make shipped` (SHIPCC) set every old compiler, assembler, linker, library and header to that of the system.

| Part | The shipped build | Reason |
|---|---|---|
| `src/common/lib` | nothing | |
| `src/common/cmd` | nothing | |
| `src/wega/cmd`, `src/zeus/cmd` (with BOOT0, standalone, crash, icp) | nothing | |
| `src/wega/uts` with `src/common/uts/sys` | sccvl, sccvk (also the kernels of the floppies, `uts/conf`) | `shipinstall` calls `make all` there without other variables |
| `src/zeus/uts` | sccvl, sccvk, ccvq, casvx, ldvx, sldvx | the same |

So the kernels have never been built by the compiler of the system. `src/zeus/uts/dev/inline.sed` works on the assembler text the compiler makes: to be looked at with the first kernel.

The normal build uses `old/` everywhere, the reason is always the byte identity: vw as cas, ld, sld, cc in nearly every directory; the old drivers ccvN and sccvN; libc-v1 to v27, slibc-v9 to v16, libPW, libcurses, libtermlib, libscreen,
comobj of their time; the headers `old/head/oldv7`, `oldcptr`, `oldlobyte`. What exists only for it and goes with it:

- the start-up file of every program with its stamp (`src/common/lib/libc/nonseg/crt`: crt0.list, mkcrt0.sh; the shipped build takes `/lib/crt0.o`);
- the archives with the member headers of the originals (`mkar.sh`, `arhdr*.s`, `Library.SC`; the shipped build: `shipar.sh`);
- the cuts of the binaries (`codesz`, `symcut`: games, learn), the assembler text of hangman and wump, the data and bss modules of ex, `$(PLZ)`;
- the target `tape` of `src/common/lib/libc` (slibc-v16: the slibc.a of the original tape);

`#ifdef OLD_*` stands nowhere in `src` any more, only in `old/`: that point of "Done when" holds already.

Outside of `src`, `old/` is used by: `host/tools` (selfbuild.sh, wbin.sh, oldroot.sh, checkall.sh, nativebuild.sh, paths), `host/release` (release.sh, hbin.sh, mkdisk.py, mkzeusdisk.py: `/z/oldroot` on the disks with the sources) and the tools of
`host/recon` that serve the old compilers only (oldcc.sh, matrix*, libc.py, asorder, regslots).

## 2 `#ifdef SHIPPED`

95 places in 70 files. Every one becomes the only text; the two groups differ in what comes later.

**A. A fault of the original is fixed** (the issue is closed with it, ISS-3):

| Place | Issue |
|---|---|
| `plz/asm`: 24 places | #522 to #537, #459 |
| libc `doprnt.c` and `src/common/lib/doprnt.c`; `malloc.c` | #543; #561 |
| cas `optim.c`; cparse `cgram1.y`, `vinit1.c` | #54; #501, #154 |
| gopt `flow2.c`, `lpinv2.c` | #558, #559, #341 |
| awk `b.c`, `lib.c`; bc; error; sccs `val.c` | #591, #440; #552; #592; #451 |
| ex `ex_vget.c`, `ex_vmain.c` (2), `ex_voper.c`; leave (2) | #633; #636 |
| dcheck; mount; setmnt; su; who | #549; #545; #551; #546; #547 |
| zsc `chkin.c`, `chkout.c`; wtmpfix (2) | #510, #548; #540 |
| zmenu, zmprint; uimage `ztoc.1.c` | #565; #455 |
| dump and tar, of WEGA and of ZEUS | #550, #553 |
| dc `dc.h`; env, size, learn `count.c` (end without exit); zeus/frec (2, not set) | none named in the source |

**B. The source goes round the compiler or a library of the system:**

| Place | Cause | Issue |
|---|---|---|
| ex `ex_re.c`; more `regex.c`; eqn, neqn `e.h`, `glob.c` | cc folds the difference of two arrays to 0 | #556 |
| gopt `dom2.c` | scodgen, `a[i] = x ? -1 : y` | #557 |
| acctdusg | cc, `?:` with a long division | #693 |
| sld `ld.c` (2); without SHIPPED `tty.c` of both kernels | scc stops at a structure from a register pointer | #760 |
| roffv7 `t6.c` | cparse never ends (union member and structure tag) | #761 |
| acctmerg | printf with more than five doubles | #539 |
| delta | sprintf returns a count | #538 |
| upkeep (4) | malloc takes the memory behind the break | #541 |
| sh `service.c` | addblok writes to the top of the stack | #567 |
| vls, vnews | getkey of the new libscreen | #767 |
| plz/cg `scgov.c` (4) | with printf of the libc the code does not fit into 64K | none named in the source |
| adventure `main.c` (3) | localtime reads TZ | none named in the source |
| gopt `wrtil2.c` | prints a segment number that depends on the link | #350 |

When 310 mends the compiler (#556, #557, #693, #760, #761), the plain source can come back.

## 3 The corpora

382 corpora. Of 326 the coverage is in `findings.json`: 87.3 % of the instructions of the programs' own code, measured 2026-12-21 and 2026-12-25 on the originals of WEGA 3.1 and ZEUS 3.21, before the update. The others are scripts, or
programs the tool cannot measure; vnews and vls reach 64 % and 70 % of the whole program, lp, lp_ban, lp_nf 46 %, 59 %, 44 %.

**Without a corpus:**

| What | Remark |
|---|---|
| the kernels, their drivers and boot programs, the standalone programs (`/boot`, `/sa.*`, `/usr/stand`) | only MAME |
| `usr/bin/taper` (ZEUS) | needs the tape, which the emulator has since 255 |
| 21 of 180 members of libc.a, 80 of 184 of slibc.a | in no program by `host/LIBC_MEMBERS_ZEUS.md`; members without code (data, errlst, ctype_) are not seen there, so not all of them are gaps. The other libraries were not looked at |
| the compiler on `src/wega`, `src/zeus` and the kernels | the inputs of cchain, scchain and the passes are `src/common/cmd` and `src/common/lib` |

The other programs without a corpus of their name are links (cp, ln, vi, page, lpr, sact, cdc, ...) or run in the corpus of another one (acct, voldump, mfs, plzcg, as, learn).

**Thin** (below 70 % of the own code):

| Program | Reached | Why | Worth it for 3.3 |
|---|---|---|---|
| icpload, icpcntrl | 6 %, 15 % | the ICP board; the emulator has none | no (decided in 255) |
| update | 15 % | ended by SIGKILL, the record was missing | no, the cases run it |
| uulog, uuxqt, uuclean | 53 %, 69 %, 67 % | mostly shared code they never call | uuclean: the message to the owner |
| dosmkdir | 62 % | shared code; 96 % without it | no |
| cmp | 62 % | dead code | no |
| init | 64 % | the record of the first process was missing | measure again |

cchain and scchain (47 %, 49 %) are the driver cc, which has a corpus of its own. Between 70 and 80 % are 31 more; their reasons stand in `findings.json`.
