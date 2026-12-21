"""Corpus of remote (host/recon/corpusrun.py): the original /bin/remote against the build (src/common/cmd/remote/remote.c: remote.c
of ZEUS set back to 2.8, ccvm and libc), on the cases of compare/remote/tests.txt (host/recon/casefile.py): the line
database /usr/spool/uucp/remotelines (a file of the layer over the tree, made by the case) without the system asked
for, with a line that cannot be parsed, empty; a connection over a line with a peer (machine: line), also a second WEGA on which
getfile and putfile run."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'remote'
ORIG = 'bin/remote'
PROG = 'remote'
CANDIDATES = {'wega': 'src/common/cmd/remote/remote'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 90
ROOT_WRITES = ['usr/spool/uucp/']
SPOOL = '$Z8K_OVERLAY/usr/spool/uucp'


def after_step(argv, rc, out, err, rd):
    """load: "write(pterm &ack, 1)" (a comma is missing) after the answer n: a byte of the address 1 goes to the terminal, another one
    in another build: taken out"""
    return re.sub(r'(\(y/n\)\?n\r*\n\r*)[^\r\n]?(\r*\n)', r'\1\2', out), err


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'remote',
                             prefix=['machine: pace 10 5', 'host: mkdir -p ' + SPOOL])
