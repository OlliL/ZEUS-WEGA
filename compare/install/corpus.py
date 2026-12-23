"""Corpus of install (host/recon/corpusrun.py): the original script /etc/install against src/common/cmd/install.sh, at its place in the tree
(INSTALLED), on the cases of compare/install/tests.txt. Run as root (chown). The directories it installs into are those of the case
(relative names) or directories of the layer over the tree (usr/bin, ...: the default places it searches with find); the tree itself
is never written."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'install'
ORIG = 'etc/install'
PROG = 'install'
CANDIDATES = {'wega': 'src/common/cmd/install.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
ENV = {'TZ': 'EST5EDT'}	# the times of the cases
INSTALLED = True
TIMEOUT = 300
ROOT_WRITES = ['usr/bin/OLDzzprog']	# what the program writes into the tree: the file it replaces, kept under the name OLD<name> (old-in-default)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/install', prefix=['machine: user 0 0', 'machine: time 600000000'])
