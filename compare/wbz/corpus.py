"""Corpus of wbz of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/wbz against the shipped build of src/zeus/cmd/wbz.c, on the cases of
compare/wbz/tests.txt (host/recon/casefile.py). """
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'wbz'
ORIG = 'etc/wbz'
PROG = 'wbz'
CANDIDATES = {'wega': 'src/zeus/cmd/wbz'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
TIMEOUT = 15


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'wbz', prefix=['machine: user 0 0'])
