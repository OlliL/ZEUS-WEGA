"""Corpus of dump (host/recon/corpusrun.py): /bin/dump... (src/wega/cmd/dump.c), on the cases
of compare/dump/tests.txt (host/recon/casefile.py): the file system dumped is an image of the case (machine: device rmd4 image:z.img,
/dev/rz, made by host/tools/wegafs.py), the archive a floppy image (drive 1, /dev/dumpdev), /etc/ddate a file of the case in the layer."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'dump'
ORIG = 'etc/dump'
PROG = 'dump'
SYSTEMS = ('wega',)	# WEGA's own program (src/wega)
TIMEOUT = 120

import dumppre  # noqa: E402

RECORD = 22	# struct idates of /etc/ddate: id_name[16], id_incno, a pad byte, id_ddate


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dump', prefix=dumppre.pre())
