"""Corpus of objsu (host/recon/corpusrun.py): the original /usr/bin/objsu against the build (src/common/cmd/objsu), on the cases of
compare/objsu/tests.txt (host/recon/casefile.py): the man page (objsu.1) and every message of the source (written from the binary)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'objsu'
ORIG = 'usr/bin/objsu'
PROG = 'objsu'
CANDIDATES = {'wega': 'src/common/cmd/objsu'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['lib/libc.a']	# what the cases work on: the original's on both sides
TIMEOUT = 60
INSTALLED = True   # the steps of sh -c call /usr/bin/objsu: the candidate lies there in the layer


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'objsu')
