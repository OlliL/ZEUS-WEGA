"""Corpus of ff of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/ff against the shipped build of src/common/cmd/ff.c, on the cases of
compare/ff/tests.txt (host/recon/casefile.py). WEGA 3.1 has no ff, it gets this one. The prefix is that of dump (host/recon/dumppre.py): the file system
/dev/rz with /a, /dir/b, /dir/sub/c, /big."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'ff'
ORIG = 'etc/ff'
PROG = 'ff'
CANDIDATES = {'wega': 'src/common/cmd/ff'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ff', prefix=dumppre.pre())
