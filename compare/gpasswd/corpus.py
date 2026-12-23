"""Corpus of gpasswd (host/recon/corpusrun.py): the original /bin/gpasswd against the build (src/common/cmd/gpasswd.c, written
from /bin/gpasswd, the shipped cc, libc-v12.a), on the cases of compare/gpasswd/tests.txt (host/recon/casefile.py): a user and
root change the password of a group on the terminal, the mail to its members; /etc is in the layer of the case."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'gpasswd'
ORIG = 'bin/gpasswd'
PROG = 'gpasswd'
CANDIDATES = {'wega': 'src/common/cmd/gpasswd'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60
ROOT_WRITES = ['etc/', 'usr/spool/mail/', 'tmp/']	# the files it replaces, the mail to the members


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'gpasswd')
