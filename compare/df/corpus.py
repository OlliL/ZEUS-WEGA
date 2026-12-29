"""Corpus of df (host/recon/corpusrun.py): the original /bin/df against the build (src/common/cmd/df.c as ZEUS 3.21 has
it, 1.7), on the cases of compare/df/tests.txt (host/recon/casefile.py): the options, an unknown option, /etc/mnttab, file systems."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'df'
ORIG = 'bin/df'
PROG = 'df'
CANDIDATES = {'wega': 'src/common/cmd/df'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'df')
