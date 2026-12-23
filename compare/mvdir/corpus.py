"""Corpus of mvdir (host/recon/corpusrun.py): the original script /etc/mvdir against src/common/cmd/mvdir.sh, at its place in the tree
(INSTALLED: the layer over ROOT of each case), on the cases of compare/mvdir/tests.txt (host/recon/casefile.py). The script
runs the original /etc/link and /etc/unlink (the links of directories: host/z8k-emu/dirlink.c) as
the super-user, which link needs for a directory. mv (compare/mv) has the program's own mvdir code and the set-user-id case."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mvdir'
ORIG = 'etc/mvdir'
PROG = 'mvdir'
CANDIDATES = {'wega': 'src/common/cmd/mvdir.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/mvdir', prefix=['machine: user 0 0', 'machine: time 600000000'])
