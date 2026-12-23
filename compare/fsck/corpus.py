"""Corpus of fsck (host/recon/corpusrun.py): the original /etc/fsck against the build (src/common/cmd/fsck.c: the Plexus fsck.c
as ZEUS 3.21 has it, 1.10), on the cases of compare/fsck/tests.txt (host/recon/casefile.py): file system images
of host/tools/wegafs.py, compared after the run; -f writes /tmp/fsck.err."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'fsck'
ORIG = 'etc/fsck'
PROG = 'fsck'
CANDIDATES = {'wega': 'src/common/cmd/fsck'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60


def after_step(argv, rc, out, err, rd):
    """error(s1, s2, s3, s4) of ints passes the long and the int of "Size check" on as three words: printf finds isize, in the dump
    file (fprintf) also the half of fsize, in what the registers hold: not compared"""
    m = lambda t: re.sub(r'(Size check: fsize )(\d+)( isize )\d+', lambda x: x[1] + (x[2] if int(x[2]) < 1000000 else '#') + x[3] + '#', t)
    n = lambda t: m(t).replace('***** BOOT WEGA (', '***** BOOT ZEUS (')	# the name of the system: the shipped build is WEGA
    return n(out), n(err)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'fsck')
