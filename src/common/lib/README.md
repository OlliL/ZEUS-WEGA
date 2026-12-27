# lib - the libraries

`make` builds the libraries and the loose objects of `/lib` by the tools of the system (cc, scc, as, cas, ar) with `-DSHIPPED`; `make install PREFIX=dir`
installs them. Each Makefile names the members in the order of the original archive.

| Directory | Builds | Notes |
|---|---|---|
| `libc` | `/lib/libc.a`, `/lib/crt0.o` (`build/nonseg`); `/lib/slibc.a`, `/lib/scrt0.o` (`build/seg`) | one tree: `common/` both, `nonseg/` only libc.a, `seg/` only slibc.a (C with `#ifdef SEG`; PLZ/ASM and cas sources); `host/KNOWLEDGE.md`, "libc.a and slibc.a: one tree" |
| `libl` | `/lib/libl.a`, `/lib/slibl.a`, `/usr/lib/lex/ncform` | System III sources: `host/KNOWLEDGE.md`, "libl.a, slibl.a, ncform" |
| `liby` | `/lib/liby.a`, `/lib/sliby.a` | System III sources: `host/KNOWLEDGE.md`, "liby.a, sliby.a" |
| `libm` | `/lib/libm.a`, `/lib/slibm.a` | System III sources and `fputil.s`: `host/KNOWLEDGE.md`, "libm.a, slibm.a" |
| `.` (`build/nonseg`, `build/seg`) | `/lib/cnvt.o`, `doprnt.o`, `mcrt0.o`; `/lib/scnvt.o`, `sdoprnt.o`, `smcrt0.o` | `cnvt.c`, `doprnt.c`: not the members of libc.a (`_hexchar` for `%X`), written from the objects; `mcrt0.s`, `smcrt0.s`: the start-up code for profiling (PLZ/ASM) |
| `libPW`, `libmp`, `libtermlib`, `libcurses`, `libscreen`, `libcisam`, `libacu`, `libz8000`, `libdm`, `libp` | the libraries of `/usr/lib` | the head of each Makefile |
