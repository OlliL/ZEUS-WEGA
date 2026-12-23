"""Corpus of uuname (host/recon/corpusrun.py): the original /bin/uuname of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uuname/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uuname'
ORIG = 'bin/uuname'
PROG = 'uuname'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uuname'}
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uuname')
