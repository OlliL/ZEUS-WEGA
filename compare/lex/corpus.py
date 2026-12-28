"""Corpus of lex (host/recon/corpusrun.py): /usr/bin/lex (src/common/cmd/lex: System III lex), on the cases of compare/lex/tests.txt (host/recon/casefile.py): specifications with definitions,
character classes, start conditions, trailing context, REJECT-free actions, the options -t -v -n -f -c -r, errors (unknown
option, no input file, bad specification); the output lex.yy.c (or stdout with -t) and the statistics of -v."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lex'
ORIG = 'usr/bin/lex'
PROG = 'lex'
CANDIDATES = {'host': 'host/lex/lex'}


def HOST_ENV(root):
    """the host lex reads its driver /usr/lib/lex/ncform below WEGA_ROOT"""
    return {'WEGA_ROOT': root}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'lex t.in')
