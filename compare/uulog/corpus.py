"""Corpus of uulog (host/recon/corpusrun.py): the original /bin/uulog against the build (src/common/cmd/uucp: uulog.c and its modules of 3BSD,
uucpname.c, uucp.h of 3BSD with UNAME, the shipped cc), on the cases of compare/uulog/tests.txt (host/recon/casefile.py):
the files LOG.* gathered, the search by user and
system, the locks."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uulog'
ORIG = 'bin/uulog'
PROG = 'uulog'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uulog'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
ROOT_COPY = ['usr/spool/uucp/remotelines']	# its directory in the layer: the lock and log files of uulog go there, not into the tree
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uulog', prefix=['machine: pids'])
