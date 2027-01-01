# cpio against System III

`/usr/bin/cpio` of WEGA against `cmd/cpio.c` of System III (no SCCS line). WEGA's SCCS line: `cpio.c 2.4 11/18/83`.
Measured 2026-11-17; built with the shipped cc and `/lib/libc.a`, byte-identical.

## WEGA's own

- The SCCS line `static char sccsid[] = "@[$]cpio.c\t2.4  11/18/83 12:56:19 - 87wega3.2";` stands first in the data.
- Every `err(...)` of System III is `fprintf(stderr, ...)`; the function `err()` is gone (the original calls `fprintf`
  directly, and has no function between `missdir` and `pwd`).
- The usage line of `-p` reads `cpio -p[adlmuv]` (System III: `-p[adlmruv]`).
- The ASCII header (`-c`): `bintochar` writes `%06o` and `%011lo` (System III: `%.6ho`, `%.11lo`; a precision has no effect on a number in this libc), `chartobin`
  takes the fields by their width, with zeros or, from an older cpio, blanks in front (issues #217, #218).
- `-s` swaps the names only together with `-h` (issue #219); `fill` reads a block up to the end of the archive (issue #220); zeros for what cannot be read (issue #845).

## Forms that follow the bytes, not the System III text

- `gmatch`: an unused `int i, j, k;` (the frame of the original is 6 bytes larger); `missdir`: an unused `int i;` (2 bytes).
  Odd forms, the real declarations are not known (`findings.json`).

## ZEUS 3.21

The tree holds the version 2.5 of 06/01/84: `-h` swaps the bytes of the binary header; ccvm, the libc of the system. Byte-identical (2026-12-23).
