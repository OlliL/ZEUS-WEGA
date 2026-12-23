"""Corpus of uname (host/recon/corpusrun.py): the original /bin/uname against the build (src/common/cmd/uname, uname.c of System
III with the WEGA sccsid, ccv1, libc-v6.a), on the cases of compare/uname/tests.txt (host/recon/casefile.py): every
option of the source and the usage (the values come from the uname of z8k-emu)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uname'
ORIG = 'bin/uname'
PROG = 'uname'
CANDIDATES = {'wega': 'src/common/cmd/uname'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uname')
