"""Corpus of /usr/lib/learn/tee (host/recon/corpusrun.py): the tee of learn (src/common/cmd/learn/tee.c), with count and fetch of the lesson ftuser,
on the cases of compare/learntee/tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'learntee'
ORIG = 'usr/lib/learn/tee'
PROG = 'tee'
CANDIDATES = {'wega': 'src/common/cmd/learn/teelearn'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program, it gets this one
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
RC_UNDEFINED = True	# main ends without exit


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/learn/tee', prefix=())
