"""Corpus of icpcntrl of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/icpcntrl against the shipped build of
src/zeus/cmd/icp/icpcntrl.c, on the cases of compare/icpcntrl/tests.txt (host/recon/casefile.py). The emulator has no ICP:
/dev/icp0 is an ordinary file of the case, so the program ends at the latest at its first ioctl."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'icpcntrl'
ORIG = 'etc/icpcntrl'
PROG = 'icpcntrl'
CANDIDATES = {'wega': 'src/zeus/cmd/icp/icpcntrl'}
SYSTEMS = ('zeus',)
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'icpcntrl', prefix=['machine: user 0 0'])
