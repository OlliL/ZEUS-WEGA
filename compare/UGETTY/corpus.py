"""Corpus of UGETTY (host/recon/corpusrun.py): the original /etc/UGETTY against the build (src/common/cmd/UGETTY: getty without its
output; the byte-identical build is the linked getty patched by src/common/cmd/ugetty.sh, the shipped build getty.c compiled with
-DUGETTY), on the cases of the getty corpus (compare/getty/tests.txt, host/recon/casefile.py; the word getty of its steps
is the program under test here): the output (UGETTY has
none of its own, only /etc/login behind it prints), the exit status and the entries of /etc/utmp and /usr/adm/wtmp."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'UGETTY'
ORIG = 'etc/UGETTY'
PROG = 'getty'
CANDIDATES = {'wega': 'src/common/cmd/UGETTY'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 120
ROOT_WRITES = ['etc/utmp', 'usr/adm/wtmp']	# rmut writes the entry of the line (the tree has neither file)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, '..', 'getty', 'tests.txt'), 'getty')
