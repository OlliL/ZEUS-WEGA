# ex: ex/vi 2.13 (Berkeley, from the Plexus tree cmd/plx/ex) with the edits of WEGA (compare/ex/findings.json); ex_subr.c has
# "File not found" for the error number 2, as the WEGA root has it.
#
# The build follows vi.mk of Plexus, with WEGA's step between the compiler and cas (shrink.sh: the jp stub tables and the @fp
# operands). For each source, in the order of the objects: mkstr takes the strings of the error messages out (into
# ex2.13strings, made first over all sources, so the offsets are those of one run in this order), the preprocessed source (zNAME.c)
# goes through xstr (the shared strings, collected in the file strings, in this order): the files yNAME.c (target texts). Each of them is
# compiled by its own rule: the compiler writes yNAME.s, shrink.sh changes it, the old cas makes the object (ccv0a -c: the driver runs /lib/old/cas, D17 of old/OLDCC.md; the call and
# jump forms of /bin/ex need it). The compiler is v0a (ccv0a: v0 with OLD_D3AW, old/OLDCC.md); the libraries
# linked in is of v0 (ccv0; libc-v23.a), the libtermlib that of the system. Then xstr writes xs.c with the strings (strings.o). mkstr (../mkstr.c) and xstr
# (../xstr.c) are programs of the WEGA system that make runs itself: RUN is "wrun" under the emulator, empty on WEGA.
# exdebug.c and exdebug2.c are not compiled: texts of old debugging code in the strings of ZEUS 3.21, read by xstr. version.c is the SCCS line.
# printf.c is WEGA's printf (printf and doprnt of the libc of the time printing by putchar), not pprintf.c of Plexus.
#
# ex2.13preserve: expreserve.c of Plexus with the WEGA sccsid; ccv0p without -O (the original has the frames and jumps of
# codgen alone), the old cas, libc-v11.
#
#   make                       ex, ex2.13strings and ex2.13preserve
#   make install PREFIX=dir    install dir/bin/ex (links edit, vi, view), dir/lib/ex2.13strings, dir/usr/lib/ex2.13preserve

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CCV0 = ccv0
CCV0A = ccv0a
CCV0P = ccv0p
PLZ = -:a-H
LD = ldvw
PREFIX = /
STRIP = strip
VERSION = 2.13
OPTIONS = -DZCMD -DZZCMD -DRDONLY -DWRAPMGN -DOPENCODE -DLISPCODE -DTAGSCODE -DCRNL -DSOFTTABS -DCHDIR -DBEEHIVE -DUCVISUAL
CFLAGS = -O
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
TERMLIB = ../../lib/libtermlib/build/nonseg/libtermlib.a
LIBC_V11 = ../../../../old/lib/libc-v11.a
LIBC_V23 = ../../../../old/lib/libc-v23.a
LIBC_V18 = ../../../../old/lib/libc-v18.a
OLDV7 = -I../../../../old/head/oldv7
SRCS = ex ex_addr ex_cmds ex_cmds2 ex_cmdsub ex_data ex_get ex_io ex_put ex_re ex_set ex_subr ex_temp ex_tty ex_unix ex_v ex_vadj ex_vget \
	ex_vmain ex_voper ex_vops ex_vops2 ex_vops3 ex_vput ex_vwind printf
CFILES = ex.c ex_addr.c ex_cmds.c ex_cmds2.c ex_cmdsub.c ex_data.c ex_get.c ex_io.c ex_put.c ex_re.c ex_set.c ex_subr.c \
	ex_temp.c ex_tty.c ex_unix.c ex_v.c ex_vadj.c ex_vget.c ex_vmain.c ex_voper.c ex_vops.c ex_vops2.c ex_vops3.c ex_vput.c ex_vwind.c printf.c
OBJS = ex.o ex_addr.o ex_cmds.o ex_cmds2.o ex_cmdsub.o ex_data.o ex_get.o ex_io.o ex_put.o ex_re.o ex_set.o ex_subr.o \
	ex_temp.o ex_tty.o ex_unix.o ex_v.o ex_vadj.o ex_vget.o ex_vmain.o ex_voper.o ex_vops.o ex_vops2.o ex_vops3.o ex_vput.o ex_vwind.o printf.o
