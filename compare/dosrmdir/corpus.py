"""Corpus of dosrmdir (host/recon/corpusrun.py): /usr/bin/dosrmdir (doscopy version 1.3,
src/wega/cmd/doscopy/1.3), on the cases of compare/dosrmdir/tests.txt (host/recon/casefile.py). Man page: /usr/man/man1/dos.1.
The floppy of every case: host/recon/dospre.py; the files on it are put there by the original doscp, dosmkdir."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dospre  # noqa: E402

NAME = 'dosrmdir'
ORIG = 'usr/bin/dosrmdir'
PROG = 'dosrmdir'
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dosrmdir', prefix=dospre.PRE)
