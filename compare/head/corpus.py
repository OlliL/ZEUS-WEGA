"""Corpus of head (host/recon/corpusrun.py): /usr/bin/head (src/common/cmd/head.c: 3BSD head.c with the WEGA sccsid, ccvm), on the cases of
compare/head/tests.txt (host/recon/casefile.py): the man page (head.1) and the paths of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'head'
ORIG = 'usr/bin/head'
PROG = 'head'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30
RC_UNDEFINED = True   # main ends without exit (3BSD): the status is a register left over


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'head')
