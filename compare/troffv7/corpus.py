"""Corpus of troffv7 (host/recon/corpusrun.py): /usr/bin/troffv7 (src/common/cmd/text/roffv7.d: V7 troff
with the WEGA sccsids and changes; ccvm), on the cases of compare/troffv7/tests.txt (host/recon/casefile.py): the requests of the
manual (NROFF/TROFF User's Manual), the options and the messages of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'troffv7'
ORIG = 'usr/bin/troffv7'
PROG = 'troffv7'
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'troffv7')
