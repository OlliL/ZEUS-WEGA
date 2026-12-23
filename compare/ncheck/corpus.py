"""Corpus of ncheck (host/recon/corpusrun.py): the original /etc/ncheck against the build (src/common/cmd/ncheck.c: System III
ncheck.c with the WEGA sccsid, the shipped cc, libc.a), on the cases of compare/ncheck/tests.txt (host/recon/casefile.py):
the man page (ncheck.M) and every message, exit status and branch of the source; file systems of host/tools/wegafs.py."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ncheck'
ORIG = 'etc/ncheck'
PROG = 'ncheck'
CANDIDATES = {'wega': 'src/common/cmd/ncheck'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ncheck')
