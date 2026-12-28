"""Corpus of libacu (host/recon/corpusrun.py): /usr/lib/libacu.a and /usr/lib/slibacu.a, and dial(3) of the libc, which needs it. Every program of compare/libacu/test is
compiled and linked by cc and by scc and run (casefile.library); what it expects comes from aculib(3), dial(3) and the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libacu'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 20


def generate(g):
    return casefile.library(g, os.path.join(HERE, 'test'), '-lacu')
