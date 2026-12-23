"""Corpus of tbl (host/recon/corpusrun.py): the original /usr/bin/tbl against the build (src/common/cmd/text/tbl.d: System III
tbl with the WEGA sccsids; ccvm, /lib/libc.a), on the cases of compare/tbl/tests.txt (host/recon/casefile.py): the man page
(tbl.1), the key letters and options of the format and every message of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'tbl'
ORIG = 'usr/bin/tbl'
PROG = 'tbl'
CANDIDATES = {'wega': 'src/common/cmd/text/tbl.d/tbl'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'tbl')
