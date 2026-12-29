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
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\nmachine: pids\n')
    # issue #871: a file that cannot be opened: a message with its name, exit status 1
    yield g.case(None, None, "machine: segment0\nhost: : > empty\nstep: scodgen -E nix\nstdin: empty\nexpect: exit 1\nexpect: output contains 'codgen: cannot open nix.S'\n", name='no-file', sources=[])
