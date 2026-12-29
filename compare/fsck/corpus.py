"""Corpus of fsck (host/recon/corpusrun.py): /etc/fsck (src/common/cmd/fsck.c: the Plexus fsck.c
as ZEUS 3.21 has it, 1.10), on the cases of compare/fsck/tests.txt (host/recon/casefile.py): file system images
of host/tools/wegafs.py, compared after the run; -f writes /tmp/fsck.err."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'fsck'
ORIG = 'etc/fsck'
PROG = 'fsck'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'fsck')
