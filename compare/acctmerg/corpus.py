"""Corpus of acctmerg (host/recon/corpusrun.py): the original /usr/lib/acct/acctmerg against the build (src/common/cmd/acct/acctmerg.c:
System III's with the WEGA sccsid, ccv1r, libc-v10, lib/a.a; not byte-identical yet), on the cases of compare/acctmerg/tests.txt (host/recon/casefile.py):
acctmerg [-aiptuv] [file ...]: merges tacct records (binary, -i ASCII) by uid; -a ASCII output."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'acctmerg'
ORIG = 'usr/lib/acct/acctmerg'
PROG = 'acctmerg'
CANDIDATES = {'wega': 'src/common/cmd/acct/acctmerg'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
RC_UNDEFINED = True
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'acctmerg')
