"""Corpus of codgen (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import passes  # noqa: E402

NAME = 'codgen'
ORIG = 'lib/codgen'
PROG = 'codgen'
CANDIDATES = {'host': 'host/cc/codgen/codgen'}
HOST_KNOWN = {x: 'issue #503' for x in ('r_11_c', 'r_21_c', 'z102_145_c', 'z1_2_c', 'z1_235_c', 'z41_375_c', 'z61_19_c', 'z94_364_c', 'z94_278_c')}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\nmachine: pids\n')
