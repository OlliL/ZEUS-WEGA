"""Corpus of acctwtmp (host/recon/corpusrun.py): the original /usr/lib/acct/acctwtmp against the build (src/common/cmd/acct/acctwtmp.c:
System III's with the WEGA sccsid, ccv1, libc-v10). main ends without exit: the exit status is not compared), on the cases of compare/acctwtmp/tests.txt (host/recon/casefile.py):
acctwtmp [name [line]]: one utmp record (line, name, the current time) to stdout; the clock of the machine is fixed."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'acctwtmp'
ORIG = 'usr/lib/acct/acctwtmp'
PROG = 'acctwtmp'
CANDIDATES = {'wega': 'src/common/cmd/acct/acctwtmp'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
RC_UNDEFINED = True
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'acctwtmp')
