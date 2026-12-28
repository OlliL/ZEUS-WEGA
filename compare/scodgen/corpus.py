"""Corpus of scodgen (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import passes  # noqa: E402

NAME = 'scodgen'
ORIG = 'lib/scodgen'
PROG = 'scodgen'
CANDIDATES = {'host': 'host/cc/codgen/scodgen'}
HOST_KNOWN = {x: 'issue #503' for x in ('r_13_c', 'r_11_c', 'z102_145_c', 'z1_235_c', 'z1_2_c', 'z41_375_c', 'z61_19_c', 'z94_364_c')}
HOST_KNOWN['r_21_c'] = 'issue #504'	# after gopt -1: the recursion ends at the stack of the native one, at NRECUR on the host
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\nmachine: pids\n')
