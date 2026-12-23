"""Corpus of leave (host/recon/corpusrun.py): the original /usr/bin/leave of ZEUS 3.21 against the build (src/common/cmd/leave.c), on the
cases of compare/leave/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'leave'
ORIG = 'usr/bin/leave'
PROG = 'leave'
CANDIDATES = {'wega': 'src/common/cmd/leave'}
SYSTEM = 'zeus'		# only ZEUS 3.21 has it
INSTALLED = True	# called from a shell
TIMEOUT = 40
ROOT_WRITES = ('etc/utmp',)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'leave')
