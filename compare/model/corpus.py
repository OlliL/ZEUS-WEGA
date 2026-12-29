"""Corpus of model of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/model against the shipped build of src/zeus/cmd/model.c, on the cases of
compare/model/tests.txt (host/recon/casefile.py). The switch of the CPU board and the drive come from "machine: board"."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'model'
ORIG = 'etc/model'
PROG = 'model'
CANDIDATES = {'wega': 'src/zeus/cmd/model'}
SYSTEMS = ('zeus',)
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'model', prefix=['machine: user 0 0'])
