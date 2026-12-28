"""Corpus of mktape of ZEUS 3.21 (host/recon/corpusrun.py): /etc/mktape (src/zeus/cmd/mktape.c), on the cases of
compare/mktape/tests.txt (host/recon/casefile.py). """
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mktape'
ORIG = 'etc/mktape'
PROG = 'mktape'
SYSTEMS = ('zeus',)
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'mktape', prefix=['machine: user 0 0'])
