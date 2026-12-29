# oldlibcvx: the libc of ZEUS 3.21 without its update as an old library (increment 282): ../libc-v26.a, ../slibc-v16.a, byte-identical with
# /lib/libc.a and /lib/slibc.a of ZEUS 3.21. The members are those of WEGA 3.1 (../libc) but for the ones below: their C sources are those of
# ../libc with OLD_VX, the assembler sources (as knows no #ifdef), the headers of the archive and Library.SC stand here (nonseg/, seg/).
# The compilers are those of ../../../src/common/lib/libc: vl, printf and what was built again with it by vw, crypt by vz (its statics in
# the .bss). The stdio.h is ZEUS's (_NFILE 40: data, filbuf, endopen).
#
#   make        ../libc-v26.a, ../slibc-v16.a; after ../libc
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of ZEUS, then the common ones; SRCTOP: the way to src
# from the directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/zeus/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CAS = casvw
AS = as
CFLAGS = -O -DOLD_VX
G = ../../../libc/common/gen
S = ../../../libc/common/stdio

all: ../libc-v26.a ../slibc-v16.a

../libc-v26.a: FORCE
	for f in $(LIBC_MEMBERS) ; do if [ -f ../libc/build/nonseg/$$f ] ; then cp ../libc/build/nonseg/$$f build/nonseg/$$f ; fi ; done
	cd build/nonseg ; rm -f $(VX) $(VXN) ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) -f ../../Makefile V=nonseg CC=ccvl CCZ=ccvw CCW=ccvw CCZC=ccvz CFLAGS="$(CFLAGS)" CAS="$(CAS)" AS="$(AS)" libc.a
	cp build/nonseg/libc.a $@
../slibc-v16.a: FORCE
	for f in $(SLIBC_MEMBERS) ; do if [ -f ../libc/build/seg/$$f ] ; then cp ../libc/build/seg/$$f build/seg/$$f ; fi ; done
	cd build/seg ; rm -f $(VX) $(VXS) ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) -f ../../Makefile V=seg CC=sccvl CCZ=sccvl CCW=sccvw CCZC=sccvz CFLAGS="$(CFLAGS) -DSEG" CAS="$(CAS)" AS="$(AS)" slibc.a
	cp build/seg/slibc.a $@

clean:
	rm -f ../libc-v26.a ../slibc-v16.a
	cd build/nonseg ; rm -f $(LIBC_MEMBERS) libc.a Library.SC
	cd build/seg ; rm -f $(SLIBC_MEMBERS) slibc.a Library.SC

FORCE:

.PHONY: all clean

# the members in the order of the original archives
LIBC_MEMBERS =arhdr.o getgrgid.o getgrnam.o getgrent.o cuserid.o getpass.o getpwnam.o getpwuid.o putpwent.o getpwent.o \
	ctermid.o getopt.o dial.o fgetc.o fputc.o getchar.o putchar.o popen.o fltioc.o freopen.o fgets.o fputs.o getpw.o fseek.o \
	ftell.o rew.o symscan.o readsym.o rdwr.o system.o tmpfile.o tmpnam.o fopen.o fdopen.o scanf.o doscan.o printf.o \
	doprnt.o stfl.o ffltioc.o gets.o getw.o puts.o putw.o ungetc.o atof.o ecvt.o pow10.o filbuf.o setbuf.o strout.o \
	flsbuf.o endopen.o findiop.o clrerr.o data.o __callex.o mcount.o cuexit.o execlp.o execvp.o ctime.o getenv.o \
	getlogin.o perror.o sleep.o ttyslot.o ttyname.o abort.o abs.o atoi.o atol.o bsearch.o cnvt.o decimal.o length.o \
	crypt.o malloc.o errlst.o fakcu.o isatty.o l3.o lsearch.o mktemp.o mon.o nlist.o qsort.o rand.o setret.o \
	ssignal.o stty.o swab.o tell.o ctype_.o index.o rindex.o toupper.o tolower.o strcat.o strncat.o strcmp.o strncmp.o \
	strcpy.o strncpy.o strlen.o strtok.o strchr.o strcspn.o strpbrk.o strrchr.o strspn.o goodmagic.o swap.o a64l.o l64a.o \
	access.o acct.o alarm.o brk.o chdir.o chroot.o chmod.o chown.o close.o creat.o dup.o dup2.o execl.o execle.o execv.o \
	execve.o exit.o fcntl.o fork.o fstat.o ftime.o getgid.o getegid.o getpgrp.o getpid.o getppid.o getuid.o geteuid.o \
	ioctl.o mdmctl.o kill.o lkdata.o link.o lock.o lseek.o mknod.o mount.o nice.o open.o pause.o pipe.o profil.o ptrace.o \
	read.o sptrace.o setgid.o setpgrp.o setuid.o signal.o stat.o stime.o sync.o syscon.o time.o times.o umask.o umount.o uname.o \
	ulimit.o unlink.o unlk.o ustat.o utime.o wait.o write.o cerror.o
