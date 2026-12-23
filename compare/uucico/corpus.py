"""Corpus of uucico (host/recon/corpusrun.py): the original /usr/lib/uucp/uucico of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uucico/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uucico'
ORIG = 'usr/lib/uucp/uucico'
PROG = 'uucico'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uucico'}
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
INSTALLED = True
ENV = {'TZ': 'MEZ-1'}	# the original empties TZ and takes the zone of the kernel (-60 in the emulator); the build for WEGA keeps TZ
TIMEOUT = 120
ROOT_WRITES = ['usr/spool/', 'usr/lib/uucp/', 'usr/work/', 'usr/hans/', 'etc/', 'tmp/']

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids', 'machine: pace 10 3']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uucico', prefix=PRE)
