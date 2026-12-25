# 300 ZEUS/WEGA 3.3: everything with the shipped compiler, libraries and headers; `old/` goes

## Status

open (after 280). Planned 2026-12-25 (owner). With this the work on ZEUS/WEGA 3.3 begins; 310 follows.

## Background (owner 2026-12-25)

Until 3.21 every program is built with the compiler, the libc and the headers of its time (`old/`), because the proof was the byte identity with the original. For 3.3 that ends: everything is built only
with what the system itself ships: its compiler, its libraries, its headers. So the system can build itself, and `old/` is not needed any more.

## Goal

It begins with the change to the shipped tools: the only build of `src/` is the one of `make shipped` today, and all bugs that come up only because of that are fixed. It ends with the deletion of the
whole directory `old/`: every old compiler (`ccvN`, `sccvN`, vw, their passes and switches), every old library (`libc-vN`, `slibc-vN`, `libcurses-v1`, ...), the headers of `old/head`.
3.21 stays buildable from its tag `v3.21`.

## Done when

- `make` in `src/` uses no tool, library or header of `old/`, on both systems; `make install` takes the shipped build.
- Every bug that appears only with the shipped compilers is fixed (the second reason of SRC-7: a variable not set, another layout), in the source without `#ifdef SHIPPED`, its issue closed (ISS-3), its line in the changelog.
- All corpora pass on both systems; both boot in MAME and build themselves there.
- `old/` is gone; nothing in `src/`, `host/` and the Makefiles names it, `OLDROOT` or an old version; checkall without them is green.
- `/usr/src` gets the sources remote, local, getfile and putfile are built from, no copies.
- The `#ifdef OLD_*` are out of the passes of the shipped compiler; the passes stay byte-identical with those before.

## Steps

The change to the shipped tools:

1. [ ] The list: what still builds with `old/` (compiler, libc, crt0, headers such as `old/head/oldv7`), and every `#ifdef SHIPPED` with its reason.
2. [ ] The proof that replaces `cmp`: the corpora against the originals; which program has none or a thin one (`255-emulator-and-corpora.md`).
3. [ ] The Makefiles to the shipped tools, the fixes under SHIPPED made the only text, package by package.
4. [ ] The programs written in odd forms only for an old compiler (S-ODD-FORM): which are written plainly again (owner decides).
5. [ ] remote, local, getfile, putfile: one source again (owner 2026-12-25). For 3.21 `src/common/cmd/remote/usr.src/` holds copies of the four `.c` for `/usr/src`, because ZEUS delivers there another SCCS line
   than its programs have. In 3.3 byte identity no longer matters: the programs are built from the same files that `make install` puts into `/usr/src`; the copies go. The `Makefile` of `/usr/src` stays, no other file has it.
6. [ ] HOWTO_reconstruct.md for 3.3: GEN-1, GEN-3, SRC-5, SRC-7 to SRC-9, SRC-12, SRC-13, CHECK-1, CHECK-2 speak of byte identity and of the old compilers.

The end, only when 1 to 6 are done:

7. [ ] Who still uses `old/` (nobody any more): Makefiles, `host/tools` (oldroot.sh, wbin.sh, checkall.sh), `host/recon` (oldcc.sh, matrix, libc.py).
   The matrix does not see `old/cc` and `old/cas` (not installed): a switch with 0 there (ccv0p, sccvc) may still be needed by them (`old/OLDCC_LOG.md`, 2026-12-23).
8. [ ] The deletion: `old/`, the tools that serve only it, `make oldroot`, the targets of checkall.
9. [ ] The documents: `old/OLDCC.md` and its log go with it (they stay in the history, tag `v3.21`); chapter 6 of HOWTO_reconstruct.md, `CLAUDE.md`, `host/KNOWLEDGE.md`.

Beside it, at any time:

10. [ ] The manual pages stay packed on the disk (owner 2026-12-25): `new.install` unpacks them no more, `man` unpacks a page itself before it formats it (`.z`, as `pcat` does). It saves about 1060 blocks in /usr
    (measured with 3.21; the partitions stay as they are). Measure how much longer the first call of a page takes (short, middle, long page; on the P8000 in MAME, not only in the emulator); later calls take the formatted page in
    `/tmp/man`. See who else reads `/usr/man`: makewhatis, whereis, the script `text`. ZEUS delivers its pages unpacked: the same `man` must read both.

## Log

- 2026-12-22 (owner, from 270): old versions without users are deleted. 2026-12-25 (owner): all of `old/`, as the end of this increment, which begins with the change to the shipped tools (planned as 290 and
  300, made one the same day).
- 2026-12-25 (owner): the copies of the sources of remote for `/usr/src` (272) are taken back here (step 5).
