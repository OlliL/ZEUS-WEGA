"""Corpus of format (host/recon/corpusrun.py): the original /bin/format against the shipped build (version 1.5, the one the
build makes: src/wega/cmd/format/Makefile), on the cases of compare/format/tests.txt (host/recon/casefile.py): the console and the
8-bit part behind /dev/ud (host/z8k-emu/models/ud8.py: the requests F, V, C of K.BLK.S on the image files of the
drives)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'format'
ORIG = 'bin/format'
PROG = 'format'
CANDIDATES = {'wega': 'src/wega/cmd/format/1.5/format'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'format')
