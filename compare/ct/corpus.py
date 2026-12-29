"""Corpus of ct (host/recon/corpusrun.py): the original /usr/bin/ct against the build (src/common/cmd/ct), on the cases of
compare/ct/tests.txt (host/recon/casefile.py): the man page (ct.1) and every message and option of the source (System III ct.c with the changes of WEGA, ccv1, oldv7, libc-v9)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ct'
ORIG = 'usr/bin/ct'
PROG = 'ct'
CANDIDATES = {'wega': 'src/common/cmd/ct'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ENV = {'TZ': 'EST5EDT'}	# both systems the same zone
TIMEOUT = 120
ROOT_WRITES = ['etc/utmp', 'usr/adm/', 'usr/spool/uucp/', 'usr/lib/uucp/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ct', prefix=['machine: pace 10'])