ZFILES = zex.c zex_addr.c zex_cmds.c zex_cmds2.c zex_cmdsub.c zex_data.c zex_get.c zex_io.c zex_put.c zex_re.c zex_set.c zex_subr.c \
	zex_temp.c zex_tty.c zex_unix.c zex_v.c zex_vadj.c zex_vget.c zex_vmain.c zex_voper.c zex_vops.c zex_vops2.c zex_vops3.c zex_vput.c \
	zex_vwind.c zprintf.c
HFILES = ex.h ex_argv.h ex_re.h ex_temp.h ex_tty.h ex_tune.h ex_vars.h ex_vis.h

all: ex ex$(VERSION)strings ex$(VERSION)preserve ex$(VERSION)recover

mkstr: ../mkstr.c
	$(CC) -O $(SHIP) -o mkstr $(INC) ../mkstr.c

# xstr: the tool of this build (its output counts, not its bytes); /usr/bin/xstr is built in ../Makefile (ccv0p)
xstr: ../xstr.c
	$(CCV0A) -O $(SHIP) -o xstr $(INC) ../xstr.c

ex$(VERSION)strings: mkstr $(CFILES)
	rm -f ex$(VERSION)strings
	for f in $(SRCS) ; do $(RUN) ./mkstr - ex$(VERSION)strings x $$f.c || exit 1 ; done
	rm -f xex.c xex_addr.c xex_cmds.c xex_cmds2.c xex_cmdsub.c xex_data.c xex_get.c xex_io.c xex_put.c xex_re.c xex_set.c xex_subr.c xex_temp.c xex_tty.c xex_unix.c xex_v.c xex_vadj.c xex_vget.c xex_vmain.c xex_voper.c xex_vops.c xex_vops2.c xex_vops3.c xex_vput.c xex_vwind.c xprintf.c

# zNAME.c: the source without its messages (mkstr: all of them stand in ex2.13strings already) and through the preprocessor
zex.c: ex.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex.c > xex.i
	mv xex.i zex.c ; rm -f xex.c

zex_addr.c: ex_addr.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_addr.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_addr.c > xex_addr.i
	mv xex_addr.i zex_addr.c ; rm -f xex_addr.c

zex_cmds.c: ex_cmds.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_cmds.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_cmds.c > xex_cmds.i
	mv xex_cmds.i zex_cmds.c ; rm -f xex_cmds.c

zex_cmds2.c: ex_cmds2.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_cmds2.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_cmds2.c > xex_cmds2.i
	mv xex_cmds2.i zex_cmds2.c ; rm -f xex_cmds2.c

zex_cmdsub.c: ex_cmdsub.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_cmdsub.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_cmdsub.c > xex_cmdsub.i
	mv xex_cmdsub.i zex_cmdsub.c ; rm -f xex_cmdsub.c

zex_data.c: ex_data.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_data.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_data.c > xex_data.i
	mv xex_data.i zex_data.c ; rm -f xex_data.c

zex_get.c: ex_get.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_get.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_get.c > xex_get.i
	mv xex_get.i zex_get.c ; rm -f xex_get.c

zex_io.c: ex_io.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_io.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_io.c > xex_io.i
	mv xex_io.i zex_io.c ; rm -f xex_io.c

zex_put.c: ex_put.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_put.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_put.c > xex_put.i
	mv xex_put.i zex_put.c ; rm -f xex_put.c

zex_re.c: ex_re.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_re.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_re.c > xex_re.i
	mv xex_re.i zex_re.c ; rm -f xex_re.c

zex_set.c: ex_set.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_set.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_set.c > xex_set.i
	mv xex_set.i zex_set.c ; rm -f xex_set.c

zex_subr.c: ex_subr.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_subr.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_subr.c > xex_subr.i
	mv xex_subr.i zex_subr.c ; rm -f xex_subr.c

zex_temp.c: ex_temp.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_temp.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_temp.c > xex_temp.i
	mv xex_temp.i zex_temp.c ; rm -f xex_temp.c

zex_tty.c: ex_tty.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_tty.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_tty.c > xex_tty.i
	mv xex_tty.i zex_tty.c ; rm -f xex_tty.c

