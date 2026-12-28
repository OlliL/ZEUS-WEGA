"""Corpus of libm (host/recon/corpusrun.py): /lib/libm.a and /lib/slibm.a. Every program of compare/libm/test is compiled and linked by cc and by scc and run
(casefile.library). values.c: every function against values computed elsewhere (Python; the Bessel functions by their integrals); errors.c: errno and the value
of arguments out of range, from the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libm'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 20


def generate(g):
    return casefile.library(g, os.path.join(HERE, 'test'), '-lm')
