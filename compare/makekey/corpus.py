"""Corpus of makekey (host/recon/corpusrun.py): the original /usr/lib/makekey against the build (src/common/cmd/makekey.c: System III
with the WEGA sccsid, ccv0, libc-v1 with crypt 0_2 cut from the original), on the cases of compare/makekey/tests.txt
(host/recon/casefile.py). makekey reads 8 bytes of key and 2 of salt and writes the 13 characters of crypt()."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'makekey'
ORIG = 'usr/lib/makekey'
PROG = 'makekey'
CANDIDATES = {'wega': 'src/common/cmd/makekey'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'makekey')
