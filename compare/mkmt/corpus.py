"""Corpus of mkmt (host/recon/corpusrun.py): the csh script /etc/mkmt of ZEUS 3.21 (src/zeus/cmd/mkmt.sh: the devices of the nine track tape) on the
cases of compare/mkmt/tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mkmt'
ORIG = 'etc/mkmt'
PROG = 'mkmt'
CANDIDATES = {'wega': 'src/zeus/cmd/mkmt.sh'}
SYSTEMS = ('zeus',)	# only ZEUS has the nine track tape
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/mkmt', prefix=['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console'])