zex_unix.c: ex_unix.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_unix.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_unix.c > xex_unix.i
	mv xex_unix.i zex_unix.c ; rm -f xex_unix.c

zex_v.c: ex_v.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_v.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_v.c > xex_v.i
	mv xex_v.i zex_v.c ; rm -f xex_v.c

zex_vadj.c: ex_vadj.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vadj.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vadj.c > xex_vadj.i
	mv xex_vadj.i zex_vadj.c ; rm -f xex_vadj.c

zex_vget.c: ex_vget.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vget.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vget.c > xex_vget.i
	mv xex_vget.i zex_vget.c ; rm -f xex_vget.c

zex_vmain.c: ex_vmain.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vmain.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vmain.c > xex_vmain.i
	mv xex_vmain.i zex_vmain.c ; rm -f xex_vmain.c

zex_voper.c: ex_voper.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_voper.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_voper.c > xex_voper.i
	mv xex_voper.i zex_voper.c ; rm -f xex_voper.c

zex_vops.c: ex_vops.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vops.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vops.c > xex_vops.i
	mv xex_vops.i zex_vops.c ; rm -f xex_vops.c

zex_vops2.c: ex_vops2.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vops2.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vops2.c > xex_vops2.i
	mv xex_vops2.i zex_vops2.c ; rm -f xex_vops2.c

zex_vops3.c: ex_vops3.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vops3.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vops3.c > xex_vops3.i
	mv xex_vops3.i zex_vops3.c ; rm -f xex_vops3.c

zex_vput.c: ex_vput.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vput.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vput.c > xex_vput.i
	mv xex_vput.i zex_vput.c ; rm -f xex_vput.c

zex_vwind.c: ex_vwind.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x ex_vwind.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xex_vwind.c > xex_vwind.i
	mv xex_vwind.i zex_vwind.c ; rm -f xex_vwind.c

zprintf.c: printf.c mkstr ex$(VERSION)strings $(HFILES)
	$(RUN) ./mkstr - ex$(VERSION)strings x printf.c
	$(CCV0) -E $(CFLAGS) $(OPTIONS) $(INC) xprintf.c > xprintf.i
	mv xprintf.i zprintf.c ; rm -f xprintf.c

# yNAME.c: the source without its strings, what is compiled. One after the other: xstr numbers the strings in the order it sees them. A yNAME.c that
# comes out as before keeps its time, so only the modules that have changed are compiled again.
# Twice over all sources, the second time counts: xstr finds the newest string with the same end first, and /bin/ex of ZEUS 3.21 has its strings
# from a run that began with the strings of all sources and those of exdebug.c ("sh" is the end of a later string, 22 places); exdebug2.c came
# behind that.
# (set +e: make of WEGA runs sh -ce, whose -e also ends at the cmp in the if)
texts: xstr exdebug.c exdebug2.c $(ZFILES)
	rm -f strings
	for f in $(SRCS) ; do $(RUN) ./xstr -c - < z$$f.c || exit 1 ; done
	$(RUN) ./xstr -c - < exdebug.c
	set +e ; for f in $(SRCS) ; do \
		$(RUN) ./xstr -c - < z$$f.c || exit 1 ; \
		if cmp -s x.c y$$f.c ; then rm -f x.c ; else mv x.c y$$f.c ; fi ; \
	done
	$(RUN) ./xstr -c - < exdebug2.c ; rm -f x.c
	touch texts

# a make of its own: it sees the times of the yNAME.c after the run above. The yNAME.c are through cc -E already: no
# $(OPTIONS) there, with them and $(INC) the line for cpp is longer than the 200 bytes cc has for it (cmd in cc.c)
objs: texts shrink.sh
	$(MAKE) $(MAKEARGS) objects CCV0A="$(CCV0A)" CFLAGS="$(CFLAGS)" SHIP="$(SHIP)" RUN="$(RUN)"
	touch objs

objects: $(OBJS) strings.o

ex.o: yex.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex.c
	sh shrink.sh yex.s
	$(CCV0A) -c $(INC) yex.s
	mv yex.o ex.o ; rm -f yex.s

