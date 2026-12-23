"""Corpus of accton (host/recon/corpusrun.py): the original /usr/lib/acct/accton against the build (src/common/cmd/acct/accton.c:
System III's with three perror calls, ccv1j, libc-v10), on the cases of compare/accton/tests.txt (host/recon/casefile.py).
/usr/adm/pacct is made by a step of the case (cp into the layer)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'accton'
ORIG = 'usr/lib/acct/accton'
PROG = 'accton'
CANDIDATES = {'wega': 'src/common/cmd/acct/accton'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
ROOT_WRITES = ['usr/adm/pacct']	# the cases make the accounting file
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'accton')
