# sccs/lib: comobj.a, the modules the SCCS commands share (System III lib/comobj.mk: the same members in the same order),
# those of 05/84 by ccvm (admin, get, prs, rmchg, val of ZEUS 3.21); the commands of 01/83 have ../../../../../old/lib/comobj-v1.a, the
# same sources by v1 with another rdmod.c. The changes against System III (compare/<command>/SYSIII.md name them per command):
#   - no SCCSID line in any module (as in libPW);
#   - dodelt.c doixg, pf_ab.c: alloc (the USXALLOC wrapper of each command) for alloca, which the libc has not, and
#     free() where alloca freed by itself: doixg frees v behind the move; pf_ab frees xp in front of the return test and
#     again at the end (pf_ilist and pf_elist point into that buffer: kept, issue #451);
#   - putline.c xrm: Xcreate = Xiop = 0 (the order of the stores).
#
#   make              comobj.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvm
AR = ar
CFLAGS = -O

OBJ1 = chkid.o chksid.o del_ba.o date_ba.o dodelt.o
OBJ2 = del_ab.o dofile.o dohist.o doie.o dolist.o eqsid.o flushto.o newstats.o
OBJ3 = permiss.o logname.o pf_ab.o date_ab.o rdmod.o setup.o
OBJ4 = sid_ab.o sid_ba.o sidtoser.o sinit.o stats_ab.o
OBJ5 = fmterr.o getline.o putline.o auxf.o

all: comobj.a

comobj.a: $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)
	rm -f comobj.a
	$(AR) r comobj.a $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

clean:
	rm -f comobj.a $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)

.PHONY: all clean
