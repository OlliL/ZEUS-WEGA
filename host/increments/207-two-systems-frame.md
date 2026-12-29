# 207 The frame for two systems: WEGA 3.1 and ZEUS 3.21 side by side

## Status

done 2026-12-22 (the HOWTO accepted by the owner 2026-12-22; uname of ZEUS open for 250). Created 2026-12-22 (owner): the frame step of 210 as an increment of its own.

## Goal

checkall compares the install tree byte by byte with ZEUS 3.21 (`tmp/zeus321_root`). WEGA is no longer compared byte by byte (owner
2026-12-22): `src/wega` is always built with the compiler of the system, its programs are checked by their corpora (the original
programs of `tmp/wega31_root` run as the reference, the old compilers run on that root); the byte-identical WEGA 3.1 is the tag
`v3.1-wega`.

## Done when

- `paths.sh` and `paths.py` have `ZEUS_ROOT` (default `tmp/zeus321_root`, macOS as `WEGA_ROOT`); no script names `wega31_root` or
  `zeus321_root` itself.
- z8k-emu runs the binaries of ZEUS 3.21 on its root (measured; what differs from WEGA is in its README and fixed or recorded).
- checkall compares with ZEUS (its expected list made from `tmp/zeus321_root`); the WEGA build is built and installed, its corpora
  run, no byte comparison; `host/tools/coverage.py` writes the coverage of ZEUS (178: ZEUS leads).
- The corpora: the field `system:` (which system a case runs on), `VERSION` in `corpus.py` (`'3.1'` until a program is worked on, 200),
  the overview of the versions generated from the `corpus.py` files.
- The corpora of WEGA pass as before.

## Read first

- `200-zeus-321.md` (the decisions about versions); `host/tools/paths.sh`; `host/tools/checkall.sh`; `host/tools/coverage.py`;
  `host/recon/corpusrun.py`.

## Known

- 2026-12-22: 24 scripts and Makefiles name `wega31_root` (coverage.py, corpusrun.py, corpuscov.py, libc.py, datemap.py, witness.py,
  setup.py, matrixfind.py, matrixstage.py, idiff.py, regslots, wegarootcmp.py, zeuspkg.py, release.sh, wegaroot.sh, the Makefiles of
  host, host/cas, host/ld, ...); `paths.sh` has `WEGA_ROOT` only.
- Whether z8k-emu runs ZEUS binaries is not measured yet.
- From 220 on the sources carry ZEUS's SCCS lines, crt0 stamps and copyright for both systems (owner 2026-12-22).

## Steps

1. [x] `ZEUS_ROOT` in paths.sh, paths.py; the scripts on the variables.
   Done 2026-12-22: `ZEUS_ROOT` (default tmp/zeus321_root; macOS: `wegaroot.sh zeus`, the root of ZEUS has getty/GETTY and init/INIT
   as WEGA's); the defaults of 15 Python scripts (paths.WEGA_ROOT, paths.ZEUS_ROOT), the five scripts of recon/regslots and the
   Makefiles of host, host/cas, host/ld (WEGA from paths.sh) take the roots from paths.sh; only comments name them.
2. [x] z8k-emu with the binaries of ZEUS (a set of programs of each kind: nonsegmented, segmented, the compiler passes).
   2026-12-22, measured (z8k-emu -r tmp/zeus321_root): ls, sh, cc and scc of ZEUS (cpp, cparse, codgen, popt, cas, ld, sld of ZEUS)
   compile and link a program, nonsegmented and segmented; it runs. Found: (a) /bin/date of ZEUS (05/29/84, the libc of 1984) ends
   with a memory fault without TZ in the environment (a strlen-like loop at 0x1a78 reads beyond its segment, at 0x4544); with TZ set
   (EST5EDT, GMT0, MEZ-1) it prints the date. ZEUS's /etc/rc and /etc/profile set TZ=PST8PDT (WEGA's MEZ-1MES): the corpus runs of ZEUS set TZ=PST8PDT
   (corpusrun.py, SYSTEMS), those of WEGA none. The cause in the libc: issue #586 (210, ctime). The files of /etc themselves
   (profile, cshprofile, rc, inittab, passwd) are one source each in src/common/etc, the lines of one system marked @WEGA@ or
   @ZEUS@; make install keeps those of VARIANT (src/common/etc/sys.sh; increment 178, "etc made by the build"; done 2026-12-22). (b) uname: the
   emulator answers with the utsname of the WEGA kernel (P8000 WEGA 3.2 " 3.1 4/5"); the kernel /zeus holds "SYS 8000", "ZEUS",
   "SYS III", "3.21" at 10 bytes from each other, not as one utsname of 4 x 9 bytes: what ZEUS's uname gives is not known without its
   source or a run on the machine; the emulator stays as it is until then (250, the kernel).
