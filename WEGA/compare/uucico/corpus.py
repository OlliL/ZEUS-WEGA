"""Corpus of uucico (host/recon/corpusrun.py): the original /usr/lib/uucp/uucico against the build (src/cmd/uucp: 3BSD
cico.c and the uucp modules with the changes of WEGA, shipped cc, /lib/libc.a), at its place in the tree (INSTALLED), on
the cases of compare/uucico/tests.txt (host/recon/casefile.py). The cases are the flags, the status check of a system, and a call
over a line to the uucico of a second WEGA (machine: line). Not in the corpus yet: the slave as the program tested, -x."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uucico'
ORIG = 'usr/lib/uucp/uucico'
PROG = 'uucico'
CANDIDATES = {'wega': 'src/cmd/uucp/uucico'}
INSTALLED = True
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/lib/uucp/']

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uucico', prefix=PRE)
