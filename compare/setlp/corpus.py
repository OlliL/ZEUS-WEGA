"""Corpus of setlp (host/recon/corpusrun.py): the original /etc/setlp against the build (src/common/cmd/setlp.c: written from
the binary, the shipped cc, libc-v12), on the cases of compare/setlp/tests.txt (host/recon/casefile.py): the options, the
errors, the parameters shown and set on a printer of the machine (z8k-emu drv_lp.c)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'setlp'
ORIG = 'etc/setlp'
PROG = 'setlp'
CANDIDATES = {'wega': 'src/common/cmd/setlp'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'setlp')
