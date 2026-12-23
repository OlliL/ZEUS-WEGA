"""Corpus of getopt (host/recon/corpusrun.py): the original /usr/bin/getopt against the build (src/common/cmd/getopt), on the cases of
compare/getopt/tests.txt (host/recon/casefile.py): the man page (getopt.1) and every message, option and path of the source (System III getopt.c, ccv0; getopt(3) of libc-v1)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'getopt'
ORIG = 'usr/bin/getopt'
PROG = 'getopt'
CANDIDATES = {'wega': 'src/common/cmd/getopt'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'getopt ab:c -a')
