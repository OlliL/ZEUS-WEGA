"""Corpus of uuxqt (host/recon/corpusrun.py): the original /usr/lib/uucp/uuxqt of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uuxqt/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uuxqt'
ORIG = 'usr/lib/uucp/uuxqt'
PROG = 'uuxqt'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uuxqt'}
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
INSTALLED = True
ENV = {'TZ': 'MEZ-1'}	# the original empties TZ and takes the zone of the kernel (-60 in the emulator); the build for WEGA keeps TZ
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/uucppublic', 'usr/spool/uucppublic/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uuxqt', prefix=PRE)
