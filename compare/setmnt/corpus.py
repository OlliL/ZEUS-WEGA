"""Corpus of setmnt (host/recon/corpusrun.py): /etc/setmnt (src/common/cmd/setmnt.c: System III
setmnt.c as WEGA changed it, ccv1, libc-v9.a), on the cases of compare/setmnt/tests.txt (host/recon/casefile.py): the
man page (setmnt.M) and every message, exit status and path of the source; the table /etc/mnttab it writes."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'setmnt'
ORIG = 'etc/setmnt'
PROG = 'setmnt'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60
ROOT_COPY = ['etc/mnttab']	# setmnt writes it anew
NMOUNT, ENTRY = 64, 70	# src/common/cmd/setmnt.c, struct mnttab


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'setmnt')
