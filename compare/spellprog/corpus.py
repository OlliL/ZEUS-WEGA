"""Corpus of spellprog (host/recon/corpusrun.py): the original /usr/lib/spell against the build (src/common/cmd/spell/spell.c: V7's
spell.c, ccv0, libc-v1), on the cases of compare/spell/tests.txt (host/recon/casefile.py): the words on stdin, the hash
tables of the WEGA root (/usr/dict/hlista, hlistb, hstop), the flags -v, -x, -b and a table that does not load."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'spellprog'
ORIG = 'usr/lib/spell'
PROG = 'spell'
CANDIDATES = {'wega': 'src/common/cmd/spell/spellprog'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'spell /usr/dict/hlista found')
