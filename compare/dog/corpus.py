"""Corpus of dog (host/recon/corpusrun.py): the original /bin/dog against the build (src/common/cmd/dog.c, written from /bin/dog,
ccv1, libc-v6.a), on the cases of compare/dog/tests.txt (host/recon/casefile.py): short and long files, several files, stdin,
a missing file (the answers come from the standard error, which is no terminal here: 11 lines each)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'dog'
ORIG = 'bin/dog'
PROG = 'dog'
CANDIDATES = {'wega': 'src/common/cmd/dog'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True	# called by its path from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dog')
