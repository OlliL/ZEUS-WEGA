# 205 The tool chain of WEGA 3.1 as an old version (vw)

## Status

done 2026-12-22 (step 5 moved to 210). Created 2026-12-22 (owner): before ZEUS's compiler and libraries come into `src/` (210), today's compiler and libc
become versions of `old/`, as the other old compilers and libraries are.

## Goal

The shipped compiler of WEGA 3.1 is an old compiler like v0 ... vz: the version **vw** (drivers `ccvw`, `sccvw`, its passes in
`/lib/vw`), built from `old/cc` without any switch; today's libc is an old libc (`libc-v21.a`, `slibc-v14.a`). Nothing of `old/` takes
a part of the system any more that ZEUS 3.21 changes: when `src/` becomes ZEUS 3.21, every old version builds what it builds today.
A part goes to `old/` only when the one of ZEUS 3.21 is another program, not only other copyright strings (owner 2026-12-22).

## Done when

- `ccvw`, `sccvw` and their passes are built by `old/` (make stage1) and give the bytes of the shipped cc and scc of WEGA 3.1: every
  program of WEGA that the shipped cc built is byte-identical when built with `ccvw` or `sccvw`.
- `libc-v21.a` and `slibc-v14.a` are byte-identical with `/lib/libc.a` and `/lib/slibc.a` of WEGA 3.1, built from sources in `old/`.
- The other versions of `old/` take what they took from the system from vw; the libraries libc-vN.a take their members "of ../libc"
  from the sources of the libc of WEGA 3.1 in `old/`.
- The release of WEGA 3.1 (`make -C host release`) is still 1197 of 1197 and checkall passes.

## Read first

- `old/OLDCC.md` sections 1 and 2 (terms, the versions); `old/cc/README.md`; `old/Makefile`; `old/lib/oldlibc/Makefile` (head).

## Known

- 2026-12-22, measured: `old/cc` with every `OLD_` switch taken out (`unifdef -U...`) is the source of `src/common/cmd/cc` but for the
  include of `../oldcc.h` in `cparse/mfile1` and `codgen/mfile3` (which only sets switches); the Makefiles differ (the version targets).
- The drivers of the old versions (`old/cc/cc.c`) run the passes of the system where a version has none of its own: `/lib/cpp` and
  `/lib/gopt` (all), `/lib/cparse` (vq), `/lib/codgen` (vm, vz), `/lib/popt` (vm, vz, vq, vl), all three (the plain driver), `/bin/cas`
  (all but v0, v0p: `/lib/old/cas`), `/bin/ld`, `/bin/sld`, `/lib/crt0.o` ..., `/lib/libc.a`, `/lib/slibc.a`; cpp reads `/usr/include`.
- What ZEUS 3.21 changes (`host/ZEUSPKG.md`, 2026-12-22): cpp, cparse, scparse, codgen, scodgen, popt, spopt, cc, scc (other code); cas
  (as/ifile.c, main.c, parser.y, ofile.c, getops.c newer), ld (symbols.c 1.9), sld (copyname.c, ld.c, symbols.c newer); libc.a, slibc.a
  (other); 81 headers other, 11 new. The same in ZEUS but for the strings: gopt; byte-identical: crt0.o, scrt0.o. So gopt and the crt0
  files of the system stay those of the old versions.
- `old/lib/oldlibc`: a libc-vN.a is the members of its time (NAME/0_n) and "the other members are those of ../libc", i.e. of the libc
  built from `src/common/lib/libc`.

## Steps

1. [x] vw: the version targets of `old/cc` (driver, cpp, cparse, gopt, codgen, popt; nonsegmented and segmented) without a switch, the
   passes in `/lib/vw` (not gopt: ZEUS changes only its strings); the cas of vw from `old/cas` without `OLD_CAS`; ld and sld of WEGA
   3.1 (`old/sld`, the ld of `src/common/cmd/ld` into `old/`) for vw: ZEUS's cas, ld and sld are newer revisions.
   Done 2026-12-22: `-DOLD_VW` in `old/cc/cc.c` (ccvw, sccvw; cpp and ld looked for relative to the driver as the passes), `vwinstall`
   in the Makefiles of cpp, cparse, codgen, popt, cas, ld, sld, `make vw` at the end of stage2 of `old/Makefile` (the parts are built by
   old compilers with old libraries); `old/ld` copied from `src/common/cmd/ld`. Measured: the ten parts in `tmp/oldroot/lib/vw`,
   stripped, byte-identical with WEGA 3.1; cat, ls, sort, stty, sum with ccvw, sccvw as with cc, scc (stripped; the .s the same);
   `oldcc.sh matrix check` clean. Not yet the release (one proof at the end, step 7). Measured: each
   pass byte-identical with the shipped one; the programs of the shipped cc built with ccvw, sccvw.
