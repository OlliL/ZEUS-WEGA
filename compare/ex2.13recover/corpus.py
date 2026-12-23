"""Corpus of ex2.13recover (host/recon/corpusrun.py): the original /usr/lib/ex2.13recover against the build (src/common/cmd/ex:
exrecover.c of Plexus with the WEGA sccsid, ccv0p, libc-v11), at its place in the tree (INSTALLED), on the cases of
compare/ex2.13recover/tests.txt (host/recon/casefile.py). exrecover lists the editor buffers saved in /usr/preserve (-r)
and writes one of them back to its standard output (DIR NAME, as ex -r and :recover call it); the buffers of the cases are
made by the original ex (:preserve runs the original /usr/lib/ex2.13preserve)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ex2.13recover'
ORIG = 'usr/lib/ex2.13recover'
PROG = 'ex2.13recover'
CANDIDATES = {'wega': 'src/common/cmd/ex/ex2.13recover'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
ROOT_WRITES = ['usr/preserve/', 'usr/spool/mail/', 'tmp/']

PRE = ['machine: time 600000000']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/ex2.13recover', prefix=PRE)
