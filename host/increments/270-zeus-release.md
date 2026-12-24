# 270 ZEUS 3.21: the frame and the release v3.21

## Status

open (last of 3.21). Planned 2026-12-22 (increment 200).

## Goal

The release of ZEUS 3.21 as of WEGA 3.1 in 180: the install tree against a list, the tape images, the boot in MAME; WEGA built
beside it; the tag `v3.21` (both systems under one version number, 178).

## Done when

- `make release` builds ZEUS 3.21 (the install tree against a list made from `tmp/zeus321_root`) and WEGA (its own list).
- The tapes of ZEUS (SIMH `.tap`), the device nodes (`dev`: 65), the lists `.contents` (80), the data files, `.profile`,
  `.login`, `.logout`, `usr/src` (5 files ZEUS ships as sources).
- ZEUS boots in MAME (the S8000, Lua scripts in `host/mame/`) and installs from the tapes.
- The changelog for `v3.21` complete; the tag; the release on GitHub with the artifacts.
- 230 and 240 are done, with the programs put aside there (owner 2026-12-24); no program is left in `host/OPEN_ZEUS` without a decision of the owner.

## Read first

- `180-release.md` (how WEGA 3.1 was released); `200-zeus-321.md`.

## Steps

1. [ ] The list of ZEUS, the frame files, the tapes.
2. [ ] MAME: the S8000, the boot and installation tests.
3. [ ] The old versions without users (owner 2026-12-22): every old compiler (`ccvN`, `sccvN`, vw, their passes and switches)
   and every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...) and header directory of `old/head` that no Makefile of the
   tree uses any more since the packages went to ZEUS 3.21 is deleted from `old/` (with its switches in `old/OLDCC.md` and the
   generated `old/OLDCC_SWITCHES*.md`; `host/recon/oldcc.sh matrix check`); then checkall.
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them
   (`old/OLDCC_LOG.md`, 2026-12-23): build and compare them before a switch or a version is deleted.
4. [ ] The release, the tag.

## Decisions

## Log

- 2026-12-22: planned.
- Found by the corpora (2026-12-23): the modes and owners of a release come from a list (`host/release/expected-wega31.csv` for 3.1), not from `make install`, which
  leaves them to cp and the umask. ZEUS has modes of its own (755, 754, 4755 where WEGA has 751, 750, 4751): one list for both systems, ZEUS's (owner
  2026-12-23), with entries of its own for the 158 paths only WEGA has. Compared on the 1119 common paths: 332 modes differ, nearly all by the read bit for others
  (751/755, 4751/4755); nothing gets writable for all. The uucp programs must have ZEUS's 4115 (they are ZEUS's now, WEGA had 555). setuid new: kdb, dumpdir.
  No exception for WEGA, also not for L.sys and USERFILE (604; owner 2026-12-23; CHANGELOG.md). `make install` gives the uucp programs 4555 so far, ZEUS has 4115.
  With the list, one line for the changelog: programs can be read by all users (755 for 751), kdb and dumpdir are setuid.
- 2026-12-24: for the decision at the end (owner): `src/zeus/cmd` holds dump, dumpdir, restor, tar (WEGA has its own) and crash, frec, volcopy
  (does WEGA get them?).
