"""Corpus of nroffv7 (host/recon/corpusrun.py): the original /usr/bin/nroffv7 against the build (src/common/cmd/text/roffv7.d: V7 troff
with the WEGA sccsids and changes; ccvm), on the cases of compare/nroffv7/tests.txt (host/recon/casefile.py): the requests of the
manual (NROFF/TROFF User's Manual), the options and the messages of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'nroffv7'
ORIG = 'usr/bin/nroffv7'
PROG = 'nroffv7'
CANDIDATES = {'wega': 'src/common/cmd/text/roffv7.d/nroffv7'}
SYSTEMS = ('wega',)	# the program is not ZEUS's yet (host/OPEN_ZEUS)
INPUT_FILES = ['usr/lib/tmac/tmac.an']	# -man works on the original's macros
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'nroffv7')
