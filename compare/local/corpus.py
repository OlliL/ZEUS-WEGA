"""Corpus of local (host/recon/corpusrun.py): the original /bin/local of ZEUS 3.21 (local.c 1.3) against the build
(src/common/cmd/remote/local.c), on the cases of compare/local/tests.txt (host/recon/casefile.py). The local system (the partner)
answers on the standard input: the quit request, the logout request (-l). The version 1.5 of WEGA 3.1 with the X request
(a command for the local system) is gone with increment 230: no remote of ZEUS or WEGA answers it."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'local'
ORIG = 'bin/local'
PROG = 'local'
CANDIDATES = {'wega': 'src/common/cmd/remote/local'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'local')
