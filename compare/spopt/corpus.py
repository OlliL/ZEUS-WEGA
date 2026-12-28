"""Corpus of spopt (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import passes  # noqa: E402

NAME = 'spopt'
ORIG = 'lib/spopt'
PROG = 'spopt'
CANDIDATES = {'host': 'host/cc/popt/spopt'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def normalize(what, data):
    """the size of the core popt reports may differ (`NNK core`)"""
    if isinstance(data, str):
        return re.sub(r'\d+K core', 'K core', data)
    return data


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\nmachine: pids\n')
