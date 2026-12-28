"""Corpus of cpp (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402

NAME = 'cpp'
ORIG = 'lib/cpp'
PROG = 'cpp'
CANDIDATES = {'host': 'host/cc/cpp/cpp'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG)
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), PROG)
