"""Corpus of libc (host/recon/corpusrun.py): /lib/libc.a and /lib/slibc.a. Every program of compare/libc/test is compiled and linked by cc and by scc and run
(casefile.library); what it expects comes from the man pages (3), (2) and the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libc'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 20


def generate(g):
    return casefile.library(g, os.path.join(HERE, 'test'))
