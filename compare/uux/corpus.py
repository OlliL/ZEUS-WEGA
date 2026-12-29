"""Corpus of uux (host/recon/corpusrun.py): the original /bin/uux of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uux/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uux'
ORIG = 'bin/uux'
PROG = 'uux'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uux'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ROOT_COPY = ['usr/spool/uucp/remotelines', 'usr/lib/uucp/L.sys']	# its directory in the layer: the lock and log files of uux go there, not into the tree
INSTALLED = True	# the steps through sh -c must find the candidate
ENV = {'TZ': 'MEZ-1'}	# set, not used: the programs empty TZ and take the zone of the kernel (-60 and summer time in the emulator); without TZ they write to address 0 (issue #625)
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/uucppublic', 'usr/spool/uucppublic/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uux', prefix=['machine: pids'])