3. [x] The corpora: `system:`, `VERSION`, the overview.
   Done 2026-12-22: `SYSTEM` of corpus.py ('wega' default, 'zeus': the original runs on ZEUS_ROOT, every step
   with TZ=PST8PDT, the zone of ZEUS's /etc/profile: without TZ the tzset of ZEUS indexes its table by the zone of ftime, and
   the emulator answers with the value of the WEGA kernel, -60: a read in front of the table, issue #586; the runs of WEGA set
   no TZ; env: of a case wins; the store keys of a corpus of ZEUS name the system, those of WEGA stay)
   in place of a field system: per case (a corpus is one program of one system); `VERSION` of corpus.py ('3.1' when it is missing);
   `host/tools/versions.py` writes `host/VERSIONS.md` (333 corpora: wega 3.1). mkmachine.py takes /zeus as the kernel of the ZEUS
   root (the layouts of kernel_layout.json are WEGA's: a program that reads the kernel's structures, ps, needs them measured for
   ZEUS, 250). Tried: the corpus of date as SYSTEM 'zeus' (--show): ZEUS's date runs, "PST" in its output.
4. [x] checkall against ZEUS, the WEGA build with its corpora; the coverage of ZEUS.
   2026-12-22: `src/zeus` (cmd, uts, etc, man, head: empty Makefiles, the frame of `make VARIANT=zeus`); checkall installs the ZEUS
   build (`make install VARIANT=zeus VDEF=-DZEUS`, the objects of src/common from the build of WEGA: no source of src/common has an
   `#ifdef WEGA/ZEUS` yet, the first one needs a build of each system) and compares it with ZEUS_ROOT by `host/tools/zeuscmp.py`;
   `host/OPEN_ZEUS` written once (1950 paths: 84 of 1992 files of ZEUS are byte-identical already, 42 files the build installs that
   ZEUS has not). The byte comparison of the WEGA build is gone (owner 2026-12-22: WEGA is checked by its corpora, its byte
   identity is the tag v3.1-wega; taken out of checkall in 210, step 1). The coverage of ZEUS: `coverage.py --zeus` writes `host/COVERAGE_ZEUS.md` (the install tree of the ZEUS build of
   `checkall.sh -b`: 1925 files, exact 84, partial 481, source 494, sys3 83, todo 783; no dating of ZEUS's binaries in it). checkall -b
   ALL OK with the comparison: "84 identical with ZEUS 3.21, 1950 open, 0 failed". The safeguard of the files not yet byte-identical (today the variable `OPEN` of
   `checkall.sh`) becomes a file of its own per system, kept by hand, never fed from COVERAGE.md (owner 2026-12-22: COVERAGE.md is made
   from the tree of the check, hen and egg): a file in it is reported and not counted, one not in it must be identical, one in it that
   is identical now makes checkall fail until it is taken out. It is written once at the start (every file of `tmp/zeus321_root` that
   the first run does not give byte-identical, most of the 1992), then only shrinks. WEGA has none (no byte comparison).
5. [x] `host/HOWTO_reconstruct.md` written anew for ZEUS 3.21 (owner 2026-12-22): the rules of every reconstruction, for both
   systems (ZEUS leads: its strings; `#ifdef` only for content; the versions of `old/`; `system:` and `VERSION`; the phases and tools
   as they are then); what is only of WEGA 3.1 out of it.
   Written 2026-12-22, accepted by the owner 2026-12-22: the goal (ZEUS against ZEUS_ROOT, WEGA by its corpora), the rules (strings, #ifdef
   only for content, places, the compilers: src/common on vw, src/wega on the system's; the start of a program of ZEUS; VERSION and
   SYSTEM; CHANGELOG.md; the tools with WEGA=$ZEUS_ROOT), OPEN to host/OPEN_ZEUS; working rules, phase B and the evidence rules
   as they were.

## Decisions

- 2026-12-22 (owner): the frame is an increment of its own between 205 and 210.
- 2026-12-22 (owner): OPEN is a safeguard kept by hand, a file that replaces the variable; never generated from COVERAGE.md (which is
  made from the check tree). The first list once from the first run.
- 2026-12-22 (owner): WEGA is not compared byte by byte any more (with the new compilers there will be no byte identity); `src/wega`
  is always built with the compiler of the system; its programs keep their corpora.
- 2026-12-22 (owner): `host/HOWTO_reconstruct.md` holds the rules of every reconstruction; it comes from the WEGA time and is written
  anew for ZEUS 3.21 here (step 5); the rule of the strings is in it already.

## Log

- 2026-12-22: created; steps 1 to 5; done.
