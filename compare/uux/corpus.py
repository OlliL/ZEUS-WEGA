"""Corpus of uux (host/recon/corpusrun.py): the original /bin/uux against the build (src/common/cmd/uucp: uux.c and its modules of 3BSD with the changes of WEGA,
uucpname.c, uucp.h of 3BSD with UNAME, the shipped cc), on the cases of compare/uux/tests.txt (host/recon/casefile.py):
local and remote commands, files
of each system, redirection, the standard input, the errors (the spool is in the layer, uucico may not call)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uux'
ORIG = 'bin/uux'
PROG = 'uux'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uux'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
ROOT_COPY = ['usr/spool/uucp/remotelines', 'usr/lib/uucp/L.sys']	# its directory in the layer: the lock and log files of uux go there, not into the tree
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'bin/pwd', 'tmp/']	# the spool, the sequence number, the mail, the files the cases copy


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uux', prefix=['machine: pids'])
