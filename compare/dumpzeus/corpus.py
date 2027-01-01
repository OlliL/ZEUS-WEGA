"""Corpus of the dump of ZEUS 3.21 (host/recon/corpusrun.py): /etc/dump (src/zeus/cmd/dump.c), on
the cases of compare/dumpzeus/tests.txt (host/recon/casefile.py). WEGA has a dump of its own (compare/dump, src/wega/cmd/dump.c)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'dumpzeus'
ORIG = 'etc/dump'
PROG = 'dump'
SYSTEMS = ('zeus',)	# the dump of WEGA is another program: compare/dump
VERSION = '3.21'
TIMEOUT = 120
RECORD = 22	# struct idates of /etc/ddate: id_name[16], id_incno, a pad byte, id_ddate


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dump', prefix=dumppre.pre())
