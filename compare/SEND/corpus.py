"""Corpus of SEND (host/recon/corpusrun.py): the original /usr/bin/SEND against the build (src/common/cmd/comm.d), on the cases of
compare/SEND/tests.txt (host/recon/casefile.py): the man page (send.1) and every message of the source (written from the binary)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'SEND'
ORIG = 'usr/bin/SEND'
PROG = 'SEND'
CANDIDATES = {'wega': 'src/common/cmd/comm.d/SEND'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60
INSTALLED = True   # the steps of sh -c call /usr/bin/SEND: the candidate lies there in the layer


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'SEND out 8000 0')
