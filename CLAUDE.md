# WEGA tool chain: instructions for Claude

Project: rebuild the WEGA (Z8000/P8000) tool chain and system sources, output-identical to the
originals. Branch `zeus321` of github.com/OlliL/ZEUS-WEGA (from master, the squashed WEGA 3.1 `v3.1-wega`; the whole history up to it, with that of github.com/OlliL/P8000, is the branch `wega31`). The tree: `src/`, `host/`, `compare/`, `contrib/` (`compare/NAME/` holds what belongs to a program besides its source: corpus (`corpus.py`, `cases/`), `findings.json`, `SYSIII.md`).
Read `host/HANDOFF_wega_disasm.md` (inventory, decisions), then `host/increments/README.md` (the plan: the increments, which is
active) and only the file of the active increment; `host/KNOWLEDGE.md` (facts) where that file points.

**On the branch `zeus40`** (ZEUS/WEGA 4.0: 3.3 plus the network of 2.11BSD; the worktree `ZEUS-WEGA-40`) no increment is active until 302 is done on `zeus33` and the owner says so: then `host/increments/440-network-merge-33.md`, after it 420, 430, 445, 450 (done: `400-network.md`, `410-network-measure.md`), whatever the plan says for the other branches:
the increments below 400 are worked on by other sessions on `zeus321`, `zeus321update` and `zeus33` and come in by a merge of `zeus33` (GIT-2).

- Work only in this worktree, never in those of `zeus321`, `zeus321update` and `zeus33`. checkall always with a `NAME=` of its own (such as `NAME=z40`), as the other sessions use other directories.
- `tmp/` here holds links to the originals of the other worktree: read only. `tmp/tmp` and `tmp/zeus321update_root` (`host/tools/zeusupdate.py`) are its own, and `tmp/self` (`make -C host wbin`). `host/PLZ` must be checked out (`git submodule update host/PLZ`).

## Rules

All rules stand in `host/HOWTO_reconstruct.md` and only there (numbered, e.g. CHECK-2). It is loaded with this file by the next line; if it is not in your context, read it first, in full:

@host/HOWTO_reconstruct.md

## Local directories

`tmp/` in the top of the repository (not in git: a directory or a symbolic link) holds the originals and the scratch. The paths of this host (Linux and macOS: HOME, /tmp, the case-sensitive
volume of macOS) come from one place only: `host/tools/paths.sh` (`paths.py` for Python), every variable can be set in the environment.
No script spells a path of a machine or a user; a new script sources `paths.sh`.

| Path                                             | Content                                              | Use                                                 |
| ------------------------------------------------ | ---------------------------------------------------- | --------------------------------------------------- |
| `tmp/wega31_root`           | extracted WEGA 3.1 file tree (`bin/ etc/ lib/ usr/`) | ROOT for `z8k-emu -r`; originals to compare against |
| `host/z8k-emu/z8k-emu` | z8k Emulator (oracle)                                | run original WEGA binaries                          |
| `tmp/wega31_root/usr/man`   | man pages                                            | read with `pcat` under the emulator                 |
| `tmp/wega31_books`          | WEGA manuals and handbooks (scans, OCR text)         | lookup                                              |
| `tmp/cpu_docs`              | Z8000/Z8001/Z8002 CPU manuals (PDF + OCR text)       | instruction sets, formats                           |
| `tmp/wega31_kernel`         | original kernel objects / libraries                  | compare, disassemble                                |
| `tmp/plexus`                | Plexus sources                                       | second base after SYS III; may be copied from       |
| `tmp/sys3`                  | SYS III sources                                      | use as a starting point for source reconstruction   |
| `tmp/wega31_disks`          | WEGA 3.1 floppy images and raw conversions           | extract originals                                   |
| `~/git/unix-history-archive` ($UNIX_ARCHIVE) | all UNIX releases (V7, BSD, ...)                          | third base: sources (libraries, commands) System III and Plexus do not have; may be copied from |
| `/mnt/share/git/mame/`                           | MAME fork with P8000 machines (`p8000`, `p8000_16`)  | real-system tests, boot WEGA                        |
| `tmp/tmp`                   | temp directory                                       | intermediate files, build logs                      |

Paths on the owner's machine are in his scripts (`src/make_linux.sh`); do not copy them into documents.

## Build the emulator and check

