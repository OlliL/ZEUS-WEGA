"""Corpus of adduser (host/recon/corpusrun.py): the original csh script /etc/adduser against src/common/cmd/adduser.sh, at its place in the tree
(INSTALLED), on the cases of compare/adduser/tests.txt. /etc/whois is empty (ZEUS 3.21 has none), /etc/passwd and /etc/group are copies of the tree's files in the layer
(ROOT_COPY), the home directories and the mail files are made in the layer (usr/...); the console is the terminal (passwd asks twice for
the password on it): the answers of the operator, the password at the end, are the standard input. The process numbers of the guest are
fixed (machine: pids), since passwd makes its salt of the process number and the time (machine: time is fixed)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'tools'))
import casefile  # noqa: E402
import paths  # noqa: E402

NAME = 'adduser'
VERSION = '3.21'
ORIG = 'etc/adduser'
PROG = 'adduser'
CANDIDATES = {'wega': 'src/common/cmd/adduser.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
INSTALLED = True
COMPANIONS = {'orig': {'etc/adduser': os.path.join(paths.ZEUS_ROOT, 'etc/adduser')}}	# in the layer too: case user sets its mode
ROOT_COPY = ['etc/passwd', 'etc/group']
TIMEOUT = 120
ROOT_WRITES = ['etc/opasswd', 'usr/home/', 'usr/spool/mail/']	# what the program writes into the tree: passwd's copy of the old file, the home directory and the mail file of the new user
PRE = ['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console',
       'host: mkdir -p $Z8K_OVERLAY/tmp $Z8K_OVERLAY/usr/spool/mail $Z8K_OVERLAY/usr/home $Z8K_OVERLAY/etc; : > $Z8K_OVERLAY/etc/whois']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/adduser', prefix=PRE)
