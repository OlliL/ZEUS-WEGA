# oldcomobj: ../comobj-v1.a, the modules the SCCS commands of 01/83 share (../../../src/common/cmd/sccs: bdiff, comb, delta, help,
# unget), by v1 (ccv1; auxf by ccv1l). The sources are those of ../../../src/common/cmd/sccs/lib (the comobj.a of the commands of 05/84),
# but rdmod.c, which is here as it was in 01/83: the queue has a head node of its own (the first addq allocates it,
# pkt->p_q points to it) in place of &pkt->p_q; addq and setkeep test cur and q before they follow q_next; remq frees the
# head when it is the last; the loops of chkix stop at head->q_next, the head node itself (so chkix returns 0 behind
# apply: kept). ZEUS 3.21 went back to the form of System III.
#
#   make              ../comobj-v1.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the old headers; SRCTOP: the way to src
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV1 = ccv1
CCV1L = ccv1l
AR = ar
CFLAGS = -O -I../../head/oldv7
L = $(SRCTOP)/common/cmd/sccs/lib

OBJ1 = chkid.o chksid.o del_ba.o date_ba.o dodelt.o
OBJ2 = del_ab.o dofile.o dohist.o doie.o dolist.o eqsid.o flushto.o newstats.o
OBJ3 = permiss.o logname.o pf_ab.o date_ab.o rdmod.o setup.o
OBJ4 = sid_ab.o sid_ba.o sidtoser.o sinit.o stats_ab.o
OBJ5 = fmterr.o getline.o putline.o auxf.o

all: ../comobj-v1.a

../comobj-v1.a: $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)
	rm -f $@
	$(AR) r $@ $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)

chkid.o: $(L)/chkid.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/chkid.c

chksid.o: $(L)/chksid.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/chksid.c

del_ba.o: $(L)/del_ba.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/del_ba.c

date_ba.o: $(L)/date_ba.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/date_ba.c

dodelt.o: $(L)/dodelt.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/dodelt.c

del_ab.o: $(L)/del_ab.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/del_ab.c

dofile.o: $(L)/dofile.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/dofile.c

dohist.o: $(L)/dohist.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/dohist.c

doie.o: $(L)/doie.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/doie.c

dolist.o: $(L)/dolist.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/dolist.c

eqsid.o: $(L)/eqsid.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/eqsid.c

flushto.o: $(L)/flushto.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/flushto.c

newstats.o: $(L)/newstats.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/newstats.c

permiss.o: $(L)/permiss.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/permiss.c

logname.o: $(L)/logname.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/logname.c

pf_ab.o: $(L)/pf_ab.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/pf_ab.c

date_ab.o: $(L)/date_ab.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/date_ab.c

# includes "../hdr/defines.h": the way there from here
rdmod.o: rdmod.c
	$(CCV1) $(CFLAGS) -I$(L) -c $(INC) rdmod.c

setup.o: $(L)/setup.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/setup.c

sid_ab.o: $(L)/sid_ab.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/sid_ab.c

sid_ba.o: $(L)/sid_ba.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/sid_ba.c

sidtoser.o: $(L)/sidtoser.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/sidtoser.c

sinit.o: $(L)/sinit.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/sinit.c

stats_ab.o: $(L)/stats_ab.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/stats_ab.c

fmterr.o: $(L)/fmterr.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/fmterr.c

getline.o: $(L)/getline.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/getline.c

putline.o: $(L)/putline.c
	$(CCV1) $(CFLAGS) -c $(INC) $(L)/putline.c

# the frame of v1 with the jumps of the popt of v1j (the end of the switch behind the first case): ccv1l
auxf.o: $(L)/auxf.c
	$(CCV1L) $(CFLAGS) -c $(INC) $(L)/auxf.c

clean:
	rm -f ../comobj-v1.a $(OBJ1) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)

.PHONY: all clean
