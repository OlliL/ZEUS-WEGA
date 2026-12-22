# chkout: the chkout of WEGA (qcv(5)) built for the host (it makes the same files as /bin/chkout of WEGA). Sources: chkout.c,
# common.c, chkout.h of ../../src/common/cmd/zsc (port rules: ../HANDOFF_wega_disasm.md; the prototypes in proto.h) with
# -DCHKOUT; wtime.c the clock (CHKOUT_TIME, else the host's) and the ctime of the libc of WEGA (System III: TZ, else EST).
#
#   make                 build ./chkout
#   test                 ../tools/corpus.sh --host chkout

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char

all: chkout

chkout: chkout.c common.c wtime.c chkout.h proto.h
	$(HOSTCC) $(CFLAGS) -DCHKOUT -o $@ chkout.c common.c wtime.c

test: chkout
	sh ../tools/corpus.sh --host chkout

clean:
	rm -f chkout

.PHONY: all test clean
