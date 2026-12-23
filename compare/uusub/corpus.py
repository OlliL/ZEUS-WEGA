"""Corpus of uusub (host/recon/corpusrun.py): the original /usr/lib/uucp/uusub of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uusub/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uusub'
ORIG = 'usr/lib/uucp/uusub'
PROG = 'uusub'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uusub'}
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
ROOT_COPY = ['usr/spool/uucp/remotelines']	# its directory in the layer: the lock and log files of uusub go there, not into the tree
INSTALLED = True	# the steps through sh -c must find the candidate
ENV = {'TZ': 'MEZ-1'}	# set, not used: the programs empty TZ and take the zone of the kernel (-60 and summer time in the emulator); without TZ they write to address 0 (issue #625)
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/uucppublic', 'usr/spool/uucppublic/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uusub', prefix=['machine: pids'])
