"""Corpus of prom (host/recon/corpusrun.py): the original /usr/bin/prom of ZEUS 3.21 against the build (src/common/cmd/prom.c), on the
cases of compare/prom/tests.txt (host/recon/casefile.py). The device is a file of the case (-d)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'prom'
ORIG = 'usr/bin/prom'
PROG = 'prom'
CANDIDATES = {'wega': 'src/common/cmd/prom'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'
INPUT_FILES = ['bin/sync', 'etc/link', 'usr/lib/font/ftB', 'lib/scrt0.o']	# what the cases work on: the original's on both sides


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'prom')
