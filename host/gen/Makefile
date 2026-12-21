# gen: the programs that the Makefiles of src build and run themselves ($(RUN) ./NAME), built for the host (hrun of
# ../release/hbin.sh runs these instead of the WEGA programs under the emulator). Each writes what the WEGA program
# writes: the ints, longs and pointers of the Z8000 (2, 4, 2 bytes, big-endian) where its files hold them.
# Sources: the programs of src (port rules: ../HANDOFF_wega_disasm.md):
#   proc        ../../src/common/cmd/awk/proc.c (with awktoken.c, token.c of awk): proctab.c of awk
#   spellin     ../../src/common/cmd/spell/spellin.c (spell.h): the hash tables of /usr/dict
#   symcut      ../../src/common/cmd/zmenu/symcut.c: the symbol tables of zmenu and zmprint
#   mkstr, xstr ../../src/common/cmd/mkstr.c, xstr.c: the strings of ex
#   ovsplit     ../../src/common/cmd/plz/asm/ovsplit.c: the overlays of as and plzcg
#   mtab, mign  ../../src/common/cmd/cref/mtab.c, mign.c: ctab and cign of cref
#   suftabmake  ../../src/common/cmd/text/roff.d/suftabmake.c (suftab.c): suftab of nroff
#   bldtab      ../../src/common/cmd/text/roff.d/bldtab.c: nrtab.dt, rqtab.dt of nroff
#   maketerms   ../../src/common/cmd/text/roff.d/terms.d/maketerms.c: the terminal tables of nroff; its tables made by
#               mktabs.py from the tab*.c of terms.d (the strings laid out as by the compiler of WEGA, issue #575)
#   fsepar      ../../src/wega/cmd/fse/fsepar.c (fsetab.h, wtermcap.c: termcap.c of the termlib): the parameters of fse
#
#   make                 build them

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char
S = ../../src/common/cmd
TERMS = $(S)/text/roff.d/terms.d

PROGS = proc spellin symcut mkstr xstr ovsplit mtab mign suftabmake bldtab maketerms fsepar

all: $(PROGS)

proc: proc.c awktoken.c $(S)/awk/awk.h
	$(HOSTCC) $(CFLAGS) -I$(S)/awk -o $@ proc.c awktoken.c
spellin: spellin.c spell.h
	$(HOSTCC) $(CFLAGS) -Dunix=1 -I. -o $@ spellin.c
symcut mkstr xstr ovsplit:
	$(HOSTCC) $(CFLAGS) -o $@ $@.c
symcut: symcut.c
mkstr: mkstr.c
xstr: xstr.c
ovsplit: ovsplit.c
mtab: mtab.c $(S)/cref/econs.h
	$(HOSTCC) $(CFLAGS) -I$(S)/cref -o $@ mtab.c
mign: mign.c $(S)/cref/mcons.h
	$(HOSTCC) $(CFLAGS) -I$(S)/cref -o $@ mign.c
suftabmake: suftabmake.c suftab.c
	$(HOSTCC) $(CFLAGS) -Dunix=1 -I. -o $@ suftabmake.c
bldtab: bldtab.c $(S)/text/roff.d/tdef.hd
	$(HOSTCC) $(CFLAGS) -Dunix=1 -I$(S)/text/roff.d -o $@ bldtab.c
# one rule with one target for the three files (a rule with several targets would run once for each under make -j)
terms1.c: mktabs.py $(TERMS)/maketerms.c $(TERMS)/terms.hd
	for p in 1 2 3 ; do python3 mktabs.py $(TERMS) $$p terms$$p.c || exit 1 ; done
terms2.c terms3.c: terms1.c
maketerms: maketerms.c terms1.c terms2.c terms3.c
	$(HOSTCC) $(CFLAGS) -Dunix=1 -DPART1 -DPART2 -DPART3 -I$(TERMS) -I. -o $@ maketerms.c
fsepar: fsepar.c fsetab.h wtermcap.c wtermcap.h
	$(HOSTCC) $(CFLAGS) -o $@ fsepar.c wtermcap.c

clean:
	rm -f $(PROGS) terms1.c terms2.c terms3.c mt1 mt2 mt3

.PHONY: all clean
