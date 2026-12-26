"""Corpus of man (host/recon/corpusrun.py): the original /usr/bin/man against the build (src/common/cmd/man), on the cases of
compare/man/tests.txt (host/recon/casefile.py): the man page (man.1) and every message, option and path of the source (man.c 1.11 of ZEUS 3.21, reconstructed from the binary)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'man'
ORIG = 'usr/bin/man'
PROG = 'man'
CANDIDATES = {'wega': 'src/common/cmd/man'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ROOT_WRITES = ['tmp/', 'usr/man/man1/']	# the formatted pages in /tmp/man, what the cases pack
TIMEOUT = 60
RC_UNDEFINED = True   # main of the original ends without exit


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'man')
