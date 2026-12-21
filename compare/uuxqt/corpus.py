"""Corpus of uuxqt (host/recon/corpusrun.py): the original /usr/lib/uucp/uuxqt against the build (src/common/cmd/uucp: 3BSD
uuxqt.c with the changes of WEGA and the uucp modules, shipped cc, /lib/libc.a), at its place in the tree (INSTALLED), on
the cases of compare/uuxqt/tests.txt (host/recon/casefile.py). uuxqt runs the X. files of /usr/spool/uucp whose files are
there, for the commands of /usr/lib/uucp/L-cmd.
Also what it forbids, the mail to the user (here and by uux), the locks."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uuxqt'
ORIG = 'usr/lib/uucp/uuxqt'
PROG = 'uuxqt'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uuxqt'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uuxqt', prefix=PRE)
