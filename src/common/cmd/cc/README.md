# src/cmd/cc: the C compiler of WEGA

The driver and the passes of the C compiler in one tree, cut as the SCCS lines of the binaries show the original was
cut, and as close to cc/pcc of System III (and Plexus) as byte identity allows (host/increments/155-compiler-tree.md).

```
cc.c        the driver: cc, and scc under its name
Makefile    the driver
mip/        the machine-independent units the passes share, with the names of pcc: common (all three), optim.c (cparse, codgen),
            rdr (gopt, codgen: the readers of the intermediate file; not in pcc), manifest (all three), rdr.h (gopt, codgen:
            the symbol of the symbol table file); included by the wrappers
z8000/      what is machine-dependent and shared: macdefs (all three), mac2defs (codgen: the registers)
cpp/        the preprocessor (/lib/cpp)
cparse/     pass 1 (/lib/cparse, /lib/scparse): the files ...1.c, mfile1; comm1.c and optim1.c are the wrappers
gopt/       pass 2, the global optimizer (/lib/gopt): the files ...2.c, mfile2.h; comm2.c and rdr2.c are the wrappers
codgen/     pass 3 (/lib/codgen, /lib/scodgen): the files ...3.c, mfile3; comm3.c, optim3.c and rdr3.c
            are the wrappers
popt/       the peephole optimizer (/lib/popt, /lib/spopt): z20.c ... z23.c
```

- A wrapper has the SCCS line of its own (comm3.c 2.1) and includes the unit, as
  comm1.c and comm2.c of System III include common: `#include "../mip/common"`; the pass headers include
  `../z8000/macdefs` and `../mip/manifest`. Relative paths, not -I: two more -I options overflow the command buffer
  of cc (the issues labelled prog:cc). A copy of a pass needs mip/ and z8000/ too.
- A pass has one header, as in System III: mfile1 (cparse), mfile2.h (gopt, the name of the original), mfile3 (codgen); it includes macdefs, manifest
  and holds what the modules of the pass share. A module declares what only it uses; functions that return
  int are not declared.
- A unit that passes share is one file. What only one pass has as a whole function is in its wrapper (argsize, getmem, mapnm, the
  areas of gopt); a difference inside a function stands under the macro of the pass, defined in its header: PASS1 (cparse, mfile1),
  PASS2 (gopt, mfile2.h), PASS3 (codgen, mfile3). The declarations a pass needs beyond its headers are in its wrapper.
- compare/NAME is named by the program (compare/scodgen ...), the host ports are in host/cc with the same cut.
