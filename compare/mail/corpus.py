"""Corpus of mail (host/recon/corpusrun.py): the original /bin/mail against the build (src/common/cmd/mail.c: System III mail.c
as WEGA changed it, ccvm, libc-v12.a), on the cases of compare/mail/tests.txt (host/recon/casefile.py): the usage,
the box at the terminal with every command of the prompt, sending to users, by forwarding and by uux (a script of the case)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mail'
ORIG = 'bin/mail'
PROG = 'mail'
ALIASES = {'rmail': 'bin/rmail'}
INSTALLED = True	# the steps through sh -c must find the candidate
CANDIDATES = {'wega': 'src/common/cmd/mail'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/mail/', 'tmp/', 'etc/utmp', 'cmd/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'mail')
