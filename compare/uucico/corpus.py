"""Corpus of uucico (host/recon/corpusrun.py): the original /usr/lib/uucp/uucico against the build (src/common/cmd/uucp: 3BSD
cico.c and the uucp modules with the changes of WEGA, shipped cc, /lib/libc.a), at its place in the tree (INSTALLED), on
the cases of compare/uucico/tests.txt (host/recon/casefile.py). The cases: the flags, the
status check of a system, calls over a line (machine: line) to the uucico of a second WEGA, in both directions (the program under
test calls, or is called and stays on the line two seconds longer, so that the other side ends by itself), logins and packets made by hand."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uucico'
ORIG = 'usr/lib/uucp/uucico'
PROG = 'uucico'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uucico'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True
TIMEOUT = 120
ROOT_WRITES = ['usr/spool/', 'usr/lib/uucp/', 'usr/work/', 'usr/hans/', 'etc/', 'tmp/']

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids', 'machine: pace 10 3']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uucico', prefix=PRE)