ex_addr.o: yex_addr.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_addr.c
	sh shrink.sh yex_addr.s
	$(CCV0A) -c $(INC) yex_addr.s
	mv yex_addr.o ex_addr.o ; rm -f yex_addr.s

ex_cmds.o: yex_cmds.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_cmds.c
	sh shrink.sh yex_cmds.s
	$(CCV0A) -c $(INC) yex_cmds.s
	mv yex_cmds.o ex_cmds.o ; rm -f yex_cmds.s

ex_cmds2.o: yex_cmds2.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_cmds2.c
	sh shrink.sh yex_cmds2.s
	$(CCV0A) -c $(INC) yex_cmds2.s
	mv yex_cmds2.o ex_cmds2.o ; rm -f yex_cmds2.s

ex_cmdsub.o: yex_cmdsub.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_cmdsub.c
	sh shrink.sh yex_cmdsub.s
	$(CCV0A) -c $(INC) yex_cmdsub.s
	mv yex_cmdsub.o ex_cmdsub.o ; rm -f yex_cmdsub.s

ex_data.o: yex_data.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_data.c
	sh shrink.sh yex_data.s
	$(CCV0A) -c $(INC) yex_data.s
	mv yex_data.o ex_data.o ; rm -f yex_data.s

ex_get.o: yex_get.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_get.c
	sh shrink.sh yex_get.s
	$(CCV0A) -c $(INC) yex_get.s
	mv yex_get.o ex_get.o ; rm -f yex_get.s

ex_io.o: yex_io.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_io.c
	sh shrink.sh yex_io.s
	$(CCV0A) -c $(INC) yex_io.s
	mv yex_io.o ex_io.o ; rm -f yex_io.s

ex_put.o: yex_put.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_put.c
	sh shrink.sh yex_put.s
	$(CCV0A) -c $(INC) yex_put.s
	mv yex_put.o ex_put.o ; rm -f yex_put.s

ex_re.o: yex_re.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_re.c
	sh shrink.sh yex_re.s
	$(CCV0A) -c $(INC) yex_re.s
	mv yex_re.o ex_re.o ; rm -f yex_re.s

ex_set.o: yex_set.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_set.c
	sh shrink.sh yex_set.s
	$(CCV0A) -c $(INC) yex_set.s
	mv yex_set.o ex_set.o ; rm -f yex_set.s

ex_subr.o: yex_subr.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_subr.c
	sh shrink.sh yex_subr.s
	$(CCV0A) -c $(INC) yex_subr.s
	mv yex_subr.o ex_subr.o ; rm -f yex_subr.s

ex_temp.o: yex_temp.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_temp.c
	sh shrink.sh yex_temp.s
	$(CCV0A) -c $(INC) yex_temp.s
	mv yex_temp.o ex_temp.o ; rm -f yex_temp.s

ex_tty.o: yex_tty.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_tty.c
	sh shrink.sh yex_tty.s
	$(CCV0A) -c $(INC) yex_tty.s
	mv yex_tty.o ex_tty.o ; rm -f yex_tty.s

ex_unix.o: yex_unix.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_unix.c
	sh shrink.sh yex_unix.s
	$(CCV0A) -c $(INC) yex_unix.s
	mv yex_unix.o ex_unix.o ; rm -f yex_unix.s

ex_v.o: yex_v.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_v.c
	sh shrink.sh yex_v.s
	$(CCV0A) -c $(INC) yex_v.s
	mv yex_v.o ex_v.o ; rm -f yex_v.s

ex_vadj.o: yex_vadj.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vadj.c
	sh shrink.sh yex_vadj.s
	$(CCV0A) -c $(INC) yex_vadj.s
	mv yex_vadj.o ex_vadj.o ; rm -f yex_vadj.s

ex_vget.o: yex_vget.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vget.c
	sh shrink.sh yex_vget.s
	$(CCV0A) -c $(INC) yex_vget.s
	mv yex_vget.o ex_vget.o ; rm -f yex_vget.s

ex_vmain.o: yex_vmain.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vmain.c
	sh shrink.sh yex_vmain.s
	$(CCV0A) -c $(INC) yex_vmain.s
	mv yex_vmain.o ex_vmain.o ; rm -f yex_vmain.s

