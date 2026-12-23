"""Corpus of objsu (host/recon/corpusrun.py): the original /usr/bin/objsu against the build (src/common/cmd/objsu), on the cases of
compare/objsu/tests.txt (host/recon/casefile.py): the man page (objsu.1) and every message of the source (written from the binary)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'objsu'
ORIG = 'usr/bin/objsu'
PROG = 'objsu'
CANDIDATES = {'wega': 'src/common/cmd/objsu'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60
INSTALLED = True   # the steps of sh -c call /usr/bin/objsu: the candidate lies there in the layer


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'objsu')
