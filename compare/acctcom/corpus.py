"""Corpus of acctcom (host/recon/corpusrun.py): the original /usr/lib/acct/acctcom against the build (src/common/cmd/acct/acctcom.c:
System III's with the WEGA sccsid and getgrnam, ccv1, lib/a1.a, libc-v4), on the cases of compare/acctcom/tests.txt
(host/recon/casefile.py): the man page (acctcom.1) and every option and message of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'acctcom'
VERSION = '3.21'
ORIG = 'bin/acctcom'
PROG = 'acctcom'
CANDIDATES = {'wega': 'src/common/cmd/acct/acctcom'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'acctcom')
