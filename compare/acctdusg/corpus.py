"""Corpus of acctdusg (host/recon/corpusrun.py): the original /usr/lib/acct/acctdusg against the build (src/common/cmd/acct/acctdusg.c:
System III's with the sccsid of ZEUS and NAMESZ 9, ccvm, lib/a.a, the libc of the system), on the cases of compare/acctdusg/tests.txt (host/recon/casefile.py):
acctdusg [-u file] [-p passwd]: file names on stdin, their blocks charged to the owner of the home directory they lie in."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'acctdusg'
ORIG = 'usr/lib/acct/acctdusg'
PROG = 'acctdusg'
CANDIDATES = {'wega': 'src/common/cmd/acct/acctdusg'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'acctdusg')