SLIBC_MEMBERS =arhdr.o getgrgid.o getopt.o segmon.o ctermid.o cuserid.o getgrnam.o getgrent.o getpass.o getpwnam.o \
	getpwuid.o putpwent.o getpwent.o fgetc.o fputc.o getchar.o putchar.o popen.o fltioc.o freopen.o fgets.o fputs.o \
	getpw.o fseek.o ftell.o rew.o symscan.o readsym.o rdwr.o system.o tmpfile.o tmpnam.o fopen.o fdopen.o scanf.o \
	doscan.o printf.o doprnt.o stfl.o ffltioc.o gets.o getw.o puts.o putw.o ungetc.o atof.o ecvt.o pow10.o filbuf.o \
	setbuf.o strout.o flsbuf.o endopen.o findiop.o clrerr.o data.o __callex.o mcount.o cuexit.o execlp.o execvp.o ctime.o \
	getenv.o getlogin.o perror.o sleep.o ttyslot.o ttyname.o abort.o abs.o atoi.o atol.o bsearch.o cnvt.o decimal.o \
	length.o crypt.o malloc.o errlst.o fakcu.o isatty.o l3.o lsearch.o mktemp.o nlist.o qsort.o rand.o setret.o \
	ssignal.o stty.o strtok.o strchr.o strcspn.o strpbrk.o strrchr.o strspn.o swab.o tell.o ctype_.o index.o rindex.o \
	strcat.o strncat.o strcmp.o strncmp.o strcpy.o strncpy.o strlen.o goodmagic.o swap.o a64l.o l64a.o access.o tolower.o \
	toupper.o dial.o acct.o alarm.o chdir.o chroot.o chmod.o chown.o close.o creat.o dup.o dup2.o execl.o execle.o execv.o \
	execve.o exit.o fcntl.o fork.o fstat.o ftime.o getgid.o getegid.o getpgrp.o getpid.o getppid.o getuid.o geteuid.o \
	ioctl.o mdmctl.o kill.o link.o lkdata.o lock.o lseek.o mknod.o mount.o mkseg.o nice.o open.o pause.o pipe.o profil.o \
	ptrace.o read.o setgid.o setpgrp.o setuid.o sgbrk.o sptrace.o sgstat.o ssgbrk.o signal.o stat.o stime.o sync.o syscon.o time.o \
	times.o umask.o umount.o ulimit.o uname.o unlink.o unlk.o ustat.o utime.o wait.o write.o sprofil.o cerror.o

##################
# the archives (made in build/V)
##################
# the members of ZEUS 3.21: made in every run, as the copies of those of WEGA 3.1 bear their names
# (removed before the make in build/V: for the make of WEGA and ZEUS a copy of the same second as FORCE is up to date)
VX = crypt.o ctime.o data.o dial.o doprnt.o errlst.o filbuf.o malloc.o printf.o syscon.o ulimit.o arhdr.o
VXN = doscan.o endopen.o getgrent.o qsort.o
VXS = sprofil.o

libc.a: $(VX) $(VXN)
	cp ../../$(V)/Library.SC Library.SC
	rm -f libc.a
	sh ../../mkar.sh libc.a $(LIBC_MEMBERS) Library.SC

slibc.a: $(VX) $(VXS)
	cp ../../$(V)/Library.SC Library.SC
	rm -f slibc.a
	sh ../../mkar.sh slibc.a $(SLIBC_MEMBERS) Library.SC

$(VX) $(VXN) $(VXS): FORCE

arhdr.o:
	$(CAS) -u -o arhdr.o ../../$(V)/arhdr.s
syscon.o:
	$(AS) -o syscon.o ../../$(V)/syscon.s
ulimit.o:
	$(AS) -o ulimit.o ../../$(V)/ulimit.s
sprofil.o:
	$(AS) -o sprofil.o ../../$(V)/sprofil.s

crypt.o:
	$(CCZC) $(CFLAGS) -c $(INC) $(G)/crypt.c
ctime.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(G)/ctime.c
dial.o:
	$(CCW) $(CFLAGS) -c $(INC) $(G)/dial.c
errlst.o:
	$(CC) $(CFLAGS) -c $(INC) $(G)/errlst.c
malloc.o:
	$(CC) $(CFLAGS) -c $(INC) $(G)/malloc.c
getgrent.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(G)/getgrent.c
qsort.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(G)/qsort.c
data.o:
	$(CC) $(CFLAGS) -c $(INC) $(S)/data.c
doprnt.o:
	$(CC) $(CFLAGS) -c $(INC) $(S)/doprnt.c
doscan.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(S)/doscan.c
endopen.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(S)/endopen.c
filbuf.o:
	$(CC) $(CFLAGS) -c $(INC) $(S)/filbuf.c
printf.o:
	$(CCZ) $(CFLAGS) -c $(INC) $(S)/printf.c
