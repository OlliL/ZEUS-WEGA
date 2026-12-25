# bootzeus: against the seventh edition and WEGA

`src/zeus/uts/boot`. The base of SYS.c, misc.c, conf.c and of the main lines of boot.c is WEGA's boot program (`src/wega/uts/conf/bsys.c`, `bmisc.c`, `bconf.c`, `boot.c`), of SYS.c the standalone sys.c of the seventh edition.

- SYS.c: 8 files instead of 4; `ioctl`; `getw(fd, &w)` gives back 0 or -1 and the word through a pointer; `_stop` goes back to the start of the program (`_ret`, M.s) instead of the monitor.
- conf.c: five devices (zd, ct, smd, md, mt), a fifth column `ioctl`.
- boot.c: the default program comes from block 0 of the disk that two switches of the CPU board choose (`)zeus`, `)fpp.u.code`); `NAME|MICROCODE` names both; only s.out files, no z.out.
- fppboot.c, fpp.s: the floating point board: is it there, load its microcode, try its instructions. ZEUS only.
- zd.c, smd.c, md.c, mt.c, ct.c: the drivers of the kernel (`../dev`) without interrupts and queues.
