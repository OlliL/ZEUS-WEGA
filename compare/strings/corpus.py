"""Corpus of strings (host/recon/corpusrun.py): the original /usr/bin/strings against the build (src/common/cmd/strings.c: 3BSD strings.c for s.out, ccvm), on the cases of
compare/strings/tests.txt (host/recon/casefile.py): the man page (strings.1) and the paths of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'strings'
ORIG = 'usr/bin/strings'
PROG = 'strings'
CANDIDATES = {'wega': 'src/common/cmd/strings'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['usr/bin/whoami', 'usr/bin/neqn']	# what the cases work on: the original's on both sides
TIMEOUT = 30
RC_UNDEFINED = True   # main ends without exit (3BSD)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'strings')
