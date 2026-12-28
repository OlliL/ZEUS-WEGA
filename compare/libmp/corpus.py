"""Corpus of libmp (host/recon/corpusrun.py): /usr/lib/libmp.a and /usr/lib/slibmp.a. The programs of compare/libmp/test, compiled and linked by cc and by scc and run
(casefile.library)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libmp'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 20


def generate(g):
    return casefile.library(g, os.path.join(HERE, 'test'), '-lmp')
