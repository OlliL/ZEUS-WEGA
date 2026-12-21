"""Corpus of init (host/recon/corpusrun.py): the original /etc/init against the build (src/common/cmd/init.c: System III init.c
as WEGA changed it, with ttytype.c and the termcap of libtermlib, ccv1, libc-v16.a), on the cases of compare/init/tests.txt (host/recon/casefile.py): init as an
ordinary process (a new state for the running one) and as process 1: states, rc, the lines of /etc/inittab, the shells on the console."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'init'
ORIG = 'etc/init'
PROG = 'init'
CANDIDATES = {'wega': 'src/common/cmd/init'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True
ROOT_WRITES = ['etc/inittab', 'bin/sh']
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'init')
