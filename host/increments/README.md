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
| 200 | [ZEUS 3.21: the start, and the plan of its increments](200-zeus-321.md) | done 2026-12-25 |
| 205 | [The tool chain of WEGA 3.1 as an old version (vw)](205-wega31-toolchain-old.md) | done 2026-12-22 |
| 207 | [The frame for two systems: WEGA 3.1 and ZEUS 3.21 side by side](207-two-systems-frame.md) | done 2026-12-22 |
| 210 | [ZEUS 3.21: the compiler and all libraries](210-zeus-compiler-libs.md) | done 2026-12-24 |
| 220 | [ZEUS 3.21: the packages that differ only in the copyright and crt0 strings](220-zeus-strings-only.md) | done 2026-12-24 |
| 230 | [ZEUS 3.21: the packages with changes beyond the strings](230-zeus-strings-and-more.md) | done |
| 235 | [The corpora on two systems, each built and set up for itself](235-two-system-corpora.md) | done |
| 240 | [ZEUS 3.21: the further developments](240-zeus-developments.md) | done |
| 250 | [ZEUS 3.21: the kernel of ZEUS, in src/zeus/uts](250-zeus-kernel.md) | done |
| 253 | [ZEUS 3.21: the manual pages](253-zeus-man.md) | done 2026-12-25 |
| 255 | [Extensions of the emulator and of the corpora, collected; the coverage on ZEUS 3.21](255-emulator-and-corpora.md) | done |
| 262 | [One source of `sys` for the kernels of ZEUS and WEGA](262-one-kernel.md) | done 2026-12-26 |
| 265 | [The build without the originals: checkall and the release by one way](265-build-without-originals.md) | done 2026-12-26 |
| 270 | [ZEUS and WEGA 3.21: `make release` (the tape, the disks, the expected lists)](270-zeus-release.md) | done 2026-12-26 |
| 272 | [ZEUS 3.21: the sources of what the tape still takes from the original](272-zeus-tape-sources.md) | done |
| 275 | [ZEUS and WEGA 3.21: the release and the tag v3.21](275-zeus-tag.md) | open, active; steps 1 to 9 done |
| 280 | [ZEUS 3.21 UPDATE: the frame, and the plan of its increments](280-zeus-update.md) | done (branch `zeus321update`) |
| 282 | [The tool chain of ZEUS 3.21 as an old version (vx)](282-zeus321-toolchain-old.md) | done (branch `zeus321update`) |
| 284 | [ZEUS 3.21 UPDATE: the libraries](284-update-libraries.md) | done (branch `zeus321update`) |
| 286 | [ZEUS 3.21 UPDATE: the compiler, cas and sld](286-update-compiler.md) | done (branch `zeus321update`) |
| 288 | [ZEUS 3.21 UPDATE: SCCS, the backends, -me](288-update-programs.md) | done (branch `zeus321update`) |
| 290 | [ZEUS 3.21 UPDATE: the kernel](290-update-kernel.md) | done (branch `zeus321update`) |
| 292 | [ZEUS 3.21 UPDATE: the tapes, the full release, the tag](292-update-release.md) | active (branch `zeus321update`) |
| 300 | [ZEUS/WEGA 3.3: everything with the shipped compiler, libraries and headers](300-shipped-toolchain.md) | done 2026-12-28 (branch `zeus33`) |
| 301 | [ZEUS/WEGA 3.3: the expectations of the corpora in git](301-corpus-references.md) | done 2026-12-28 |
| 302 | [ZEUS/WEGA 3.3: `old/` is deleted](302-delete-old.md) | done 2026-12-28 |
| 304 | [ZEUS/WEGA 3.3: tests for what no corpus reaches](304-library-tests.md) | done 2026-12-28 |
| 306 | [ZEUS/WEGA 3.3: the sources written plainly again](306-plain-sources.md) | done 2026-12-28 |
| 308 | [ZEUS/WEGA 3.3: the manual pages stay packed](308-packed-man.md) | done 2026-12-28 |
| 310 | [ZEUS/WEGA 3.3: the issues on GitHub](310-issues.md) | done 2026-12-29 |
| 315 | [ZEUS/WEGA 3.3: the corpora once more](315-corpora-again.md) | done 2026-12-30 |
| 318 | [ZEUS/WEGA 3.3: what 310 put off](318-collected.md) | done 2026-12-30 |
| 319 | [ZEUS/WEGA 3.3: the clock module with the Epson RTC-72421](319-clock.md) | done |
| 320 | [ZEUS/WEGA 3.3: how the tapes are handled](320-tapes.md) | open (the next one; the owner says when) |
| 350 | [ZEUS/WEGA 3.3: the release and the tag](350-tag.md) | open (the last one) |
| 400 | [ZEUS/WEGA 4.0: the network of 2.11BSD](400-network.md) | done 2026-12-26 (branch `zeus40`: the concept, and the network itself; it has run in MAME) |
| 410 | [ZEUS/WEGA 4.0: the network measured and tried hard in MAME](410-network-measure.md) | done 2026-12-26 (branch `zeus40`) |
| 420 | [ZEUS/WEGA 4.0: corpora of the network programs](420-network-corpora.md) | open (after 440) |
| 430 | [ZEUS/WEGA 4.0: the network on the real machine](430-network-real-machine.md) | begun: P8000 measured, #906 mended for WEGA; the rest after 440 |
| 440 | [ZEUS/WEGA 4.0: together with 3.3, and the release](440-network-merge-33.md) | open (first merge after 302, the last after 350), next on `zeus40` |
| 445 | [ZEUS/WEGA 4.0: the corpora of the network against expectations](445-network-expectations.md) | open (waits for the kept results of 3.3) |
| 446 | [ZEUS/WEGA 4.0: the speed of the whole system](446-performance.md) | the tool to measure is there (`host/perf`); the measures are open (after 440, when the owner says so) |
| 450 | [ZEUS/WEGA 4.0: Ethernet](450-network-ethernet.md) | open (the real card after 440) |

2026-12-28 (owner): 304, 306 and 308 one after the other, a full checkall released for each; then a pause before 310: the branch `zeus40` takes over the state of `zeus33` first.

## For the next session (written 2026-12-24; take out what is done)

220, 230 and 240 are done. The order from here, nothing is begun without the word of the owner:

1. 250 is done. **253**: the doubtful places of the German pages are to be read by the owner (list in its file).
2. 255, 272, 262, 265 and 270 are done (2026-12-26). Then 275 (the tag): steps 1 to 9 are done, the native builds by the owner are next (10 to 12).

The changelog is checked against all commits up to the one its head names; commits behind that are to be checked before the release.
Not pushed: the commits of `zeus321` behind `origin/zeus321` (the owner pushes).

The state of every file of the WEGA tree (exact, sys3, todo): `host/COVERAGE.md` (generated by `host/tools/coverage.py`).
Byte identity is proven by `checkall.sh -b` (`make -C host checkall`); which check when: `../HOWTO_reconstruct.md`, chapter 8.
