"""Corpus of icpload of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/icpload against the shipped build of
src/zeus/cmd/icp/icpload.c, on the cases of compare/icpload/tests.txt (host/recon/casefile.py). The emulator has no ICP:
/dev/icp0 is an ordinary file of the case, so the program ends at the latest at its first ioctl."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'icpload'
ORIG = 'etc/icpload'
PROG = 'icpload'
CANDIDATES = {'wega': 'src/zeus/cmd/icp/icpload'}
SYSTEMS = ('zeus',)
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'icpload', prefix=['machine: user 0 0'])
