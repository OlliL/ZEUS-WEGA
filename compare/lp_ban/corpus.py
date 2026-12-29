"""Corpus of lp_ban (host/recon/corpusrun.py): the original /usr/lib/lp_ban against the build (src/common/cmd/backend: backend.c 2.10 10/02/84 of ZEUS 3.21 with the title page of the spooler (sitefile, a box of FROM/TO/FILE/TIME, the title in big letters)),
at its place in the tree (INSTALLED), on the cases of compare/lp_ban/tests.txt (host/recon/casefile.py). The clock is fixed (the
title page prints the time)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lp_ban'
ORIG = 'usr/lib/lp_ban'
PROG = 'lp_ban'
CANDIDATES = {'wega': 'src/common/cmd/backend/lp_ban'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60

PRE = ['machine: time 600000000']


def normalize(name, data):
    """the name of the system on the title page (#ifdef ZEUS): the build of WEGA against the original of ZEUS"""
    b = isinstance(data, bytes)
    for old, new in (('ZEUS PRINTER SPOOLER', 'wega PRINTER SPOOLER'), ('Zeus LPS', 'wega LPS')):
        data = data.replace(old.encode(), new.encode()) if b else data.replace(old, new)
    return data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/lp_ban', prefix=PRE)
