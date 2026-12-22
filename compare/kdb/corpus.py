"""Corpus of kdb (host/recon/corpusrun.py): the original /etc/kdb against the build (src/common/cmd/kdb.c: written from the
binary, ccvm, libc-v8) and the memory of the machine, on the cases of compare/kdb/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'kdb'
ORIG = 'etc/kdb'
PROG = 'kdb'
CANDIDATES = {'wega': 'src/common/cmd/kdb'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'kdb')
