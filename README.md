# ZEUS-WEGA

The sources of WEGA and ZEUS, release 3.3, together with a cross tool chain that builds both systems on Linux and macOS.
They were rebuilt so that they gave the shipped systems again byte for byte: WEGA 3.1 (tag `v3.1-wega`) and ZEUS 3.21 (tag `v3.21`).
Since 3.3 the systems are built by their own compiler, libraries and headers, and tested by the corpora (`compare/`).

## What WEGA and ZEUS are

- **ZEUS** is Zilog's UNIX for its Z8000 computers (System 8000, S8000). 
- **WEGA** is the UNIX of the P8000 of ZFT/KEAW (EAW), a computer with an 8-bit part (U880, UDOS) and a 16-bit part (U8001,
  a Z8001).

The sources are based on sources from various sources (TUHS UNIX archive for example) where they fit or written anew
from the binaries where nothing else was there.

## The tree

| Directory | What it holds |
|---|---|
| `src/` | the system: `common/` (both systems), `wega/` and `zeus/` (what only that system has, the kernel `wega/uts`); `src/Makefile` builds it |
| `concepts/` | concept documents with their pictures (`concepts/network.md`: the network of 2.11BSD in the kernel, for 4.0) |
| `contrib/` | third-party sources that are not part of the system build |
| `host/` | the cross tools (C99), the emulator `z8k-emu`, the release (`host/release`), the floppies (`host/floppies`), MAME scripts (`host/mame`), the tools of the work (`host/tools`, `host/recon`), the plan (`host/increments`) |
| `compare/` | one corpus per program: cases run with the build, compared with the recorded results (`compare/README.md`) |
| `build/` | what a build makes (not in git): `build/wega/root` the installed tree, `build/out/wega` the images |
| `tmp/` | scratch, the roots built, the originals to look things up (not in git; a directory or a link; no build and no test reads an original) |

Documents: `host/KNOWLEDGE.md` (facts, formats), `host/HOWTO_reconstruct.md` (the rules of the work), `host/SYMPTOMS.md`
(what a difference to the original looked like and what fixed it), `host/increments/` (the plan).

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
    make -C host release-test       # the disks booted in MAME, the installation from the floppies and from the tape

`make release` (`host/release/release.sh`) checks the tools first, copies the files of git to `build/wega/tree`, builds the
system there (`make all`, `make install`), compares the installed tree with `host/release/expected-wega.csv` and writes
the 14 installation floppies, those of the packages, the start disk and two hard disks (raw, `.cqm`, `.td0`, `.chd`), then the same for ZEUS
(`expected-zeus.csv`; the installation tape, two hard disks), each kind as a ZIP in `build/out/release`, with `SHA256SUMS`. It needs
nothing of `tmp/`: the files of the system that the build reads (the headers, the libraries)
are made from `src` first (`build/wega/boot.wega`, `boot.zeus`).

### The host tools

The Makefiles of `src/` call the tools by their WEGA names (`cc`, `scc`, `as`, `ld`, `ar`, ...) and name the files of the
system as WEGA does (`/lib/libc.a`, `/lib/crt0.o`, `/usr/include`): they run unchanged under WEGA. On the host the PATH of
make decides what these names are:

- `host/release/hbin.sh` (checkall and the release): the C99 tools of `host/` under the WEGA names: `cc` and `scc` (`host/cc`, with their
  passes `cpp`, `cparse`, `codgen`, `popt`, `gopt`), `cas`, `ld`, `sld`, `gld`, `ar`, `ranlib`, `strip`, `size`, `yacc`,
  `lex`, `chkout`, the PLZ tools (`host/plzdriver`, the submodule `host/PLZ`) and the `sh` of the host; `hrun`, the `$(RUN)`
  of the Makefiles (a program of the system a Makefile runs itself): `cpp`, `lint1` (`host/lint1`), `cp` and the generators
  of the build (`host/gen`: `mkstr`, `xstr`, `maketerms`, ...); every other program it starts runs under the emulator `z8k-emu` (`wrun`).

A host tool needs no configuration: it finds what belongs to `host/` next to its own executable (the driver `cc` its passes),
and the files of the WEGA system below `WEGA_ROOT` (`crt0`, `libc`, the headers, an absolute name such as `/lib/libc.a`).
Each host tool is checked against the native program by its corpus (`host/tools/corpus.sh NAME`).


### Checks

    make -C host checkall NAME=x                  # both systems built and installed from the files of git
    make -C host checkall-full NAME=x WHY=REASON  # the same, then all corpora on that build
    host/tools/corpus.sh [-s zeus|wega] NAME      # the corpus of one program

## Building under WEGA and ZEUS

The Makefiles of `src/` are written for the make of WEGA too (no `?=`, `cd dir ; $(MAKE)`, no line of more than
511 characters). Disk 2 of each system in the release holds `src` on `/z`. The clock must be later than the files of the disk, which have the date of
the release (`src/RELEASE_DATE`), else `make` builds the same things again and again; WEGA takes the time from a clock module without asking.
On WEGA (`host/mame/wega_boot.lua` boots it in MAME, logs in and types a command):

    set path=(/bin /usr/bin /etc)
    setenv PATH "/bin:/usr/bin:/etc"
    cd /z/src
    make PREFIX=/z/install all install

On ZEUS:

    cd /z/src
    make -e SHELL=/bin/sh VARIANT=zeus VDEF=-DZEUS PREFIX=/z/install all install

The clock is set with `date mmddhhmmyy`, for example `date 0104120027`.

This takes about 12 hours in MAME without throttle. The installed tree can be read from the disk image with
`host/tools/wegafs.py extract` and compared with the build of the host (`host/release/nativecmp.py`).
