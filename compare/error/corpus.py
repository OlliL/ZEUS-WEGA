"""Corpus of error (host/recon/corpusrun.py): the original /usr/bin/error against the build (src/common/cmd/error), on the cases of
compare/error/tests.txt (host/recon/casefile.py): the man page (error.1) and every message and option of the source (the 4BSD error with richieccom of 4.1cBSD and unquote of WEGA, ccv1 (errorsubr.c ccv1l), oldv7, libc-v16)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'error'
ORIG = 'usr/bin/error'
PROG = 'error'
CANDIDATES = {'wega': 'src/common/cmd/error/error'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['bin/echo']	# what the cases work on: the original's on both sides
ROOT_WRITES = ['bin/']	# the cases without editors
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'error')
