"""Corpus of uuclean (host/recon/corpusrun.py): the original /usr/lib/uucp/uuclean of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uuclean/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uuclean'
ORIG = 'usr/lib/uucp/uuclean'
PROG = 'uuclean'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uuclean'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ROOT_WRITES = ['usr/spool/mail/']	# -m
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uuclean')
