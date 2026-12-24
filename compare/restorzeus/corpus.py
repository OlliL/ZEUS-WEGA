"""Corpus of the restor of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/restor against the shipped build of src/zeus/cmd/restor.c,
on the cases of compare/restorzeus/tests.txt (host/recon/casefile.py). WEGA has a restor of its own (compare/restor,
src/wega/cmd/restor.c). The archive arch is made by the original /etc/dump, in the prefix of every case. The change of the tape has
no case: the emulator has no tape."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'restorzeus'
ORIG = 'etc/restor'
PROG = 'restor'
CANDIDATES = {'wega': 'src/zeus/cmd/restor'}
SYSTEMS = ('zeus',)	# the restor of WEGA is another program: compare/restor
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/restor', prefix=dumppre.pre() + ['step: /etc/dump 0f arch /dev/rz'])
