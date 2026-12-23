"""Corpus of ct (host/recon/corpusrun.py): the original /usr/bin/ct against the build (src/common/cmd/ct), on the cases of
compare/ct/tests.txt (host/recon/casefile.py): the man page (ct.1) and every message and option of the source (System III ct.c with the changes of WEGA, ccv1, oldv7, libc-v9)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'tools'))
import casefile  # noqa: E402
import paths  # noqa: E402

NAME = 'ct'
ORIG = 'usr/bin/ct'
PROG = 'ct'
CANDIDATES = {'wega': 'src/common/cmd/ct'}
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
ENV = {'TZ': 'EST5EDT'}	# both systems the same zone
TIMEOUT = 120
# getty of ZEUS 3.21 ends when the name is not typed at once (issue #615), a matter of chance here: both sides start that of WEGA 3.1
GETTY = {'etc/getty': os.path.join(paths.WEGA_ROOT, 'etc/getty')}
COMPANIONS = {'orig': GETTY, 'wega': GETTY}
ROOT_WRITES = ['etc/utmp', 'usr/adm/', 'usr/spool/uucp/', 'usr/lib/uucp/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ct', prefix=['machine: pace 10'])
