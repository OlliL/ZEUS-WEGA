# 207 The frame for two systems: WEGA 3.1 and ZEUS 3.21 side by side

## Status

open (after 205, before 210). Created 2026-12-22 (owner): the frame step of 210 as an increment of its own.

## Goal

The tools compare with both roots: WEGA stays checked against `tmp/wega31_root` (its build, its corpora, the old compilers run on it),
ZEUS is checked against `tmp/zeus321_root`. Not a switch from one root to the other: both, side by side.

## Done when

- `paths.sh` and `paths.py` have `ZEUS_ROOT` (default `tmp/zeus321_root`, macOS as `WEGA_ROOT`); no script names `wega31_root` or
  `zeus321_root` itself.
- z8k-emu runs the binaries of ZEUS 3.21 on its root (measured; what differs from WEGA is in its README and fixed or recorded).
- checkall has a ZEUS run beside the WEGA run (its own expected list made from `tmp/zeus321_root`); `host/tools/coverage.py` writes
  the coverage of each system (178: ZEUS leads).
- The corpora: the field `system:` (which system a case runs on), `VERSION` in `corpus.py` (`'3.1'` until a program is worked on, 200),
  the overview of the versions generated from the `corpus.py` files.
- checkall of WEGA passes as before; the release of WEGA 3.1 is still 1197 of 1197.

## Read first

- `200-zeus-321.md` (the decisions about versions); `host/tools/paths.sh`; `host/tools/checkall.sh`; `host/tools/coverage.py`;
  `host/recon/corpusrun.py`.

## Known

- 2026-12-22: 24 scripts and Makefiles name `wega31_root` (coverage.py, corpusrun.py, corpuscov.py, libc.py, datemap.py, witness.py,
  setup.py, matrixfind.py, matrixstage.py, idiff.py, regslots, wegarootcmp.py, zeuspkg.py, release.sh, wegaroot.sh, the Makefiles of
  host, host/cas, host/ld, ...); `paths.sh` has `WEGA_ROOT` only.
- Whether z8k-emu runs ZEUS binaries is not measured yet.
- From 220 on the sources carry ZEUS's SCCS lines, crt0 stamps and copyright for both systems (owner 2026-12-22): the WEGA build
  differs from WEGA 3.1 in them. checkall of WEGA compares without those strings (`wegarootcmp.py` normalizes them already); the
  tag `v3.1-wega` holds the byte-identical WEGA 3.1.

## Steps

1. [ ] `ZEUS_ROOT` in paths.sh, paths.py; the scripts on the variables.
2. [ ] z8k-emu with the binaries of ZEUS (a set of programs of each kind: nonsegmented, segmented, the compiler passes).
3. [ ] The corpora: `system:`, `VERSION`, the overview.
4. [ ] checkall and coverage for both systems. The safeguard of the files not yet byte-identical (today the variable `OPEN` of
   `checkall.sh`) becomes a file of its own per system, kept by hand, never fed from COVERAGE.md (owner 2026-12-22: COVERAGE.md is made
   from the tree of the check, hen and egg): a file in it is reported and not counted, one not in it must be identical, one in it that
   is identical now makes checkall fail until it is taken out. The list of ZEUS is written once at the start (every file of
   `tmp/zeus321_root` that the first ZEUS run does not give byte-identical, most of the 1992), then only shrinks; that of WEGA starts
   empty (today's `OPEN`).
5. [ ] `host/HOWTO_reconstruct.md` written anew for ZEUS 3.21 (owner 2026-12-22): the rules of every reconstruction, for both
   systems (ZEUS leads: its strings; `#ifdef` only for content; the versions of `old/`; `system:` and `VERSION`; the phases and tools
   as they are then); what is only of WEGA 3.1 out of it.

## Decisions

- 2026-12-22 (owner): the frame is an increment of its own between 205 and 210.
- 2026-12-22 (owner): OPEN is a safeguard kept by hand, a file per system that replaces the variable; never generated from
  COVERAGE.md (which is made from the check tree). The first list of ZEUS once from the first run.
- 2026-12-22 (owner): `host/HOWTO_reconstruct.md` holds the rules of every reconstruction; it comes from the WEGA time and is written
  anew for ZEUS 3.21 here (step 5); the rule of the strings is in it already.

## Log

- 2026-12-22: created.
