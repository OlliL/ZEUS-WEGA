"""Corpus of libl and liby (host/recon/corpusrun.py): /lib/libl.a, /lib/liby.a, /lib/slibl.a, /lib/sliby.a: scanners and parsers made by lex and yacc of the system, linked
with -ll and -ly by cc and by scc, on the cases of compare/libl/tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libl'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'cc')
