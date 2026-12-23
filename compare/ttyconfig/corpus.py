"""Corpus of ttyconfig (host/recon/corpusrun.py): the original /etc/ttyconfig against the build (src/common/cmd/ttyconfig.c:
written from the binary, ccvm, libc.a), on the cases of compare/ttyconfig/tests.txt (host/recon/casefile.py): the options,
the port lists of the board of major 8, the switch between
modem and terminal, and the errors."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ttyconfig'
ORIG = 'etc/ttyconfig'
PROG = 'ttyconfig'
CANDIDATES = {'wega': 'src/common/cmd/ttyconfig'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ttyconfig')
