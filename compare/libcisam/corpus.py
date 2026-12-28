"""Corpus of libcisam (host/recon/corpusrun.py): /usr/lib/libcisam.a and /usr/lib/slibcisam.a. The programs of compare/libcisam/test, compiled and linked by cc and by scc and run
(casefile.library)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libcisam'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 20


def generate(g):
    return casefile.library(g, os.path.join(HERE, 'test'), '-lcisam')
