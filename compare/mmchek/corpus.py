"""Corpus of mmchek (host/recon/corpusrun.py): /usr/bin/mmchek (src/common/cmd/text/mmchek: System III
chekl.l and chekmain.c; lex, the shipped cc, libl, libc-v8), on the cases of compare/mmchek/tests.txt (host/recon/casefile.py):
the man page (mmchek.1) and every message of chekl.l and chekmain.c."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mmchek'
ORIG = 'usr/bin/mmchek'
PROG = 'mmchek'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'mmchek t.in')