ex_voper.o: yex_voper.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_voper.c
	sh shrink.sh yex_voper.s
	$(CCV0A) -c $(INC) yex_voper.s
	mv yex_voper.o ex_voper.o ; rm -f yex_voper.s

ex_vops.o: yex_vops.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vops.c
	sh shrink.sh yex_vops.s
	$(CCV0A) -c $(INC) yex_vops.s
	mv yex_vops.o ex_vops.o ; rm -f yex_vops.s

ex_vops2.o: yex_vops2.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vops2.c
	sh shrink.sh yex_vops2.s
	$(CCV0A) -c $(INC) yex_vops2.s
	mv yex_vops2.o ex_vops2.o ; rm -f yex_vops2.s

ex_vops3.o: yex_vops3.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vops3.c
	sh shrink.sh yex_vops3.s
	$(CCV0A) -c $(INC) yex_vops3.s
	mv yex_vops3.o ex_vops3.o ; rm -f yex_vops3.s

ex_vput.o: yex_vput.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vput.c
	sh shrink.sh yex_vput.s
	$(CCV0A) -c $(INC) yex_vput.s
	mv yex_vput.o ex_vput.o ; rm -f yex_vput.s

ex_vwind.o: yex_vwind.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yex_vwind.c
	sh shrink.sh yex_vwind.s
	$(CCV0A) -c $(INC) yex_vwind.s
	mv yex_vwind.o ex_vwind.o ; rm -f yex_vwind.s

printf.o: yprintf.c shrink.sh
	$(CCV0A) -S $(CFLAGS) $(INC) yprintf.c
	sh shrink.sh yprintf.s
	$(CCV0A) -c $(INC) yprintf.s
	mv yprintf.o printf.o ; rm -f yprintf.s

strings.o: texts
	$(RUN) ./xstr
	$(CCV0A) $(SHIP) -S $(INC) xs.c
	$(CCV0A) -c $(INC) xs.s
	mv xs.o strings.o ; rm -f xs.c xs.s

crt0-ex.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh ex > $@

crt0-ex.o: crt0-ex.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CCV0A) -c $(INC) crt0-ex.s; fi

version.o: version.c
	$(CCV0A) -c $(INC) version.c

exbss.o: exbss.c
	$(CCV0A) $(SHIP) -c $(INC) exbss.c

ex: objs crt0-ex.o exbss.o version.o $(TERMLIB) $(LIBC_V23)
	$(LD) -i -e start -o $@ crt0-ex.o exbss.o ex.o ex_addr.o ex_cmds.o ex_cmds2.o ex_cmdsub.o ex_data.o ex_get.o ex_io.o ex_put.o ex_re.o \
		ex_set.o ex_subr.o ex_temp.o ex_tty.o ex_unix.o ex_v.o ex_vadj.o ex_vget.o ex_vmain.o ex_voper.o ex_vops.o ex_vops2.o \
		ex_vops3.o ex_vput.o ex_vwind.o printf.o strings.o version.o $(TERMLIB) $(LIBC_V23)

# the libraries of the tree are not made here (make shipped: /lib/libc.a, /usr/lib/libtermlib.a)
/lib/libc.a /usr/lib/libtermlib.a:

ex$(VERSION)preserve: crt0-expre.o expreserve.o $(LIBC_V11)
	$(LD) -e start -o $@ crt0-expre.o expreserve.o $(LIBC_V11)

expreserve.o: expreserve.c
	$(CCV0P) $(SHIP) $(OLDV7) -S $(INC) expreserve.c
	$(CCV0P) -c $(INC) expreserve.s ; rm -f expreserve.s

crt0-expre.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh ex$(VERSION)preserve > $@

crt0-expre.o: crt0-expre.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CCV0) -c $(INC) crt0-expre.s; fi

# ex2.13recover: exrecover.c of Plexus with the WEGA sccsid, ccv0p -O (nearest, host/increments/168-usr-lib.md), libc-v18
ex$(VERSION)recover: crt0-exrec.o exrecbss.o exrecover.o $(LIBC_V18)
	$(LD) -e start -o $@ crt0-exrec.o exrecbss.o exrecover.o $(LIBC_V18)

exrecbss.o: exrecbss.c
	$(CCV0A) $(SHIP) -c $(INC) exrecbss.c

