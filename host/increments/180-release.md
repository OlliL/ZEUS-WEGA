# 180 Release: WEGA 3.1 from the sources, disk images, floppies, boot in MAME

## Status

done 2026-12-22 (Linux; the run on macOS: issue #585; step 5, the native build in MAME, by the owner, not a must). Made in the new structure of 178, its first test. Merged 2026-12-20 from 180 (whole system), 190 (installation floppies) and 191 (start disk), owner.

## Goal

`make -C host release` (`host/release/release.sh`) builds the WEGA 3.1 release from the sources of the repository, byte-identical with the original, without
`tmp/wega31_root` or any other original file outside the repository, with the C99 tools of `host/`; only the old compilers (oldcc) run under the emulator. Nothing
outside the repository is used.

Where it leads (owner 2026-12-20): 1. the WEGA 3.1 release, byte-identical; 2. ZEUS 3.21 reconstructed; 3. WEGA and ZEUS released anew (3.3 or so), with all fixes
and without the old compilers. So no effort goes into what is thrown away then (no C99 port of the old compilers, no special ways for them).

## Done when

- `make release` on Linux and macOS without `tmp/`: install tree in `build/wega/root` equal to the expected list, else it stops.
- `build/out/wega/` holds (each as a ZIP): the two disks as raw (dd) image and as `.chd`; the installation floppies raw, `.cqm`, `.td0` (a ZIP per kind); the start disk
  raw, `.cqm`, `.td0`.
- The raw images of the 14 installation floppies and of the start disk are byte-identical with the originals (3.1 only).
- Both disks boot in MAME by a Lua script and a list of commands runs (init, login, sh, fsck of all partitions).

## Read first

- `CLAUDE.md`; `host/tools/checkall.sh` (the install tree); `src/Makefile` (the stages).
- `host/tools/mamerun.py` (MAME driven from Python: console on a socket, floppies in and out, NMI, exit), `mame/LOG.md` section 7 of the repository P8000 (the installation of WEGA
  in MAME), section 14 (tools, cautions).
- `host/tools/mkzfs.py`, `wegafs.py` (file systems and disk images); `host/floppies/README.md`.
- Floppies: `mame/tools/wega_install.py` of the repository P8000 (head comment: CONTENTS format), `src/wega/cmd/standalone/sa.install.c`.

## Decisions

- 2026-12-20 (owner): 180, 190 and 191 are one increment.
- 2026-12-20 (owner): the release is byte-identical with WEGA 3.1; the fixes of `-DSHIPPED` come with the later releases.
- 2026-12-20 (owner): pre-stage1: the libc is built with the C99 cc/scc and the old compilers are linked with it. That is the normal way of the later releases (no old
  compilers), not an exception for the old ones.
- 2026-12-20 (owner): Python is allowed. No tools written anew where there are some: `dskconv` (libdsk >= 1.5.22) for `.cqm` and `.td0`, `chdman` of MAME for `.chd`.
  The build checks first that all tools it needs are there (and their versions).
- 2026-12-20 (owner): byte identity of the floppies for WEGA 3.1 only.
- 2026-12-20 (owner): the start disk: only what the sources of the repository give is built (kernel, boot, sa.*, text variants); the UDOS system, the firmware and the coupling
  software `WEGA` stay binaries in the repository.
- 2026-12-20 (owner): the C99 driver `plz` lives in `host/` (WEGA-specific: paths, crt0, libp, libc), the submodule PLZ keeps the passes.
- 2026-12-21 (owner): what the build makes lies in `build/` of the tree (178, `.gitignore`): PREFIX `build/wega/root`, OLDROOT `build/wega/oldroot`, the images
  in `build/out/wega/`. In git: the expected list `host/release/expected-wega31.csv`, the writers `host/floppies/mkfloppies.py`, `mkstart.py` (they stay
  there with their tables); the Lua scripts of MAME in `host/mame/`.
- 2026-12-21: `make release` is a target of `host/Makefile` (no Makefile at the top: `src/Makefile` is the build of the system); it runs
  `host/release/release.sh`. `build/` is in `.gitignore`; on macOS `build` is a link to the case-sensitive volume (getty and GETTY).
- 2026-12-21: the paths of MAME, chdman and dskconv come from `host/tools/paths.sh` (`MAME_BIN`, `CHDMAN`, `DSKCONV`).
- 2026-12-21 (owner): no configuration files of the host tools (`cc.conf`, `scc.conf`, `ld.conf`, `ranlib.conf` are gone): a tool finds
  what belongs to `host/` next to its executable, the files of the WEGA system below `WEGA_ROOT`.
- 2026-12-21 (owner): the Makefiles of `src` and `old` run natively under WEGA: they keep the absolute names of WEGA (`/lib/libc.a`,
  `/lib/crt0.o`, `/usr/lib/libX.a`, `/usr/include`); the host tools find them below `WEGA_ROOT` (`ld`, `sld`, `gld`: an absolute name
  there first; `ar`: an archive it only reads; `cpp`: the headers; the drivers: crt0, libc). What a Makefile runs itself goes through
  `$(RUN)` (empty on WEGA).

## Known

- The disks (measured 2026-12-21 on the owner's disks `P8000_formatted.chd` and `P8000_new.install_done.chd` of MAME, read only; `p8k_wdc.cpp`):
  - The monitor boots by `O D` the block 0 of the disk (`firmware/MON16/p.boot.s` of the repository P8000, `DSK_BOOT`): the block 0 of md0 (`/usr`), where
    `/etc/new.install` puts `/pb.image` (`dd ... conv=sync count=1`: 464 bytes and zeros). The rest of the first cylinder is zero but sector 0.
  - Sector 0: `WDC_4.2`, PAR at 8 as `sa.format.c` writes it (drive type, cylinders little endian, heads, sectors, precompensation, ramp, the
    six constants), BTT at 0x88 empty (`00 00 FF FF FF`). The other bytes are the RAM of the controller; `mkdisk.py` writes those of the disk
    formatted in MAME (0x81 and the fields of `set_disk_valid`): a guess for the real controller.
  - The partitions are the table `md_sizes` of the kernel (20 entries of short drive, long offset, long size; found by its structure); `mkdisk.py`
    reads it from the kernel that goes onto the disk. The file systems as `/etc/mkfs` (i-list BLOCKS / 25 + 2: 522, 282, 162, 2431 as on the
    installed disk), `lost+found` of 2560 bytes in each, names `/usr`, `/tmp`, `/z` with pack `1`, the root without a name (the installed disk; its
    `/etc/new.install` would write `root 1`: not done there, measured). The root directories mode 777; `/tmp/man` lies in md2 below the mount point.
  - md3 and md4 hold `lost+found` only; md1 (swap) is zero.
- The expected list (`host/release/mkexpected.py write`, 2026-12-21): 1331 entries, 1197 files, 63 directories, 25 block and 46 character
  devices (with the links in `/dev`). The contents come from `tmp/wega31_root` without `/tmp`; mode, owner, devices and hard links from
  `host/floppies/manifest.csv`, the floppies of `usr*` below `/usr`, the name on the disk is `diskname` if given. The root and the manifest
  agree in every file but the 385 man pages: packed `NAME.z` on the floppies, unpacked `NAME` in the root and in the install tree; `mkfloppies.py --pack host/pack/pack` packs them for the floppies. The modes
  of the root are those of the manifest except 9 files that no one may read (uucp and its programs, `4111`, `6111`, `0100`, `4110`): the host
  copy made them readable. The directories `/tmp` and `/tmp/man` are in the manifest only (empty).
- `tmp/wega31_root` has 1305 files, 107 of them in `/tmp`; `make install` gives the 1197 others (and one file of our own extractor), all identical.
- The raw image for the WDC emulator and the content of the `.chd` are the same (measured 2026-12-20, `P8000_SDCard_Image_ST1100.dd` and the owner's CHD): block 0 is the parameter
  sector of the controller, the geometry at 8 + 15 (cylinders, little endian, heads, sectors), the bad tracks at 0x88. The first cylinder belongs to the controller, the
  blocks of the kernel follow. The `.chd` is made from the raw image.
- Disk 1: ROB K5504.50, 1024 cylinders, 5 heads, 18 sectors (the parameters: `typ[]` of `src/wega/cmd/standalone/sa.format.c`): 92070 blocks behind the first cylinder, the kernel uses
  87732 (`src/wega/uts/h/mdsize.h`: USR 13000, SWAP 3000, ROOT 7000, TMP 4000, Z 60732).
- Disk 2: 227000 blocks, `/z` with 200000 blocks holds `src`. Geometry proposed: 1024/16/18, as the owner's disk in MAME. The sizes are compiled into the kernel (wpar.o): it needs a
  kernel of its own with another Z. That one is no file of the expected list.
- A `/z` takes 204799 blocks at most (i-node numbers of 16 bits).
- The install tree of checkall is byte-identical with the WEGA tree in every file `make install` puts there.
- How WEGA boots in MAME (measured 2026-11-16, increment 117; the owner's hint for the single-user mode):
  - MAME: `/mnt/share/git/mame/mame` (the fork with the P8000 machines), `floptool` beside it. Machine `p8000_16` (with
    the 16-bit board); ROMs in `/mnt/share/git/mame/roms/p8000_16`. The machine `p8000` (8-bit board only, UDOS) needs
    the `*_nur8bit` ROMs, which are in the owner's directory `~/Downloads/P8000/mame/roms` (flat; mamerun.py links them
    into `WORK/roms/p8000`).
  - A WEGA hard disk ready to boot: the owner's `~/Downloads/P8000/mame/harddisks/wega31_fresh_install_45MB.chd` (work on
    a copy, MAME writes into it). The WEGA start disk `w31start.cqm` (`~/Downloads/P8000/mame/floppies`) always in the
    first drive (`-flop1`).
  - Start without picture: `mame p8000_16 -rompath ... -video none -sound none -nothrottle -rs232 null_modem -bitb
    socket.127.0.0.1:PORT -flop1 w31start(.mfi) -hard wega.chd -autoboot_script ctl.lua` (mamerun.py does it; the
    console is a TCP connection to PORT).
  - The shortest way to the single-user shell, from the hard disk alone, no floppy (owner 2026-12-20; the way for the Lua script): `x` at the 8-bit monitor; at "Press NMI" of the
    16-bit monitor `O D` (the primary boot loader from the hard disk); RETURN at its prompt (the secondary boot loader from /usr); RETURN at its prompt (the default kernel);
    after a while the single-user shell. Started this way the coupling software of the start disk is not loaded: no `/dev/ud` (see below).
  - The dialogue with the start disk, from power on to the single-user shell: "U880-Softwaremonitor Version 3.1 - Press RETURN": RETURN;
    the 8-bit prompt `>`: RETURN (the start disk is booted); "U8000-Softwaremonitor Version 3.1 - Press NMI": no NMI
    (NMI would start the hardware test and the autoboot), RETURN instead: the 16-bit monitor answers `?` and its prompt
    `*`; `O U`: "BOOTING FROM UDOS FLOPPY", the prompt `> ` of the primary boot loader; `boot`: "Boot" and `: `;
    `md(0,16000)wega`: the kernel starts, prints the layout of the disk and "P8000 WEGA / Single-User Mode", the shell
    prompt is `#1 ` (a counter: csh).
  - Booted this way, the system was started from the start disk: the coupling software of the 8-bit part is loaded
    and `/dev/ud` works (getud, putud, format; fd(4), ud(4): not after a start by the monitor command `X`).
  - Input to WEGA (shell, login) needs 7E1, every character with even parity (`send(..., parity=True)`); the monitors
    and the boot loader take plain characters.
  - Multi-user mode (`mame/LOG.md` of the repository P8000, section 7, step 9): RETURN at the 8-bit monitor, then only NMI: after the hardware test
    the boot program starts the kernel from md(0,16000) by itself; login `wega`, password `root`.
  - A UDOS disk in the second drive at boot time makes UDOS stop (error C4, or C2 for an empty one): put it in after the
    boot (mamerun.py `insert`, the Lua command `swap`).
  - MAME writes the floppies back when it ends (MFI); `exit` through the Lua control lets it end properly. Never `pkill
    -f` (it kills the calling shell); stale MAME processes with a `ps | grep "[m]ame p8000"` loop in a script file.
  - The csh of the single-user shell: `$status`, not `$?`.

### The C99 tools and what is missing (2026-12-20)

There: cc, scc, cpp, cparse, scparse, codgen, scodgen, gopt, popt, spopt, cas, ld, sld, gld, ar, ranlib, strip, size, pack; as, plzsys, plzcg (submodule PLZ).

Missing, run under the emulator today (`host/tools/wbin.sh`, `$(RUN)` in the Makefiles of `src`):

| Tool | Used for |
|---|---|
| yacc, lex | the parsers; the tables must be those of WEGA |
| chkout | `ver.c` of the kernel (with the date of the release) |
| uimage, the driver `plz` | PLZ programs; the driver goes to `host/plzdriver` (as `host/cc/cc.c`, the paths from the same configuration), not into the submodule PLZ: it knows only the layout of WEGA (owner 2026-12-20) |
| lint1 | the lint libraries |
| csh (one call), `/bin/cp` | to look at: `cp` of the host does |
| generators built from `src`: mkstr, xstr, spellin, ovsplit, maketerms, symcut, bldtab, suftabmake, proc, mtab, mign, fsepar | to compile for the host: the files they write have the byte order and the int of the Z8000 |

Absolute names of the installed system in the Makefiles (`/lib/libc.a`, `/lib/crt0.o`, `/usr/lib/*.a`, `/usr/include`) have to lead to what the build has made.
Today stage1 links the old compilers with `/lib/libc.a` of `tmp/wega31_root`.

## Steps

Each step ends with something that works; step 4 is the largest and stops none of the others.

1. [x] **The expected list and `make release` with the tools of today.**
   - [x] `host/release/expected-wega31.csv`, in git, made once by a script from `tmp/wega31_root` without `/tmp`: path, type, mode, owner, group, links, device number, size, checksum. Owner,
     modes and devices are checked against `host/floppies/manifest.csv` (the CONTENTS of the original floppies). Done 2026-12-21: `host/release/mkexpected.py write`
     (no remark), `check TREE` compares an install tree (the root itself and the install tree of a checkall: 1197 of 1197).
   - [x] `make release` (`make -C host release`): checks the tools it needs (C compiler, make, python3, zip, `dskconv` >= 1.5.22, `chdman`; MAME and its ROMs for the boot test only) and names all
     that are missing at once; builds, installs into `build/wega/root`, compares with the list. A file missing, one too many or another checksum: the list of them, then the end.
     Done 2026-12-21 (`host/release/release.sh`, with the tools of checkall under the emulator): `build/wega/root`: 1197 of 1197 files as expected.
   - [x] Everything else the build makes lies in `build/wega` (OLDROOT: `build/wega/oldroot`), the results in `build/out/wega`; only the list and the scripts are in git.
   - [x] A later release writes the list anew on purpose (`mkexpected.py write`), never by the way.
2. [x] **The two disks.** Owner and devices come from the list: nobody has to be root, no emulator.
   - [x] A writer for a whole disk (from `mkzfs.py`, `wegafs.py`): parameter sector, no bad tracks, the partitions `/`, `/usr`, `/tmp`, `/z` with their file systems, swap, what the boot
     needs on the disk (to measure: `pb.image`, where it lies), fixed times, so that two runs give the same image.
     Done 2026-12-21: `host/release/mkdisk.py` (see Known, "The disks"). Times: SOURCE_DATE_EPOCH (default 600000000) for everything.
   - [x] Disk 1: ROB K5504.50, the kernel and the root tree as released, `/z` empty.
     Done 2026-12-21: `mkdisk.py --drive K5504`: 1331 of 1331 entries of the list read back.
   - [x] Disk 2: 227000 blocks, a kernel with Z 200000 (a make target, mdsize.h by a parameter), `src` on `/z` (the committed state, without what is built).
     Done 2026-12-21: `make disk2/wega [Z2=n]` of `src/wega/uts/conf` (wpar.c compiled with a copy of the headers, `mdsize.h` with Z2;
     the installed `../h` stays as it is; 3 bytes differ from wega); `mkdisk.py --drive MAME151 --kernel disk2/wega --zgit`.
   - [x] Raw image, from it the `.chd` by `chdman createhd`; a ZIP of each.
     Done 2026-12-21: `release.sh` step 6 and 7; the `.chd` of `chdman createhd -c none` is the same in two runs.
   - [x] The Lua script that boots one of the two disks, and the test with it (from `mamerun.py`): hardware test, kernel, fsck of all partitions, multi-user, login, commands.
     Done 2026-12-21 for the test: `host/release/boottest.py` (mamerun.py, its Lua control), `make -C host release-test`: disk 1: RETURN, X,
     NMI, the hardware test, the boot of md(0,16000)wega, the fsck of rc, multi-user, login wega/root, fsck -n of md0, md2, md3, md4, ls, df, cc
     and scc compile and run a program: 10 of 10 on disk 1 and on disk 2 (its kernel: /z offset 27000, 200000 blocks); `--single`: O D, the single-user shell.
     The Lua script alone for the owner's native build: `host/mame/wega_boot.lua` (2026-12-21; see `host/mame/README.md`): boots to multi-user,
     logs in and types `WEGA_CMD`; tested on disk 1 without picture: login after 246 s of the machine.
3. [x] **The floppies and the start disk** (the parts below): raw, `.cqm`, `.td0`, a ZIP for each kind.
   - [x] `mkfloppies.py` and `mkstart.py` with the tree of `build/wega/root`, compared with the checksums of the originals (in git, the images are not).
     Done 2026-12-21: `release.sh` steps 5 and 6: `make floppies`, `legacy/followup.py`, `legacy/followup_start.py` (raw, `.cqm`, `.td0` in
     `build/wega/images`), the raw images against `host/release/images-wega31.sha256` (15 of 15), six ZIPs in `build/out/wega`. Open: the `.cqm`
     of `dskconv` holds the time of its writing (two runs give two ZIPs of `.cqm`; raw and `.td0` are the same).
   - [x] The start disk: its built files from the tree, the kernel by a make target, the text variants as sources. Done 2026-12-21 (see "To do" of
     the part start disk).
   - [x] Test in MAME: the start disk boots; the installation with `sa.install` from the 14 floppies gives a tree equal to the expected list.
     Done 2026-12-21: `host/release/installtest.py` (in `make -C host release-test`): an empty disk 1024/5/18, the start disk in drive 0,
     O U, sa.format, sa.mkfs of md(0,0) and md(0,16000), sa.install loaded with the start disk in drive 0 and drive 1 empty, then the start
     disk out and the floppies one after the other into drive 1 (`fd(1,0)`; `mamerun.py` `eject`, `insert`), root1..5 to md(0,16000),
     usr1..9 to md(0,0), the kernel, `/etc/new.install` (j, the sizes as given): 1330 of 1330 entries of the list on the disk (`/etc/mnttab`,
     written by mount, not compared); 18 minutes in MAME. The dialogue from the log of a real installation
     (www.pofo.de/P8000/notes/install/install_WEGA_3.1.log): its fsck counts of / and /usr (278 files 5937 blocks 781 free, 1026 files 11277
     blocks 1201 free) are those of disk 1 of `mkdisk.py`.
4. [x] **Without `tmp/wega31_root`.** (Linux; macOS: issue #585)
   - [x] The missing C99 tools (table above): yacc and lex (done), chkout (done 2026-12-22: `host/chkout`, the ctime of System III for $D$, the clock CHKOUT_TIME or the host's; hbin.sh: a wrapper with the time 605545021 and no TZ, as wbin.sh; corpus wega 19 of 19, host 18 of 18, also with the sanitizers; the release with it 1197 of 1197, 15 of 15), uimage and plz (done), lint1 (done 2026-12-22: `host/lint1`, System III's mip and lint.c ported; the .ln records and the header message buffer file -H written as on WEGA, the sizes of the Z8000; llib-lc.ln and llib-port.ln byte-identical, lint2 of WEGA reads its files as those of the original; corpus: the cases p1-* run lint1 alone, wega 97 of 98 (good-init: only outside of checkall), host 9 of 9 (issue #573: host_fixed null-pstk), also with the sanitizers; issues #572, #573; in the build by hrun); each with its corpus as the others (candidate `host`).
   - [x] (2026-12-22) `$(RUN)` on the host tools: `hrun` of hbin.sh (release.sh with RELEASE_HOSTTOOLS: RUN=hrun): /lib/cpp the host cpp
     (the PLZ/ASM sources of plz/asm the same output as the original's, with and without -DSHIPPED), /usr/lib/lint1 host/lint1,
     /bin/cp the cp of the host with the names of WEGA below WEGA_ROOT (CRT0MODE only); /bin/csh (whatis-new of the man pages,
     not in the build) and the generators by wrun. The release with it 1197 of 1197, 15 of 15.
   - [x] (2026-12-22) The generators compiled for the host: `host/gen` (proc, spellin, symcut, mkstr, xstr, ovsplit, mtab, mign,
     suftabmake, bldtab, maketerms, fsepar), run by hrun for `$(RUN) ./NAME`; each writes the bytes of the WEGA program (the
     ints, longs and pointers of the Z8000 big-endian; the 16 bit arithmetic of mkstr, xstr, mign and of HASH in bldtab; the
     "a" of stdio of WEGA, where fseek places the write: xstr opens with "r+"; the strings of the terminal tables laid out as
     by the compiler of WEGA, made by `host/gen/mktabs.py`: maketerms reads a codetab entry beyond its end, issue #575;
     fsepar on the termcap of the termlib of WEGA, host/gen/wtermcap.c). Each compared with the files of the build;
     issues #574 (bldtab), #575 (maketerms).
   - [x] The Makefiles lead the absolute names (`/lib/libc.a`, `/lib/crt0.o`, `/usr/include` ...) to what the build has made: they stay as
     they are, the host tools look them up below `WEGA_ROOT` (decision above). Besides those only `$(RUN) /lib/cpp` (plz) and
     `$(RUN) /bin/csh` (man) name a program of WEGA.
   - [x] (2026-12-21) The C99 tools there are: `host/release/hbin.sh` (links in `build/wega/hbin` in front of `wbin.sh`),
     `RELEASE_HOSTTOOLS=1 sh host/release/release.sh`: with cc, scc, ld, sld, gld, cas, ar, ranlib, strip, size of `host/` and
     `WEGA_ROOT` the original root, 1197 of 1197 files as expected, 15 of 15 images. The corpora of these tools unchanged (cchain, scchain
     1920, cpp 964, ld 172, sld 132, gld 149, ar 16, ranlib 37, strip 64, size 12, cc, scc).
     Calls of a build under the emulator (WBIN_LOG, 2026-12-21; 4129): cc 617, sh 547, ld 358, cas 305, strip 304, as 228, plz 164,
     scc 121, ar 38, yacc 25, sld 10, lex 3, gld 1, the old compilers 1400 (ccv1 293, ccv0 267, ccv0p 130, ...); not logged:
     wrun (the generators), chkout, /lib/cpp of plz.
   - [x] (2026-12-21) The PLZ tools and the sh: `host/plzdriver` (plz from `nplz.c`, uimage from `ztoc.1.c`, ported; the passes next to the
     driver), `as`, `plzsys`, `plzcg` of the submodule PLZ, the `sh` of the host (owner: /bin/sh of WEGA is not ported) in `hbin.sh`:
     the release with them 1197 of 1197, 15 of 15. Corpora: uimage 19 of 19 (noinput: the original prints what its stack holds for
     the name), plz 20 of 20 (the fixes of the host plzsys and plzcg, `compare/plzsys/plzhost.py`; the original plzcg writes the
     date of a listing one hour ahead of UTC whatever TZ says), as 3834, plzsys 964, plzcg 585.
   - [x] (2026-12-21) yacc: `host/yacc` (y1.c .. y4.c ported; the skeleton below `WEGA_ROOT`; %4d of a negative number as the printf of
     WEGA, "-  40"; the fault of an error of the command line kept, issue #569): corpus 18 of 18, also with the sanitizers; in `hbin.sh`:
     the release 1197 of 1197, 15 of 15.
   - [x] (2026-12-21) lex: `host/lex` (ported; the tree and the values of the parser in intptr_t, they hold pointers; the driver below
     `WEGA_ROOT`; parser.y by the host yacc: the same y.tab.c as on WEGA; the fault of a specification without %% kept, issue #570;
     the overrun into the environment, issue #412): corpus 20 of 20, also with the sanitizers; in `hbin.sh`: the release 1197 of 1197,
     15 of 15.
   - Decisions (owner 2026-12-22): "without tmp/" is for release.sh only (checkall and the corpora keep tmp/wega31_root as the
     oracle); the root of the emulator for the old compilers is made by a pre-stage from src (build/wega/boot: the headers, the
     libraries, the passes the old drivers run, built by the host tools; WEGA_ROOT of the host tools the same); release.sh builds with
     the host tools by default, RELEASE_WBIN=1 the way of wbin.sh with the originals; the run on macOS later, by the owner.
   - [x] (2026-12-22) pre-stage1: `libc.a`, `slibc.a`, the start-up objects with the C99 cc/scc/cas/ar; then the old compilers (stage1) with the C99 tools, linked with them; from there the stages as now,
     every other tool from `host/`, only `ccvN`, `sccvN`, the old cas and `sldo` under the emulator. The proof: the expected list.
     Done as build/wega/boot of release.sh (KNOWLEDGE.md, "The release without the originals"): its first half by make shipinstall
     of src/common/lib and make shipped of the passes (cpp, cparse, scparse, codgen, scodgen, popt, spopt, gopt, cas, ld, sld) and mv;
     with those alone /bin/sld and /usr/bin/nroff differ (the shipped gopt and cas), so its second half makes them again with the
     old compilers (stage1, lib, stage2 and the passes in build/wega/boottree); then the release in a tree of its own: 1197 of 1197,
     15 of 15, 2 disks, 10 ZIPs.
   - [x] The proof that nothing else is read: a run where `tmp/` is not there, on Linux and on macOS.
     Linux done (2026-12-22): tmp/ renamed for the run, release.sh 1197 of 1197, 15 of 15, no tmp/ made. macOS: issue #585 (what was checked
     without a Mac: the volume, the scripts, clang, the sanitizers of macOS over every host corpus, issues #576 to #584, z8k-emu; what only a Mac shows).
5. [ ] **The native build** in MAME from disk 2: `make OLDROOT=/z/oldroot PREFIX=/z/install all install` in `/z/src`, then the install tree out of the image (`wegafs.py extract`) and the
   same list. It also shows that the tools built here build the system again (the "self-hosted build" of the old 180). The owner runs it by hand (owner 2026-12-21: about 12
   hours in MAME without throttle; no script for it beyond the Lua script of the boot in `host/mame/`). Not a must for this increment.
   - Space (measured 2026-12-17, blocks of 512 bytes with indirect blocks): `src` after `make` 41.8 MB, OLDROOT 3.0 MB, the install tree 8.8 MB: about 105000 blocks; the `/z` of
     disk 1 (60732 blocks) is too small.
   - The sources on `/z` are dated 01/01/88, in front of the date of the WEGA machine, or make takes every source for changed.
   - File names: the kernel cuts them at 14 characters; all of `src` and of what the build makes are short enough, but for `libtermlib-v1.a` (no other name begins so).
   - The make of WEGA: no variables of the command line for a sub-make, no line of more than 511 characters, no comment inside of commands, the last line needs its newline.
   - (2026-12-21) The owner's first run stopped in `src/common/cmd`, `Make.bin` at chown.c: "cannot load /lib/v1/cparse". The save state of MAME
     showed why: `ccv1` was started with an empty environment (no PATH, so it looks for its passes at /lib/v1), because the make of
     `Make.bin` had filled its 64 KB (directory entries and names, never freed) and its `setenv` takes the 0 of a failed `calloc` for a
     table (issue #571). `Make.bin` split into `Make.bin.1` and `Make.bin.2`. The measure is a real run of WEGA's make under z8k-emu
     (`make -f Make.PART all` in a copy of the built tree, the parts in their order without a clean between them; `Z8K_SC_TRACE`, the
     highest break of the top make), not `make -n`: the old `Make.bin` stops there with "Make: out of memory." at file.c; the parts end at
     the breaks bin.1 0xb7cc, bin.2 0xafcc, usr.bin.1 0xcfcc, usr.bin.2 0xc7cc, etc 0xbfcc, lib 0x6bcc, usr.lib 0x73cc (the stack near
     0xff40; the make of the native run failed at an arena of 0xe77a), the 161 programs identical with those of the build.

## Part: the installation floppies (was 190)

The scripts are there and described in `host/floppies/README.md` (manifest, writer, options, tables of the originals):

| Script | What it does |
|---|---|
| `mkfloppies.py` | the writer: manifest, install tree, `make floppies` (the boot block), host pack -> 14 raw images; `--convert cqm,td0` |
| `manifest.csv`, `check_manifest.py` | what lies on which floppy, kept by hand; the files a tree lacks |
| `legacy/followup.py` and its tables | the layout of the originals: makes the images of 3.1 byte-identical; deleted with the first new release |
| `extract_originals.py` | read the originals once; not used by the build |

State: from the install tree of `make release` all 14 images are byte for byte the originals (2026-12-21). Open: the installation from them in MAME.

### Known about the floppies

- The originals: 16 RAW images of 737280 bytes (720K) in `tmp/wega31_disks` (`w31root1..5`, `w31usr1..9`, `w31doc1..2`).
- Each floppy holds a WEGA file system with the file `CONTENTS` in its root directory; CONTENTS names the target directory,
  mode, owner and the name on the floppy and on the disk (`FILE [NAME]`); files lie flat in the root of the floppy.
- root1 starts with a boot block: its first 512 bytes differ from `/pb.image` of the tree from byte 36 on (to be explained).
- The time stamps on the floppies are those of the build of the distribution (1988, 1989).

- Layout of the originals (measured 2026-12-08 with scratch scripts on all 16 images; to be made a proper script in step 1):
  - Superblock (big endian): s_isize = 59 and s_fsize = 1440, but the i-list really is blocks 2..58 (57 blocks, 456 i-nodes: the
    free i-node count fits 456); the root directory lies in block 59, so s_isize 59 does not mean the i-list size. s_m = 1,
    s_n = 72, s_fname = "root1" etc., s_fpack = "1", s_time per floppy (1988..1989), tfree and tinode fit the contents.
  - Block 0 is filled with 0xE5 (the formatter) on every floppy except root1 (boot block there). Unused i-nodes are zero;
    i-node 1 has 0x80 in its first byte; a few floppies keep stale i-nodes (usr1: 3, root1: 2).
  - Free blocks: 3841 of 3843 are not zero. Most are 0xE5 (formatter fill), the others are the free list chain blocks
    (nfree = 0x32) and, mainly on root1 (about 370 blocks) and usr1 (about 180), left-overs of deleted files; usr7 has
    5 blocks both in a file and in the free list.
  - Files are not laid out freshly: i-node numbers run downwards (CONTENTS = 102, adb = 101, ...) with gaps and a few late
    ones (80..82), data blocks ascend in directory order, the indirect block follows its first ten data blocks, but some
    files (sa.format, sa.verify, .cshrc, sa.diags, sa.timer on root1) lie far behind (blocks 1038..1296), so the floppies
    were edited after the first copy. The layout is history, not a function of the file list.
  - Consequence: a clean writer cannot give byte identity. The follow-up script needs a layout table per floppy (i-node
    number, block runs, free list order, left-over blocks) beside the time stamps.

- doc1, doc2 have no CONTENTS: they hold a plain directory tree of compressed manuals (`wsh/`, `wdpband_A..D/`, `*.dr.z`,
  time stamps 1989). Nothing of it is in the install tree or in `src/` (measured 2026-12-08). root and usr floppies: the
  CONTENTS has no end marker; its length is the file size (root1: exactly 2048 bytes, usr6: 5148); sa.install allows 15 blocks.
- The boot block of root1: `boot0.fd` built from `src/wega/cmd/BOOT0/boot0.fd.s` (466 bytes, as, ld -s, strip -h) is exactly the
  first 466 bytes of block 0 of w31root1; the rest of the block is zero (measured 2026-12-08). `pb.image` (464 bytes, from
  boot0.md.s) is a different file.
- Extra files on the originals that their CONTENTS does not name: usr6 `nrd` (126 bytes, a csh script, not in the tree), usr9
  `term` and `text` (identical with `src/common/cmd/text/shells.d/term` and `text`, which usr4 installs to /usr/lib/help).
- `host/floppies/` (2026-12-08): `extract_originals.py` (one time), `manifest.csv`, `legacy/` (times, super block, free lists,
  i-nodes, directory entries, 630 left-over block files, the three extra files). The CONTENTS of all 14 floppies is regenerated
  from the manifest byte for byte.

### Decisions about the floppies

- 2026-12-08 (owner): the initial release is byte-identical; the follow-up script does that and dies with the first new release.
- 2026-12-08 (owner): manifest as CSV (diff-able), kept by hand, made once from the CONTENTS of the originals; its files are the
  expected files. Time stamps in an extra CSV in the repo, read once from the originals, deleted with the follow-up script.
- 2026-12-08 (owner): everything (sa.*, boot, pb.image) comes from the build and `make install`; the floppy boot block very
  probably from `src/wega/cmd/BOOT0/boot0.fd.s` (to be measured).
- 2026-12-08 (owner): not part of checkall for now. Byte identity of RAW first; `.cqm` may lie beside it.
- 2026-12-08 (owner): left-overs of the originals that cannot be rebuilt from a repeating pattern (free blocks that are not
  0xE5 or zero and not free list chain blocks: 635 blocks, 317 KiB) go to a sub directory as one file per block, named
  `IMAGE.BLOCK` (e.g. `w31root1.0123`, block number with four digits). The layout (i-node numbers, block runs, free list,
  super block values, stale i-nodes) and the time stamps go to readable tables beside the follow-up script; all of it is
  deleted with the follow-up script.
- 2026-12-08 (owner): doc1 and doc2 (manuals, `.dr.z`, not in the build; the files should be in `tmp/wega31_books`) are out of
  scope: the increment covers root1..5 and usr1..9 (14 floppies).
- 2026-12-08 (owner): `make floppies` in `src/Makefile` (FLOPPIES=dir; builds boot0.fd and puts it there); the Python writer
  reads the install tree (PREFIX) and that directory. macOS: the install tree lies on the case-sensitive volume.
- 2026-12-08 (owner): files still missing or not yet byte-identical in the tree are expected; the writer lists them.

## Part: the start disk (was 191)

| Script | What it does |
|---|---|
| `host/floppies/mkstart.py`, `start.csv`, `start/` | the writer of the UDOS disk, its manifest, the data of the files |
| `legacy/followup_start.py`, `legacy/start/` | the places of the sectors of the original: byte identity for 3.1 |
| `extract_start.py` | read the original once; not used by the build |
| `host/tools/udosfs.py` | the UDOS file system |

State: the disk is built byte-identical (raw) with the built files of `make release` (2026-12-21); `start/files` keeps only the binaries. To do: "To do" below.

### Disk and tools

- File system: UDOS NDOS, read and written by `host/tools/udosfs.py` (`write_file` now also takes the places of the sectors, the
  secret flag and descriptor bytes). The 38 sectors of the UDOS system (boot sector with the label `P8000SYS`, loader,
  GET/SAVE package) belong to no file; they are byte-identical with the UDOS system disk `udossys.cqm`: `start/system.bin`.
- `host/floppies/start.csv`: the manifest (directory order, descriptor attributes, dates). `start/files/`: the data of the files,
  1:1 from the original. `WEGA` is stored as `WEGA.koppel` (a case-insensitive file system cannot hold `wega` and `WEGA`).
- `legacy/start/`: layout (where NDOS put every file), 7 left-over sectors, the padding of 2 files; deleted with the follow-up
  script.
- CopyQM/TeleDisk: `dskconv` of libdsk 1.5.22 with the format `p8000udos` (`host/floppies/libdskrc`: 80x2x16x256, first sector 1).
  The `.cqm` has the size of the original and differs from it in the same 8 header bytes as the floppies of 190.

### Files of the disk and what replaces them

All 56 files, grouped by origin (the sizes are those of the original).

#### UDOS system (UDOS 3.1, the UDOS of the P8000 8-bit part)

`OS` `NDOS` `ACTIVATE` `CAT` `COPY` `DATE` `DEACTIVATE` `ECHO` `IMAGE` `PAUSE` `PRINT` `RENAME` `SET` `SETLP` `SETFD` `STATUS` `LP` `UPROG`:
byte-identical with the UDOS system disk `udossys.cqm` (the same holds for the 38 system sectors). No sources in the tree.
They stay binaries (decision of 2026-12-20).

#### Configuration of the disk (UDOS)

| File | Kind | Remark |
|---|---|---|
| `DO` (P, 1024) | UDOS program | differs from `udossys`; no source |
| `DAY` (P, 256) | UDOS program | differs from `udossys`; no source |
| `OS.INIT` (A, 13) | text | `0/DAY` and `0/WEGA` (CR line ends): trivial, can be generated |
| `README` (A, 36120) | text | the start disk's README (German); no source in the tree; keep as text file |

#### Built from the tree already (byte-identical with the originals in the install tree)

`boot0.fd` `boot0.rm` `boot0.ud` (`src/wega/cmd/BOOT0`), `boot` (`src/wega/uts/conf`), `sa.cat` `sa.format` `sa.install` `sa.mkfs`
`sa.shipdisk` `sa.timer` `sa.verify` `sa.diags` (`src/wega/cmd/standalone`). These are found in the build result of `make -C src`
(`make install`, `make floppies`) and must be taken from there: delete the 1:1 copies as soon as the script takes them from the
install tree (cheap, first step; same `PREFIX` and `FLOPPIES` as 190).

#### Variants of files in the tree

| File | Tree | Difference |
|---|---|---|
| `mfs` (A, 509) | `src/common/cmd/mfs.sh` | the start disk has the version with `mount /dev/z1`, `/dev/z2` (P8000-compact, second disk) |
| `rc_csh` (A, 1177) | `src/common/etc/rc_csh` | `fsck` of `rz1`, `rz2`; the clock module lines |
| `checklist` (A, 56) | `src/common/etc/checklist` | `/dev/rz1`, `/dev/rz2` added |
| `INSTALL` (A, 1840) | none | "Installation der zweiten Platte fuer P8000-compact" (a shell script) |

Done: the variants are in `src/wega/etc/start` (LF); on the disk the files are text with CR line ends (the FFH behind them is the padding of the record).

#### Kernel

`wega` (B, 96628 bytes): solved 2026-12-20, byte-identical. It is the kernel as sysgen makes it: the line of `src/wega/uts/conf/make.wega` with `../dev/LIB2` (siok.o, lp.o,
cpu2.o of LIB2) and the `event.o` of `conf/`, where the root kernel has `dev/wega/LIB2W` and `dev/wega/event.o`; `ver.c` checked out at 06/27/89 14:38:13
(chkout with the machine line `time 614975893`, measured 2026-12-21; 614979493 gives 15:38:13: the guest zone has summer time). Linked from the objects of a checkall tree: cmp finds no difference. The target: `start/wega` of `src/wega/uts/conf/Makefile` (2026-12-21).

#### Coupling software (Z80, the P8000 8-bit part)

`WEGA` (P, 8192, stored as `WEGA.koppel`): the program that starts WEGA and couples the 8-bit part (putud/getud). Sources are
`UDOS/WEGA/K.*.S` (`K.ACT`, `K.BLK`, `K.BUF`, `K.NEU`, `K.P8000`, `K.PROM`, `K.LINK`, `koppeldoc`) in the repository P8000. Needed: the
UDOS Z80 assembler `U8ASM`/`ASM` and the linker `PLINK` (or `ZLINK`): both are UDOS programs (on `udossys`). Without the
emulator: an assembler for U8ASM syntax and a linker for the PLINK format, written for the host (checked against the `WEGA`
bytes); or the original tools run in an emulator for the Z80 under UDOS (not wanted).

#### Firmware (ROM images in UDOS format; sources in `firmware/` of the repository P8000)

| Files | Source |
|---|---|
| `MON16_1H/1L/2H/2L_3.1` (P, 4136 each) | `firmware/MON16` (Z8000 monitor 3.1, `makefile`) |
| `MON16_1H/1L/2H/2L_3.1_UDOS` (P, 4096 each) | 4096 bytes each; the origin is not checked yet (probably the same sources) |
| `MON8_1_3.1`, `MON8_2_3.1` (P, 4136) and `MON8_1_3.1_UDOS`, `MON8_2_3.1_UDOS` | `firmware/MON8/K.MON8.S` (Z80 monitor; its header says 3.0), `FW8ASMLINK` |
| `WDC_1_4.2`, `WDC_2_4.2` (P, 4136) and `WDC_1_4.2_UDOS`, `WDC_2_4.2_UDOS` | `firmware/WDC/wdc.firm.s` (version 4.2) |

Needed: the Z8000 assembler of the tree (`as`, the PLZ/ASM tools) for MON16 if the `makefile` uses it, a Z80 assembler (U8ASM
syntax, as above) for MON8 and WDC, and, if the images are made from them, the way the UDOS file is made from a ROM file (the files of 4136 bytes are 40 bytes
longer than the `_UDOS` ones of 4096). Check first whether the sources give exactly these
bytes (the versions on the disk and in `firmware/` may differ).

Coupling software, firmware, `DO` and `DAY` stay binaries (decision of 2026-12-20); what the sections above say would be needed to build them is kept for later only.

### To do

1. [x] (2026-12-21) Take the built files (boot*, sa.*) from the install tree and delete their copies in `start/files`: `mkstart.py --tree --floppies`;
   `make floppies` (`src/Makefile`) puts `boot0.fd`, `boot0.rm`, `boot0.ud` (`cmd/BOOT0`), the kernel and the variants there.
2. [x] (2026-12-21: `src/wega/etc/start`, `make floppies` of `src/wega/etc`; the files have no end mark, `mkstart.py` makes LF to CR) The variants (mfs, rc_csh, checklist, INSTALL) as sources in the tree, and the text conversion (LF to CR, end mark).
3. [x] (2026-12-21: `start/wega` of `src/wega/uts/conf/Makefile`, byte-identical; `CHKOUT_TIME` of the chkout of `host/tools/wbin.sh`) A make target for the kernel of the start disk (found, see Kernel).

## Not part of it

- The floppies doc1 and doc2; sources of the UDOS programs, the firmware and the coupling software.

## Log

- 2026-12-08: step 1 started: superblock, free list, i-list, block accounting of all 16 images read; findings in Known.
- 2026-12-08: host/floppies/extract_originals.py, manifest.csv and legacy/ made from the 14 originals; `make floppies` (src/Makefile, cmd/BOOT0/Makefile) added.
- 2026-12-08: `host/pack` (host port of pack, corpus with the host candidate) done; the writer `host/floppies/mkfloppies.py`
  (generic: manifest, install tree, `make floppies`, host pack; always builds the 14 images, lists missing files and exits 1,
  warns for files without a time) and the follow-up script `host/floppies/legacy/followup.py` (the layout of the originals from
  the tables) written. With the original files in the tree all 14 images are byte for byte the originals (cmp), the 385
  manuals packed by the host `pack` included. With the install tree of checkall (16 files missing, a few not yet identical:
  acctcom, prs, zmenu, zmprint, vls, vnews, whois, ...) root2, root3, root5, usr5, usr6, usr7 are identical and the others
  differ only in the blocks of those files, the CONTENTS and what follows from them (directory, free list, chain blocks).
- 2026-12-08: the extractor also keeps the stale entries of the two lists of the super block, the zero blocks, the tail of the
  chain blocks and mode and owner of every i-node (the owner on the floppy is not always the owner of the CONTENTS).
- 2026-12-08: CopyQM/TeleDisk: libdsk >= 1.5.22 `dskconv -format ibm720 ... -otype copyqm|tele` writes both (Homebrew has only 1.4.2 without
  dskconv; build from seasip.info). The 14 owner-supplied `.cqm` convert back to the original RAW; the libdsk `.cqm` has the same size and
  differs only in 8 header bytes (creation time, 2 geometry bytes, 1 checksum byte). The owner keeps the `.cqm` as they are; the RAW is what
  must be byte-identical. TeleDisk output is reproducible, no originals. `mkfloppies.py --convert cqm,td0 [--dskconv PATH]` writes them
  beside the RAW images and refuses a dskconv older than 1.5.22.
- 2026-12-08: step 1: `extract_start.py` (one time) wrote `start.csv`, `start/files/` (56 files), `start/system.bin` (38 sectors),
  `legacy/start/`. `mkstart.py` builds the disk, `legacy/followup_start.py` makes it byte-identical (RAW; `.cqm` has the size of
  the original and 8 header bytes of difference as the floppies of 190). `udosfs.py`: `write_file(secret, place, desc_set)`.
  `mkfloppies.convert` takes a format and reads `host/floppies/libdskrc` (`p8000udos`) through a temporary `$HOME/.libdskrc`.
- 2026-12-20: the kernel of the start disk found: the sysgen kernel with the plain LIB2 (section Kernel).
- 2026-12-20: 180, 190, 191 merged; the decisions of the owner about the release.
- 2026-12-22: step 4 done on Linux; macOS hardened without a Mac (release.sh and the volume, clang without warnings, ASan and UBSan over every
  corpus with a host candidate: issues #576 to #584), the run on macOS is issue #585; 180 closed.
- 2026-12-25 (owner): `host/floppies/legacy/`, `extract_originals.py`, `extract_start.py` and `images-wega31.sha256` deleted, as planned here: the byte-identical floppies of 3.1 come from the tag `v3.1-wega`.
  Found by it: i-node 1 (0x8000), which `mkfs` makes on every file system, stood only in those tables; `mkfloppies.py` makes it now.
