"""Corpus of greek (host/recon/corpusrun.py): the script /usr/bin/greek (src/common/cmd/text/shells.d/greek.sh) on the cases of compare/greek/tests.txt;
the filters it calls (300, 300s, 450) are those of the tree under test."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'greek'
ORIG = 'usr/bin/greek'
PROG = 'greek'
CANDIDATES = {'wega': 'src/common/cmd/text/shells.d/greek.sh'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program, it gets this one
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'greek', prefix=())