exrecover.o: exrecover.c
	$(CCV0P) -O $(SHIP) $(OLDV7) -S $(INC) exrecover.c
	$(CCV0P) $(PLZ) -c $(INC) exrecover.s ; rm -f exrecover.s

crt0-exrec.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh ex$(VERSION)recover > $@

crt0-exrec.o: crt0-exrec.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CCV0P) -c $(INC) crt0-exrec.s; fi

install: ex ex$(VERSION)strings ex$(VERSION)preserve ex$(VERSION)recover
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/lib
	cp ex $(PREFIX)/bin/ex ; $(STRIP) $(PREFIX)/bin/ex
	rm -f $(PREFIX)/bin/edit $(PREFIX)/bin/vi $(PREFIX)/bin/view
	ln $(PREFIX)/bin/ex $(PREFIX)/bin/edit ; ln $(PREFIX)/bin/ex $(PREFIX)/bin/vi ; ln $(PREFIX)/bin/ex $(PREFIX)/bin/view
	cp ex$(VERSION)strings $(PREFIX)/lib/ex$(VERSION)strings ; chmod 644 $(PREFIX)/lib/ex$(VERSION)strings
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp ex$(VERSION)preserve $(PREFIX)/usr/lib/ex$(VERSION)preserve ; $(STRIP) $(PREFIX)/usr/lib/ex$(VERSION)preserve ; chmod 751 $(PREFIX)/usr/lib/ex$(VERSION)preserve
	cp ex$(VERSION)recover $(PREFIX)/usr/lib/ex$(VERSION)recover ; $(STRIP) $(PREFIX)/usr/lib/ex$(VERSION)recover ; chmod 751 $(PREFIX)/usr/lib/ex$(VERSION)recover

clean:
	rm -f mkstr xstr ex ex$(VERSION)strings x.c xex.c xex_addr.c xex_cmds.c xex_cmds2.c xex_cmdsub.c xex_data.c \
		xex_get.c xex_io.c xex_put.c xex_re.c xex_set.c xex_subr.c xex_temp.c xex_tty.c xex_unix.c xex_v.c \
		xex_vadj.c xex_vget.c xex_vmain.c xex_voper.c xex_vops.c xex_vops2.c xex_vops3.c xex_vput.c \
		xex_vwind.c xprintf.c xs.c xs.s strings texts objs crt0-ex.o crt0-expre.o crt0-exrec.o ex.o ex_addr.o \
		ex_cmds.o ex_cmds2.o ex_cmdsub.o ex_data.o ex_get.o ex_io.o ex_put.o ex_re.o ex_set.o ex_subr.o \
		ex_temp.o ex_tty.o ex_unix.o ex_v.o ex_vadj.o ex_vget.o ex_vmain.o ex_voper.o ex_vops.o ex_vops2.o \
		ex_vops3.o ex_vput.o ex_vwind.o exbss.o version.o expreserve.o exrecbss.o exrecover.o printf.o strings.o \
		crt0-ex.s ex$(VERSION)preserve crt0-expre.s expreserve.s ex$(VERSION)recover crt0-exrec.s \
		exrecover.s
	rm -f yex.c yex_addr.c yex_cmds.c yex_cmds2.c yex_cmdsub.c yex_data.c yex_get.c yex_io.c yex_put.c yex_re.c yex_set.c yex_subr.c yex_temp.c \
		yex_tty.c yex_unix.c yex_v.c yex_vadj.c yex_vget.c yex_vmain.c yex_voper.c yex_vops.c yex_vops2.c yex_vops3.c yex_vput.c yex_vwind.c yprintf.c
	rm -f $(ZFILES)
	rm -f xex.i xex_addr.i xex_cmds.i xex_cmds2.i xex_cmdsub.i xex_data.i xex_get.i xex_io.i xex_put.i xex_re.i \
		xex_set.i xex_subr.i xex_temp.i xex_tty.i xex_unix.i xex_v.i xex_vadj.i xex_vget.i xex_vmain.i xex_voper.i \
		xex_vops.i xex_vops2.i xex_vops3.i xex_vput.i xex_vwind.i xprintf.i

.PHONY: all objects install clean
