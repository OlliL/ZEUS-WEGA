"""Corpus of diffh (host/recon/corpusrun.py): the original /usr/lib/diffh against the build (src/common/cmd/diffh.c: System III's
with the changes of WEGA 1.3, ccv1, libc-v4), on the cases of compare/diffh/tests.txt (host/recon/casefile.py): diffh [-b]
file1 file2, the half-hearted diff (exit 1 when the files differ)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'diffh'
ORIG = 'usr/lib/diffh'
PROG = 'diffh'
CANDIDATES = {'wega': 'src/common/cmd/diffh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'diffh')
