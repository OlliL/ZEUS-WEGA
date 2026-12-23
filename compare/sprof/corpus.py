"""Corpus of sprof (host/recon/corpusrun.py): the original /usr/bin/sprof against the build (src/common/cmd/sprof), on the cases of
compare/sprof/tests.txt (host/recon/casefile.py): the man page (sprof.1) and every message of the source (written from the binary)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'sprof'
ORIG = 'usr/bin/sprof'
PROG = 'sprof'
CANDIDATES = {'wega': 'src/common/cmd/sprof'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['lib/slibc.a', 'bin/sync', 'bin/sld']	# what the cases work on: the original's on both sides
TIMEOUT = 60
INSTALLED = True   # the steps of sh -c call /usr/bin/sprof: the candidate lies there in the layer


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'sprof')
