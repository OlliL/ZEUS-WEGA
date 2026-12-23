"""Corpus of the encryption of ed (-x, X; #ifdef WEGA in ed.c): the original /bin/ed of WEGA 3.1 against the build. ZEUS 3.21 has the ed
without it, so these cases are not in compare/ed, whose original is that of ZEUS. The cases: compare/edcrypt/tests.txt
(host/recon/casefile.py)."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'edcrypt'
ORIG = 'bin/ed'
PROG = 'ed'
CANDIDATES = {'wega': 'src/common/cmd/ed/ed'}
SYSTEMS = ('wega',)	# the program is not ZEUS's yet (host/OPEN_ZEUS)
INSTALLED = True	# called from a shell: behind a pipe ed goes on after an error
ROOT_WRITES = ['usr/lib/makekey']	# the case crypt-no-key
TIMEOUT = 60
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'ed f\nstdin: t.in')
