"""Corpus of libp (host/recon/corpusrun.py): /usr/lib/libp.a, the PLZ I/O package (src/common/lib/libp), called by a program of PLZ/SYS that plz of the
system compiles and links, on the cases of compare/libp/tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libp'
ORIG = 'usr/bin/plz'
PROG = 'plz'
SYSTEMS = ('wega',)	# ZEUS does not have it
VERSION = '3.3'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), PROG)
