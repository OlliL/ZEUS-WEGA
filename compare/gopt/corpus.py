"""Corpus of gopt (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import passes  # noqa: E402

NAME = 'gopt'
ORIG = 'lib/gopt'
PROG = 'gopt'
CANDIDATES = {'host': 'host/cc/gopt/gopt'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120
HOST_KNOWN = {x: 'the debug output names the bytes of the tables, whose pointers are longer on the host' for x in ('z1_1_c', 'z1_1_c_seg')}


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\n')
    yield from passes.generate(g, 'sgopt', 'machine: segment0\n')
    # issue #866: a file that cannot be opened: a message with its name, exit status 1
    yield g.case(None, None, "machine: segment0\nstep: gopt -2 -E nix\nexpect: exit 1\nexpect: output contains 'gopt: cannot open nix.S'\n", name='no-file', sources=[])
