"""Corpus of sysgenzeus of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/sysgen against the shipped build of
src/zeus/cmd/sysgen.c, on the cases of compare/sysgenzeus/tests.txt (host/recon/casefile.py). WEGA has a script of
its own under the name (compare/sysgen). The compilers and the loader are scripts of the case (PATH), the link of the real kernel is proven by cmp of /zeus
(src/zeus/uts/Makefile): the cases show the questions, the command line and the messages."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'sysgenzeus'
ORIG = 'etc/sysgen'
PROG = 'sysgen'
CANDIDATES = {'wega': 'src/zeus/cmd/sysgen'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
INSTALLED = True	# sh -c finds the candidate at its place
TIMEOUT = 10	# an answer missing in a case: the original asks without end


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'sysgen', prefix=['machine: user 0 0', 'env: PATH=.:/bin:/usr/bin'])