macOS: `host/tools/checkall.sh` makes and mounts a case-sensitive, noatime APFS image itself (`host/tools/macvol.sh`; default
`~/.cache/wega/wegacs.sparseimage` on `/private/tmp/wega_cs`) and puts CORPUS_DB there unless it is set. CHECK_TMP gets a scratch
image of its own (`macvol.sh scratch`), deleted after a run that passed (kept mounted after a failed one).

    make -C host/z8k-emu            # builds z8k-emu
    make -C host checkall WEGA=<WEGA_ROOT>   # checkall.sh -b: 1 and 2 of the full run, no corpora (which check when: HOWTO_reconstruct.md, CHECK-1 to CHECK-4)
    make -C host checkall-full WHY='REASON' WEGA=<WEGA_ROOT>   # the full run: on a copy of the git files: make in src, make install into an empty root,
                                                  # every file there against WEGA; the corpora; check (about 20 min; in /tmp/wega_check)
    make -C host checkall WEGA=<WEGA_ROOT> NAME=x                        # the same in /tmp/wega_check.x: runs with other
                                                  # names (and with the unnamed run) at the same time; same as CHECK_NAME=x
    make -C host checkall WEGA=<WEGA_ROOT> NAME=x PATCH=/abs/file.diff   # a variant: the git files plus a patch, or a git
                                                  # ref (e.g. from "git stash create"); same as CHECK_PATCH=...; the
                                                  # working tree is copied once at the start and may change during the run
                                                  # Calling host/tools/checkall.sh directly: WEGA=, CHECK_NAME=, CHECK_PATCH=.
                                                  # One run per directory (a second one in it stops with exit status 2).
                                                  # A run that passed removes its directory; a failed one keeps it with the
                                                  # logs (CHECK_KEEP=1 keeps it always; -b keeps the install tree for coverage.py)
                                                  # A run that passed prunes the corpus store .corpus: what its
                                                  # corpora did not use goes (host/tools/corpus_prune.py)
    make -C host checkall-nocache WHY='REASON' WEGA=<WEGA_ROOT>   # the same, the corpora without their store (.corpus)
                                                  # ZEUS 3.21 (increment 207): checkall also installs the ZEUS build (VARIANT=zeus) and
                                                  # compares it with ZEUS_ROOT; what is not identical yet stands in host/OPEN_ZEUS
                                                  # (kept by hand: take a file out when it is identical, checkall says so)
    host/tools/corpus.sh [--wega|--host] [PROG ...]   # the corpus of a program (compare/PROG/corpus.py, host/recon/corpusrun.py): the original against every candidate
    host/tools/coverage.py                            # host/COVERAGE.md: every file of the WEGA root, its source in src/, status (exact, partial, source, sys3, todo; checkall fails when an exact or partial file is not installed), compiler, libc (needs the install tree of checkall.sh -b)

## Compile with the original tools (z8k-emu)

    z8k-emu [-r ROOT] [-t|-T] [-v] [-e NAME=VALUE] [-0 ARGV0] PROGRAM [ARG...]

- `ROOT` = `<WEGA_ROOT>`. Absolute guest paths are looked up below ROOT (guest `/tmp` = `ROOT/tmp`);
  relative paths refer to the host working directory. A file outside ROOT and the working
  directory is invisible to the guest: copy test input below the working directory.
- Debug: `Z8K_EXEC_TRACE=1`, `Z8K_SC_TRACE=FILE`, `-t` (`-T`: also the floating point emulator); `host/z8k-emu/README.md`.

Examples (run in the directory of the source, `E="z8k-emu -r <WEGA_ROOT>"`):

    $E /bin/cc -c -O foo.c                  # non-segmented: cpp > cparse > codgen > popt > cas
    $E /bin/cc -o foo foo.o                 # link with /lib/crt0.o, /lib/libc.a
    $E /bin/scc -c foo.c                    # segmented chain: scparse, scodgen, spopt
    $E /bin/gld /lib/scrt0.o foo.o /lib/slibc.a -o foo   # segmented link
    $E /bin/cas -u foo.s                    # assemble (cas)
    $E /bin/as -u foo.s                     # PLZ/ASM, needs -u for external symbols (e.g. _printf)
    $E /bin/ar rv lib.a a.o b.o             # archives
    $E /usr/bin/strip foo
    $E /usr/bin/pcat /usr/man/man1/gld.1    # read a man page

checkall and the release build without any original (`host/tools/selfbuild.sh`, SRC-15). Whole tree: `make -C host src`: `make` in `src/` with the tools of `tmp/self/hbin` in the PATH (`make -C host wbin`); the Makefiles
use the plain names. Make itself runs on the host, not in the emulator. The old compilers go to `OLDROOT` (`make -C host oldroot`,
then `z8k-emu -r <OLDROOT> /bin/ccv1 ...`); `make install PREFIX=DIR` in `src/` installs the shipped programs and libraries, stripped as the originals.

Limits: EPU (floating point) instructions run through a C port of the kernel's `fpe.s`
(`host/z8k-emu/README.md`); a floating point trap (SIGFPE) without a handler stops the emulator. Guest
signal handlers run (`host/z8k-emu/README.md`, "Signals"); no core file is written.

## Compare

- `host/recon/libc.py` the work with the libc of the old programs (which library, members, cut, fit, the tables): `host/recon/README.md`, "Work with the libc".
- `host/tools/cmpins.py` compares code instruction by instruction, `host/tools/sdis.py` disassembles,
  `host/tools/war.py` reads archives, `host/tools/epu.py` EPU formats.
- Nearest-version method: find the nearest git version of a source (the history:
  `git log --follow` in this repository, which holds the whole history; the history of P8000 before the move had the paths below `WEGA/`),
  build with the oracle, compare.

## Where to look things up

- Tool facts, formats, syscall ABI, results: `host/KNOWLEDGE.md`; the old compilers: `old/OLDCC.md`; how a program is reconstructed: `host/HOWTO_reconstruct.md`;
  what a difference looks like and what fixed it: `host/SYMPTOMS.md`.
- CPU instruction tables, segmented addressing: `tmp/cpu_docs`.
- Man pages of the tools: `tmp/wega31_root/usr/man` (via `pcat`).
- System behaviour, kernel interfaces: `tmp/wega31_kernel`, `src/wega/uts`, `src/common/head/sys`.
- Sources to start from: `tmp/sys3` (System III); for what is specific to the Z8000: `tmp/plexus` (HOWTO_reconstruct.md, SRC-1). Original binaries: `tmp/wega31_root`;
  floppies: `tmp/wega31_disks`.
- Real machine behaviour: `/mnt/share/git/mame/`, `mame/LOG.md` of the repository P8000 (github.com/OlliL/P8000, where this tree comes from).
