"""Corpus of last (host/recon/corpusrun.py): the original /bin/last of ZEUS 3.21 against the build (src/common/cmd/last.c), on the
cases of compare/last/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'last'
ORIG = 'bin/last'
PROG = 'last'
CANDIDATES = {'wega': 'src/common/cmd/last'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60
ROOT_WRITES = ('usr/adm/wtmp',)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'last', prefix=('machine: time 600000000',))	# an empty file: "begins" with the time of now
