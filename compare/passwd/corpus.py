"""Corpus of passwd (host/recon/corpusrun.py): the original /bin/passwd against the build (src/common/cmd/passwd.c: System III
passwd.c with the lock of WEGA, ccv1, libc-v4.a), on the cases of compare/passwd/tests.txt (host/recon/casefile.py): a user and
root change a password on the terminal, the rules, the age field, the errors; /etc is in the layer of the case."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'passwd'
ORIG = 'bin/passwd'
PROG = 'passwd'
CANDIDATES = {'wega': 'src/common/cmd/passwd'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60
ROOT_WRITES = ['etc/', 'usr/spool/mail/', 'tmp/']	# the files it replaces, the mail to the members


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'passwd')