2. [-] (taken back 2026-12-22, owner) The other versions on vw: every path of the system in `old/cc/cc.c` (and `oldroot.sh`) to the part of vw; `make -C host oldroot`,
   `host/recon/oldcc.sh matrix check`; every file of `host/COVERAGE.md` built by an old compiler still exact.
   Done 2026-12-22: every old driver runs the cpp, cas (but v0, v0p, vc: /lib/old/cas), ld and sld of /lib/vw; vz, vq, vm, vl the
   shipped passes of /lib/vw; the shipped driver (SHIPDRV) unchanged; oldroot.sh needs nothing. Measured: the 23 drivers of
   tmp/oldroot before and after on cat, sort, sum (-S and linked, stripped): 138 of 138 the same; without lib/vw/codgen ccvm stops
   ("cannot load /bin/../lib/vw/codgen"), without lib/vw/cas ccv1. The files of COVERAGE.md: with the release at the end (step 7).
   Still of the system: the tools that build `old/` itself (the cc, cas, ld, sld, ar of its Makefiles, stage1 builds the old
   compilers with the shipped cc; so it stays, owner 2026-12-22) and gopt, crt0, libc (libc: step 3).
   Taken back the same day (owner): the old drivers need vw before it is built (it is built by old compilers with the old libc),
   which forced a first vw by the system's tools and a second build. The old versions take the parts of the system again (they are
   those of WEGA 3.1 until 210); a version goes to vw only when checkall shows that the system's parts change its output. Only ccvw
   and sccvw take cpp, cas, ld, sld and the libc of /lib/vw.
3. [x] The libc of WEGA 3.1 in `old/`: its sources (today `src/common/lib/libc`) as the base of `old/lib/oldlibc` ("../libc"), built as
   `libc-v21.a`, `slibc-v14.a` with the crt0 files; vw links with them; byte-identical with `/lib/libc.a`, `/lib/slibc.a`.
   Done 2026-12-22: `old/lib/libc` (a copy of the 279 files of `src/common/lib/libc`, the paths of its Makefiles one level less deep),
   built by `make lib` of `old/` first, copied to `lib/libc-v21.a`, `lib/slibc-v14.a` and installed by `make vw` as `lib/vw/libc.a`,
   `slibc.a`; every old driver links with them; the 78 Makefiles and scripts of `old/` that named `src/common/lib/libc` (the members of
   oldlibc and oldslibc, mklib.sh, the crt0 list) name `old/lib/libc`. Measured: libc-v21.a and slibc-v14.a byte-identical with WEGA
   3.1; the 24 libc-vN.a and slibc-vN.a against those built before: the same members and contents (only the dates of the archive
   headers); cat, ls, stty, sum with ccvw, sccvw as with cc, scc. With step 6: oldslibc took its members from the system's
   /lib/slibc.a (`ar x`), now from slibc-v14.a.
4. [x] The headers: what the old versions read from `/usr/include` (cpp of vw, the -I of the Makefiles), the headers of WEGA 3.1 in
   `old/head` where ZEUS changes them (81 of the headers differ, `host/ZEUSPKG.md`).
   Done 2026-12-22 (owner: only those that change in content): of the 81, 62 differ only in comments (the text after cpp the same),
   19 in content: curses.h, segio.h, sgtty.h, signal.h, ssignal.h, stdio.h (_NFILE 20 / 40), termio.h, sys/buf.h, conf.h, file.h,
   ioctl.h, mmu.h, param.h, proc.h, state.h, sysparm.h, systm.h, tty.h, user.h. They are in `old/head/wega31` (as WEGA 3.1); the libc of
   `old/lib/libc` is built with `-I` on it (printf.c: oldv7 in front).
