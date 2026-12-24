"""Corpus of vtzset (host/recon/corpusrun.py): the original /usr/bin/vtzset of ZEUS 3.21 against the build (src/common/cmd/vtzset.c), on the
cases of compare/vtzset/tests.txt (host/recon/casefile.py). The output is what the terminal would get."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'vtzset'
ORIG = 'usr/bin/vtzset'
PROG = 'vtzset'
CANDIDATES = {'wega': 'src/common/cmd/vtzset'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'vtzset')
