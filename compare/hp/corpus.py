"""Corpus of hp (host/recon/corpusrun.py): /usr/bin/hp (src/common/cmd/hp.c), on the
cases of compare/hp/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'hp'
ORIG = 'usr/bin/hp'
PROG = 'hp'
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'hp', prefix=('env: P=hp',))
