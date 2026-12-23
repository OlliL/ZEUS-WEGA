"""Corpus of date (host/recon/corpusrun.py): the original /bin/date against the build (src/common/cmd/date.c: System III date.c as WEGA
changed it, ccv1, libc-v6.a), on the cases of compare/date/tests.txt (host/recon/casefile.py): the output (the emulator's
clock), -u, every format character, a bad format character, the usage, setting the time (no permission as a user)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'date'
ORIG = 'bin/date'
PROG = 'date'
CANDIDATES = {'wega': 'src/common/cmd/date'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'date')
