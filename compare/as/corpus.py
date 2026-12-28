"""Corpus of as (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402

NAME = 'as'
ORIG = 'bin/as'
PROG = 'as'
CANDIDATES = {'host': 'host/PLZ/z8000/plzasm/plzasmz8000'}
NATIVE_NA = ['ovl_*']	# not for a native program
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ENV = {'TZ': None}	# no zone: as prints no time, and the size of the environment moves the stack the cases of nest.txt overflow
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG)
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'as -u -o t.o t.s', first='t.s')
