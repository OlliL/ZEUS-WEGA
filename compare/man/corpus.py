"""Corpus of man (host/recon/corpusrun.py): the original /usr/bin/man against the build (src/common/cmd/man), on the cases of
compare/man/tests.txt (host/recon/casefile.py): the man page (man.1) and every message, option and path of the source (WEGA's own man.c, reconstructed from the binary; the shipped cc, libc-v12)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'man'
ORIG = 'usr/bin/man'
PROG = 'man'
CANDIDATES = {'wega': 'src/common/cmd/man'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
ROOT_WRITES = ['tmp/']	# the formatted pages in /tmp/man
TIMEOUT = 60
RC_UNDEFINED = True   # main of the original ends without exit


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'man')
