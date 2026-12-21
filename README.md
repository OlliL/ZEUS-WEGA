# ZEUS-WEGA

The sources of WEGA 3.1 and (next) ZEUS 3.21, rebuilt so that they give the shipped systems again byte for byte, together
with a cross tool chain that builds them on Linux and macOS.

## What WEGA and ZEUS are

- **ZEUS** is Zilog's UNIX (System III) for its Z8000 computers (System 8000, S8000). Version 3.21 is the next target of this
  repository (`host/increments/200-zeus-321.md`).
- **WEGA** is the UNIX of the P8000 of ZFT/KEAW (EAW), a computer with an 8-bit part (U880, UDOS) and a 16-bit part (U8001,
  a Z8001). WEGA 3.1 (1989) comes from ZEUS and System III: most of its programs are ZEUS 3.2 binaries patched for WEGA,
  others were changed or written at ZFT/KEAW. The kernel, the libraries and the commands are segmented and non-segmented
  Z8001/Z8002 code, built by several versions of the C compiler.

The originals (the file tree of WEGA 3.1, its floppies, the manuals) are not part of the repository. The sources were taken
from various sources (TUHS UNIX archive for example) where they fit, and written anew from the binaries where nothing else
was there; every program is compared with its original (`compare/`).

## The tree

| Directory | What it holds |
|---|---|
| `src/` | the system: `common/` (both systems), `wega/` and `zeus/` (what only that system has, the kernel `wega/uts`); `src/Makefile` builds it |
| `old/` | the old tool chain: the compiler versions a program of 3.1 was built with (`old/cc`, switches `OLD_...`), the old `cas`, the old libraries; gone after ZEUS 3.21 |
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
    make -C host release            # the release: build/wega/root, checked, and the images in build/out/wega
    make -C host release-test       # the disks booted in MAME, the installation from the floppies (about 20 minutes)

`make release` (`host/release/release.sh`) checks the tools first, copies the files of git to `build/wega/tree`, builds the
system there (`make all`, `make install`), compares the installed tree with `host/release/expected-wega31.csv` and writes
the 14 installation floppies, the start disk and two hard disks (raw, `.cqm`, `.td0`, `.chd`), each kind as a ZIP.

### The host tools

The Makefiles of `src/` call the tools by their WEGA names (`cc`, `scc`, `as`, `ld`, `ar`, ...) and name the files of the
system as WEGA does (`/lib/libc.a`, `/lib/crt0.o`, `/usr/include`): they run unchanged under WEGA. On the host the PATH of
make decides what these names are:

- `host/tools/wbin.sh`: the original programs of the WEGA tree under the emulator `z8k-emu` (`tmp/wega31_root`);
- `host/release/hbin.sh`: the C99 tools of `host/` under the WEGA names (`RELEASE_HOSTTOOLS=1` for `release.sh`): `cc` and
  `scc` (`host/cc`, with their passes `cpp`, `cparse`, `codgen`, `popt`, `gopt`), `cas`, `ld`, `sld`, `gld`, `ar`, `ranlib`,
  `strip`, `size`, the PLZ tools (`host/plz`, the submodule `host/PLZ`) and the `sh` of the host.

A host tool needs no configuration: it finds what belongs to `host/` next to its own executable (the driver `cc` its passes),
and the files of the WEGA system below `WEGA_ROOT` (`crt0`, `libc`, the headers, an absolute name such as `/lib/libc.a`).
Each host tool is checked against its original by its corpus (`host/tools/corpus.sh --host NAME`).

The old compilers (`ccv0`, `ccv1`, `sccvl`, ...) run under the emulator; they build the programs of 3.1 that were made with
them and go away with ZEUS 3.21.

### Checks

    make -C host checkall WEGA=tmp/wega31_root    # the whole tree from git, every installed file against the original, all corpora
    host/tools/corpus.sh [--wega|--host] NAME     # the corpus of one program

## Building under WEGA

The Makefiles of `src/` and `old/` are written for the make of WEGA too (no `?=`, `cd dir ; $(MAKE)`, no line of more than
511 characters). Disk 2 of the release holds `src` and `old` on `/z`; booted in MAME (`host/mame/wega_boot.lua` logs in and
types a command):

    cd /z/src
    make OLDROOT=/z/oldroot PREFIX=/z/install all install

This takes about 12 hours in MAME without throttle. The installed tree can be read from the disk image with
`host/tools/wegafs.py extract` and compared with the same list as on the host.

## State

WEGA 3.1: the installed tree (1197 files) and the 14 installation floppies and the start disk are byte-identical with the
originals. Still open (`host/increments/180-release.md`): the release without any file of the original tree (the last
tools under the emulator), then the tag `v3.1-wega` (195) and ZEUS 3.21 (200).
