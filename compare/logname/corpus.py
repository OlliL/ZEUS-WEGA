"""Corpus of logname (host/recon/corpusrun.py): /usr/bin/logname (src/common/cmd/logname), on the cases of
compare/logname/tests.txt (host/recon/casefile.py): the man page (logname.1) and every message, option and path of the source (System III logname.c with the WEGA message, ccv1, libPW)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'logname'
ORIG = 'usr/bin/logname'
PROG = 'logname'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'logname')
