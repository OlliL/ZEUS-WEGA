"""Corpus of which (host/recon/corpusrun.py): the csh script /usr/bin/which (src/common/cmd/which.csh) on the cases of compare/which/tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'which'
ORIG = 'usr/bin/which'
PROG = 'which'
CANDIDATES = {'wega': 'src/common/cmd/which.csh'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program, it gets this one
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
ENV = {'HOME': '/'}


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'which', prefix=())
