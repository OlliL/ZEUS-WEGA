# Increments: the plan of the project

The plan, and nothing else, as increments done one after the other. What is known goes to `host/KNOWLEDGE.md`, the old
compilers to `old/OLDCC.md` (running notes: `old/OLDCC_LOG.md`), the state of a program to `compare/NAME/findings.json`.

## How to read (for an AI)

1. `../../CLAUDE.md` (rules, building, checkall).
2. This file: the order and which increment is active.
3. Only the file of the active increment. It names what else to read (files and sections); read nothing else up front.

An increment file has always the same sections: Status, Goal, Done when, Read first, Known, Steps, Decisions, Not part of it,
Log. Keep it current while working: tick off steps, add to Log (dated, one line, with the commit), record the owner's decisions
with their date. A decision the owner has to make goes to "Decisions" as an open question before it is acted on.
When "Done when" holds: Status done, the next increment active, this table updated.

## Order and state

Numbered in steps of ten, so that an increment can be put in between (e.g. 105).

| # | Increment | Status |
|---|---|---|
| 100 | [slibc into the tree of libc](100-slibc-into-libc.md) | done |
| 105 | [Parallel checkall runs with variants](105-parallel-checkall.md) | done |
| 110 | [Corpus architecture and the emulator as oracle](110-corpus-architecture.md) | done (Claude's decisions for review) |
| 117 | [Device models: /dev/ud, floppies, the EPROM programmer](117-device-models.md) | done |
| 120 | [Corpora for every program and script of src/common/cmd](120-corpora-src-cmd.md) | done |
| 130 | [Text and data files (etc, usr/lib, usr/other)](130-text-files.md) | done |
| 140 | [Subagents: the workflow, on a pilot program](140-subagent-pilot.md) | done (agents dropped: one session per program) |
| 150 | [The libraries and objects of /lib and /usr/lib](150-libraries.md) | done |
| 155 | [The compiler sources under src/common/cmd/cc, the shared parts in mip](155-compiler-tree.md) | done (Claude's decisions for review) |
| 160 | [The programs of bin, usr/bin, etc, usr/lib](160-programs.md) | done 2026-12-12 |
| 161 | [The programs of bin: phase A only (unattended run)](161-bin-phase-a.md) | done |
| 162 | [Devices in the emulator: one architecture for /dev (kernel memory, swap, disks, terminals)](162-kernel-memory-model.md) | done |
| 165 | [The switch matrix for every compiler version](165-switch-matrix-all-versions.md) | done |
| 166 | [The bss order of the old compilers: the symbol order of their assembler](166-bss-order-old-assembler.md) | done |
| 167 | [The programs of /etc](167-etc.md) | done 2026-12-01 (part of 160) |
| 168 | [The programs of /usr/lib](168-usr-lib.md) | done 2026-12-04 (part of 160) |
| 169 | [The programs of /usr/bin](169-usr-bin.md) | done 2026-12-12 (part of 160) |
| 170 | [PLZ: /bin/as, /lib/as*, plz](170-plz.md) | done 2026-12-15 |
| 171 | [Odd source forms: a missing compiler switch, not a bent source](171-odd-forms.md) | done 2026-12-17 |
| 172 | [dc and ex: the PLZ order and the names the table lacks](172-dc-plz-order.md) | done 2026-12-19 (ex, ex2.13recover keep their data modules) |
| 175 | [Completeness of all corpora, and the features the emulator still lacks](175-corpora-completeness.md) | done 2026-12-21 |
| 176 | [The devices the emulator still lacks](176-missing-devices.md) | done 2026-12-21 (no device built; the floppy model extended) |
| 178 | [The final structure: every source placed, the tree moved to ZEUS-WEGA](178-final-structure.md) | done 2026-12-21 |
| 180 | [Release: WEGA 3.1 from the sources, disk images, floppies, boot in MAME](180-release.md) | done 2026-12-22 (macOS: issue #585) |
| 195 | [WEGA 3.1 complete: the squashed merge, the tag `v3.1-wega`, the quirks as issues](195-wega31-tag.md) | done 2026-12-22 |
| 200 | [ZEUS 3.21: the start, and the plan of its increments](200-zeus-321.md) | open (next) |
| 205 | [The tool chain of WEGA 3.1 as an old version (vw)](205-wega31-toolchain-old.md) | done 2026-12-22 |
| 207 | [The frame for two systems: WEGA 3.1 and ZEUS 3.21 side by side](207-two-systems-frame.md) | done 2026-12-22 |
| 210 | [ZEUS 3.21: the compiler and all libraries](210-zeus-compiler-libs.md) | open (active) |
| 220 | [ZEUS 3.21: the packages that differ only in the copyright and crt0 strings](220-zeus-strings-only.md) | done 2026-12-24 |
| 230 | [ZEUS 3.21: the packages with changes beyond the strings](230-zeus-strings-and-more.md) | active |
| 235 | [The corpora on two systems, each built and set up for itself](235-two-system-corpora.md) | done |
| 240 | [ZEUS 3.21: the further developments](240-zeus-developments.md) | rests until 230 is done (learn and the games are in) |
| 250 | [ZEUS 3.21: the kernel, one source for both systems](250-zeus-kernel.md) | open |
| 255 | [Extensions of the emulator and of the corpora, collected; the coverage on ZEUS 3.21](255-emulator-and-corpora.md) | open (after 250; entries are added all the time) |
| 260 | [ZEUS 3.21: the manual pages](260-zeus-man.md) | open |
| 270 | [ZEUS 3.21: the frame and the release v3.21](270-zeus-release.md) | open (last of 3.21) |
| 280 | [ZEUS 3.21 UPDATE](280-zeus-update.md) | open (after 270) |

## For the next session (written 2026-12-24; take out what is done)

220 is done. The order from here, nothing is begun without the word of the owner:

1. **230**: all programs are identical (acctcom, acctdusg 2026-12-24); it is done with the full run at the end of the increment.
2. **240 rests until then.** There: `arithmetic`, `backgammon`, `hangman` ([240](240-zeus-developments.md), "Put aside"); not begun: `vhm` (libc-v1 fits), `adventure` (no source
   found), the rest of the programs in `host/OPEN_ZEUS` (usr/bin/prom, reserv, slink, taper, vtzset, isrio; etc/mktape, wbz, model ...).
3. 210, step 5 (which packages ZEUS built with its new compiler and libc): the libraries are identical, the step follows from 230 and 240; close it with them.
4. The tables of the switches (`old/OLDCC_SWITCHES*.md`) are behind the tree: `oldcc.sh matrix check` of 2026-12-24 names 493 modules (new: acct, the uucp of ZEUS, learn, games ...; gone: the troff and
   nroff of WEGA 3.1 ...), no switch new, gone or changed. To be measured again (`oldcc.sh matrix log`, then `oldcc.sh matrix` for all versions but the sccv ones without a difference), best before
   the programs put aside are looked at: the table shows which switch has which witness. The check needs a fresh `matrix log`; with an old one it names every module.
5. Then 250 (kernel), 255 (emulator and corpora; **decided**: the marks of WEGA proved by the original of ZEUS in the environment of WEGA; 419 marks still rest on a reason
   written by hand), 260 (manual pages), 270 (release).

Decisions of the owner that are due at the end of the project (270): whether WEGA gets crash, frec and volcopy, and keeps its own tar, dump, dumpdir and restor.
The changelog is checked against the commits up to `3840b242` (its head); the commits behind that are to be checked before the release.
Not pushed: the commits of `zeus321` behind `origin/zeus321` (the owner pushes).

The state of every file of the WEGA tree (exact, sys3, todo): `host/COVERAGE.md` (generated by `host/tools/coverage.py`).
Byte identity is proven by `checkall.sh -b` (`make -C host checkall`); which check when: `../HOWTO_reconstruct.md`, "Which check".
