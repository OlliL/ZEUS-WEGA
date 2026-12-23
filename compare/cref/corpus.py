"""Corpus of cref (host/recon/corpusrun.py): the original /usr/bin/cref against the build (src/common/cmd/cref/cref: dr.c, put.c,
acts.c of System III with the WEGA changes; the shipped cc and libc.a), on the cases of compare/cref/tests.txt
(host/recon/casefile.py): C files cross-referenced with the tables /usr/lib/cref/ctab and cign of the tree, the sort
orders 1 2 3, -l -n -s -u -x, ignore and only files (-i -o), the temporary file (-t), the messages. sort, upost and
crpost are the originals of the tree."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'cref'
ORIG = 'usr/bin/cref'
PROG = 'cref'
CANDIDATES = {'wega': 'src/common/cmd/cref/cref'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 120
RC_UNDEFINED = True	# main and dexit end with exit() without a value: the status is the low byte of the address of tmp[4]
			# (r7), so it moves with the data (the shipped build links /lib/crt0.o without the stamp: 210 against 10)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'cref a.c')
