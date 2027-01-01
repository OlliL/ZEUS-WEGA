"""Corpus of plzsys (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402

NAME = 'plzsys'
ORIG = 'usr/bin/plzsys'
PROG = 'plzsys'
CANDIDATES = {'host': 'host/PLZ/sys/plzsys'}
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 120
TRACE = re.compile(rb'((?:^|[\r\n])(?: {1,3}\d{1,3}){8}  )\d{5}(?=[\r\n])')


def normalize(what, data):
    """the trace (-X): each line of numbers ends with the address of the code, which depends on the size of the program"""
    return TRACE.sub(rb'\1.....', data) if what.endswith('.X') and isinstance(data, bytes) else data


def generate(g):
    yield from passes.generate(g, PROG)
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'plzsys -l -e t.p', first='t.p')
