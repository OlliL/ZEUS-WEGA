"""Corpus of login (host/recon/corpusrun.py): the original /bin/login against the build. The cases are the blocks of
compare/login/tests.txt (host/recon/casefile.py: the format; the default step is login), all on the console
(machine: console: ttyname, getpass). Those on `console` end before a user is
logged in (the whole input is read at once there); those on `console tty` log in: utmp, wtmp, the terminal, chroot, the shell."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'login'
ORIG = 'bin/login'
PROG = 'login'
CANDIDATES = {'wega': 'src/common/cmd/login'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
ROOT_WRITES = ['etc/opasswd']	# /bin/passwd, run by login
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'login')
