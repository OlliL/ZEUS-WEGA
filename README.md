# ZEUS-WEGA

The sources of WEGA 3.21 and ZEUS 3.21, together with a cross tool chain that builds both on Linux and macOS. ZEUS 3.21 comes out
byte for byte as Zilog shipped it; WEGA 3.21 is built from the same sources (WEGA 3.1, byte for byte as shipped: the tag `v3.1-wega`).

This state has the update in it that Zilog delivered for ZEUS 3.21 on a tape of its own ("3.21 update" in `CHANGELOG.md`), WEGA too; the systems
still call themselves 3.21. ZEUS 3.21 without the update: the tag `v3.21`.

## What WEGA and ZEUS are

- **ZEUS** is Zilog's UNIX for its Z8000 computers (System 8000, S8000). 
- **WEGA** is the UNIX of the P8000 of ZFT/KEAW (EAW), a computer with an 8-bit part (U880, UDOS) and a 16-bit part (U8001,
  a Z8001).

The sources are based on sources from various sources (TUHS UNIX archive for example) where they fit or written anew
from the binaries where nothing else was there; every program is compared with its original (`compare/`).

## The tree

| Directory | What it holds |
|---|---|
| `src/` | the system: `common/` (both systems), `wega/` and `zeus/` (what only that system has, the kernel `wega/uts`); `src/Makefile` builds it |
| `old/` | the old tool chain: the compiler versions the programs of the originals were built with (`old/cc`, switches `OLD_...`), the old `cas`, the old libraries; gone with 3.3 |
| `contrib/` | third-party sources that are not part of the system build |
| `host/` | the cross tools (C99), the emulator `z8k-emu`, the release (`host/release`), the floppies (`host/floppies`), MAME scripts (`host/mame`), the tools of the work (`host/tools`, `host/recon`), the plan (`host/increments`) |
| `compare/` | one corpus per program: cases run with the original and with the build, compared (`compare/README.md`) |
| `build/` | what a build makes (not in git): `build/wega/root` the installed tree, `build/out/wega` the images |
| `tmp/` | the originals and scratch (not in git; a directory or a link): `tmp/wega31_root` and the like |

Documents: `host/KNOWLEDGE.md` (facts, formats), `host/HOWTO_reconstruct.md` (how a program is rebuilt), `host/SYMPTOMS.md`
(what a difference looks like and what fixed it), `old/OLDCC.md` (the old compilers), `host/increments/` (the plan).

## Building on Linux and macOS

Needed:

- a C compiler (gcc or clang) and make
- python3
- zip
- `dskconv` of libdsk 1.5.22 or newer (the CopyQM and TeleDisk images)
- `chdman` of MAME (the hard disk images)
- for the tests only: MAME with the P8000 machines (`p8000`, `p8000_16`) and their ROMs

The paths of a machine are set in one place, `host/tools/paths.sh` (every variable can be given in the environment).

    make -C host/z8k-emu            # the emulator
    make -C host all                # the cross tools of host/
    make -C host release            # the release of WEGA and ZEUS: the install trees, checked, and the images in build/out/release
    make -C host release-test       # the disks booted in MAME, the installation from the floppies (about 20 minutes)

`make release` (`host/release/release.sh`) checks the tools first, copies the files of git to `build/wega/tree`, builds the
system there (`make all`, `make install`), compares the installed tree with `host/release/expected-wega321.csv` and writes
the 14 installation floppies, those of the packages, the start disk and two hard disks (raw, `.cqm`, `.td0`, `.chd`), then the same for ZEUS
(`expected-zeus321.csv`; the update tape, the installation tape with the update in it, two hard disks), each kind as a ZIP in `build/out/release`, with `SHA256SUMS`. It needs
nothing of `tmp/`: the files of the system that the build reads (the headers, the libraries, the passes the old compilers
run) come from a pre-stage made from `src` (`build/wega/boot`). `checkall`
builds by the same script (`host/tools/selfbuild.sh`).

### The host tools

The Makefiles of `src/` call the tools by their WEGA names (`cc`, `scc`, `as`, `ld`, `ar`, ...) and name the files of the
system as WEGA does (`/lib/libc.a`, `/lib/crt0.o`, `/usr/include`): they run unchanged under WEGA. On the host the PATH of
make decides what these names are:

- `host/release/hbin.sh` (the release): the C99 tools of `host/` under the WEGA names: `cc` and `scc` (`host/cc`, with their
  passes `cpp`, `cparse`, `codgen`, `popt`, `gopt`), `cas`, `ld`, `sld`, `gld`, `ar`, `ranlib`, `strip`, `size`, `yacc`,
  `lex`, `chkout`, the PLZ tools (`host/plzdriver`, the submodule `host/PLZ`) and the `sh` of the host; `hrun`, the `$(RUN)`
  of the Makefiles (a program of the system a Makefile runs itself): `cpp`, `lint1` (`host/lint1`), `cp` and the generators
  of the build (`host/gen`: `mkstr`, `xstr`, `maketerms`, ...);
- `host/tools/wbin.sh`: programs of the system under the emulator `z8k-emu`: only the old compilers, in the root of the pre-stage.

A host tool needs no configuration: it finds what belongs to `host/` next to its own executable (the driver `cc` its passes),
and the files of the WEGA system below `WEGA_ROOT` (`crt0`, `libc`, the headers, an absolute name such as `/lib/libc.a`).
Each host tool is checked against its original by its corpus (`host/tools/corpus.sh --host NAME`).

The old compilers (`ccv0`, `ccv1`, `sccvl`, ...) run under the emulator; they build the programs of the originals that were made with
them and go away with 3.3.

### Checks

    make -C host checkall WEGA=tmp/wega31_root    # both systems from the files of git, every installed file of ZEUS against the original
    make -C host checkall-full WHY=REASON WEGA=tmp/wega31_root   # the same, then all corpora
    host/tools/corpus.sh [--wega|--host] NAME     # the corpus of one program

## Building under WEGA and ZEUS

The Makefiles of `src/` and `old/` are written for the make of WEGA too (no `?=`, `cd dir ; $(MAKE)`, no line of more than
511 characters). Disk 2 of the release holds `src` and `old` on `/z`; booted in MAME (`host/mame/wega_boot.lua` logs in and
types a command):

    set path=(/bin /usr/bin /etc /z/oldroot/bin)
    setenv PATH "/bin:/usr/bin:/etc:/z/oldroot/bin"
    cd /z/src
    make -e SHELL=/bin/sh OLDROOT=/z/oldroot PREFIX=/z/install all install

On ZEUS (disk 2 of ZEUS) with `VARIANT=zeus VDEF=-DZEUS` behind `SHELL=/bin/sh`; set the clock first (`date 0601120089`), it must be later than the sources.

This takes 12 hours and more in MAME without throttle. The installed tree can be read from the disk image with
`host/tools/wegafs.py extract` and compared with the same list as on the host.