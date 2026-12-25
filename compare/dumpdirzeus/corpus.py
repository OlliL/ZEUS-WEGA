"""Corpus of dumpdir of ZEUS 3.21 (host/recon/corpusrun.py): the script /etc/dumpdir (src/zeus/cmd/dumpdir.sh), which only names restor (the program
of WEGA: compare/dumpdir)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'dumpdirzeus'
ORIG = 'etc/dumpdir'
PROG = 'dumpdir'
CANDIDATES = {'wega': 'src/zeus/cmd/dumpdir.sh'}
SYSTEMS = ('zeus',)	# WEGA has a program of its own under the name
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/dumpdir', prefix=())