5. [-] (moved to 210, step 4) Other libraries (libm, libtermlib, libcurses, ...) as old versions where a program of WEGA needs the one of 3.1 (shown in 210).
6. [ ] The Makefiles of `src/common` on vw (owner 2026-12-22): every use of the shipped tools (`CC = cc`, `SCC = scc`, `CAS = cas`,
   `LD = ld`, `sld`, the libc of `/lib` and of `src/common/lib/libc`) to ccvw, sccvw, casvw, ldvw, sldvw, libc-v21, slibc-v14: the
   bytes of ZEUS 3.21 need them where ZEUS kept WEGA's build; 210 to 240 take a package to the system's compiler where ZEUS built it
   anew. Not `src/wega` (always the system's compiler) and not `make shipped` (always the shipped tools of the system). casvw, ldvw,
   sldvw: the cas, ld, sld of lib/vw under names in OLDROOT/bin; wbin.sh runs the vw names in OLDROOT, hbin.sh maps them to the host
   ports.
   Done 2026-12-22 (checkall: see the log): 144 definitions in 71 Makefiles of `src/common` (`CC`, `SCC`, `CAS`, `LD`, `SLD`, `LDBIN`,
   `CCS`, `OVCC` = cc, scc, cas, ld, sld) to ccvw, sccvw, casvw, ldvw, sldvw; `CC = ccvw` in the 15 Makefiles that had no `CC` (the
   rule .c.o and `$(CC)` took make's default cc); `LIBC`, `LIBCS`, `SLIBC` of `/lib` or of `src/common/lib/libc` to libc-v21.a,
   slibc-v14.a (Make.vars and 12 Makefiles); the 31 `-lc` of the `$(LD)` lines to `$(LIBC)`. make shipped: `SCC=scc CAS=cas LD=ld
   SLD=sld OVCC=cc` in SHIPCC, `LDBIN` and `LIBC` in the cases of ld, sld, adb, comm.d, cref, make, news, queuer, remote; `CAS=cas` in
   the SHIPVARS of the libraries. The order of `make lib` (../src/Makefile): old `make libc` (libc-v21, oldlibc, oldslibc), old `make vw`
   (OLDROOT/lib/vw, bin/casvw, ldvw, sldvw: built once, as their Makefiles build them, by the old compilers with the parts of the
   system), common/lib, old `make librest` (oldlibPW and oldscreen take of common/lib). Open for 210:
   the host driver (hbin.sh ccvw) links the libc of `$WEGA_ROOT/lib` (the same bytes until 210 brings ZEUS's libc).
7. [x] `old/OLDCC.md` (the version vw, section 2: done with step 1), `old/cc/README.md`, `host/KNOWLEDGE.md`; the release and checkall as in
   "Done when", once at the end (owner 2026-12-22).
   Done 2026-12-22: OLDCC.md, OLDCC_LOG.md, old/cc/README.md, KNOWLEDGE.md ("The tool chain of WEGA 3.1 as an old version");
   checkall ALL OK; the release (host tools) 1197 of 1197, 15 of 15.

## Decisions

- 2026-12-22 (owner): the compiler that `old/` gives without any switch is the new old version; today's libc a new oldlibc version;
  other libraries when they are needed.
- 2026-12-22 (owner): cas, ld and sld (and any other part) go to `old/` only when ZEUS 3.21 has another one than WEGA 3.1, not only
  other copyright strings. Measured: cas, ld, sld are newer in ZEUS; gopt only strings; crt0.o, scrt0.o the same.
- 2026-12-22 (owner): `old/` itself stays built by the tools of the system (stage1: the old compilers by the system's cc, ld,
  libc); should that become a problem, checkall shows it when the system's compiler is worked on (210).
- 2026-12-22 (owner): `old/` is built as today with the tools of the system where it goes (the known exception: the scparse of sccvk
  in stage2); vw goes into an old version only when it is needed; no build twice. The old drivers take the system's parts (step 2
  taken back).
- 2026-12-22 (owner): the release and checkall once at the end of 205. Step 6 (all Makefiles on vw) dropped: `src/wega` is always
  built with the system's compiler, WEGA is not compared byte by byte any more. Corrected the same day (owner): step 6 stays for
  `src/common` (all of it on vw, for the bytes of ZEUS), not for `src/wega` and not for make shipped.
- 2026-12-22: the name vw (WEGA 3.1), as the letters of the other versions (vm, vz, vq, vk, vl, vc).

- 2026-12-22 (owner): only ZEUS's SCCS and copyright strings from now on (200). For `old/` that means: an old version gives the
  bytes it gave (ZEUS 3.21 has files byte-identical with WEGA's, old strings in them); the strings a program gets from its sources and
  the crt0 list in `src/` are ZEUS's.

## Log

- 2026-12-22: created; the measure of `old/cc` without switches.
- 2026-12-22: step 1 (vw).
- 2026-12-22: step 2 (the old drivers on vw).
- 2026-12-22: steps 3 and 4 (libc-v21, slibc-v14, old/head/wega31).
- 2026-12-22: step 6 (src/common on vw), step 2 taken back, step 7; done.
