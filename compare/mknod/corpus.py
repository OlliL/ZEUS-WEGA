"""Corpus of mknod (host/recon/corpusrun.py): the original /etc/mknod against the build (src/common/cmd/mknod.c: System III mknod.c
as WEGA changed it, ccv1, libc-v9.a), on the cases of compare/mknod/tests.txt (host/recon/casefile.py): the man page
(mknod.M) and every message, exit status and branch of the source; the nodes it makes in the case directory."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mknod'
ORIG = 'etc/mknod'
PROG = 'mknod'
CANDIDATES = {'wega': 'src/common/cmd/mknod'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'mknod')
