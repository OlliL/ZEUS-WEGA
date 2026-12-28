# WEGA tool chain: instructions for Claude

Project: rebuild the WEGA (Z8000/P8000) tool chain and system sources, output-identical to the
originals. This checkout: branch `zeus33`, release 3.3 (increment 300; HOWTO_reconstruct.md, chapter 13). The project: branch `zeus321` of github.com/OlliL/ZEUS-WEGA (from master, the squashed WEGA 3.1 `v3.1-wega`; the whole history up to it, with that of github.com/OlliL/P8000, is the branch `wega31`). The tree: `src/`, `host/`, `compare/`, `contrib/` (`compare/NAME/` holds what belongs to a program besides its source: corpus (`corpus.py`, `cases/`), `findings.json`, `SYSIII.md`).
Read `host/HANDOFF_wega_disasm.md` (inventory, decisions), then `host/increments/README.md` (the plan: the increments, which is
active) and only the file of the active increment; `host/KNOWLEDGE.md` (facts) where that file points.

## Rules

All rules stand in `host/HOWTO_reconstruct.md` and only there (numbered, e.g. CHECK-2). It is loaded with this file by the next line; if it is not in your context, read it first, in full:

@host/HOWTO_reconstruct.md

## Local directories

`tmp/` in the top of the repository (not in git: a directory or a symbolic link) holds the originals and the scratch. The paths of this host (Linux and macOS: HOME, /tmp, the case-sensitive
volume of macOS) come from one place only: `host/tools/paths.sh` (`paths.py` for Python), every variable can be set in the environment.
No script spells a path of a machine or a user; a new script sources `paths.sh`.

| Path                                             | Content                                              | Use                                                 |
| ------------------------------------------------ | ---------------------------------------------------- | --------------------------------------------------- |
| `tmp/root.wega`, `tmp/root.zeus` | links to the roots of the last checkall: the systems built here | ROOT for `z8k-emu -r` (`WEGA_ROOT`, `ZEUS_ROOT`) |
| `tmp/wega31_root`           | extracted WEGA 3.1 file tree (`bin/ etc/ lib/ usr/`) | lookup; no build and no test reads it (V33-3) |
| `host/z8k-emu/z8k-emu` | z8k Emulator                                         | run the programs of ZEUS and WEGA                   |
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
`~/.cache/wega/wegacs.sparseimage` on `/private/tmp/wega_cs`). CHECK_TMP gets a scratch
image of its own (`macvol.sh scratch`), deleted after a run that passed (kept mounted after a failed one).

    make -C host/z8k-emu            # builds z8k-emu
    make -C host checkall NAME=33                 # checkall.sh -b: both systems built and installed once, on a copy of the git files, by the tools of the
                                                  # repository alone, in /tmp/wega_check.33; no corpora, no comparison of bytes. The NAME always (V33-8). Leaves root.zeus and root.wega: link them as tmp/root.zeus, tmp/root.wega for corpus.sh
    make -C host checkall-full NAME=33 WHY='REASON'   # the full run: the same, then all corpora on that very build, against the recorded results
    make -C host checkall NAME=x PATCH=/abs/file.diff   # a variant: the git files plus a patch, or a git
                                                  # ref (e.g. from "git stash create"); same as CHECK_PATCH=...; the
                                                  # working tree is copied once at the start and may change during the run
                                                  # Calling host/tools/checkall.sh directly: WEGA=, CHECK_NAME=, CHECK_PATCH=.
                                                  # One run per directory (a second one in it stops with exit status 2).
                                                  # A run that passed removes its directory; a failed one keeps it with the
                                                  # logs (CHECK_KEEP=1 keeps it always; -b keeps it: install, install.zeus)
    host/tools/corpus.sh [-s zeus|wega] [-f CASE] [PROG ...]   # the corpus of a program against its recorded results (compare/PROG/corpus.py, expected.txt; host/recon/corpusref.py), the host program against the
                                                  # native one; corpus.sh record PROG only for a change that is meant (V33-7). compare/README.md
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

checkall and the release build without any original (`host/tools/selfbuild.sh`). `make -C host wbin [SYS=zeus]`: the tools in `tmp/self/hbin`, the root they read in `tmp/self/boot.wega` (`boot.zeus`);
`make -C host src [SYS=zeus]`: also `make` in `src/` with them; the Makefiles use the plain names. Make itself runs on the host, not in the emulator. `make install PREFIX=DIR` in `src/` installs the whole system.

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
