"""Corpus of plzcg (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', 'plzsys'))
import plzhost  # noqa: E402

NAME = 'plzcg'
ORIG = 'usr/bin/plzcg'
PROG = 'plzcg'
CANDIDATES = {'host': 'host/PLZ/z8000/plzcg/plzcgz8000'}
host_keep = plzhost.keep	# the C99 port has fixes the native one does not have: which differences are theirs
host_fixed = plzhost.cg_fixed
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 120
TIME = 'machine: time 400000000\nenv: TZ=MET-1MES\n'
HOST_ENV = {'SOURCE_DATE_EPOCH': str(400000000 + 2 * 3600)}	# the date in the listing of the port, UTC: the clock of TIME in its zone (summer time)
NODE = re.compile(rb'(^|[\r\n])[0-9A-F]{4}: ')


def normalize(what, data):
    """the trees (-t): each line begins with the address of its node, which depends on the size of the library"""
    return NODE.sub(rb'\1....: ', data) if what.endswith('.l') and isinstance(data, bytes) else data


def generate(g):
    yield from passes.generate(g, PROG, TIME)
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'plzcg t.z', first='t.p', prefix=('machine: time 400000000', 'env: TZ=MET-1MES'))
