"""Corpus of uucp (host/recon/corpusrun.py): the original /bin/uucp against the build (src/common/cmd/uucp: uucp.c and logent.c of
3BSD with the changes of WEGA, the modules of uux, the shipped cc), on the cases of compare/uucp/tests.txt
(host/recon/casefile.py): copies here, sending,
receiving, -e (it runs uux), USERFILE, the log, the errors."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uucp'
ORIG = 'bin/uucp'
PROG = 'uucp'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uucp'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
ROOT_COPY = ['usr/spool/uucp/remotelines', 'usr/lib/uucp/L.sys', 'usr/lib/uucp/USERFILE']	# the lock and log files of uucp go to the layer
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uucp', prefix=['machine: pids', 'machine: time 600000000'])
