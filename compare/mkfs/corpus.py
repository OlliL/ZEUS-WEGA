"""Corpus of mkfs (host/recon/corpusrun.py): the original /etc/mkfs against the build (src/common/cmd/mkfs.c: V7 mkfs.c as WEGA
changed it, the shipped cc, libc.a), on the cases of compare/mkfs/tests.txt (host/recon/casefile.py): every message, exit
status and branch of the source; the image it makes in the case directory (a size, or a prototype file with a boot
program, files, directories, special files)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'mkfs'
ORIG = 'etc/mkfs'
PROG = 'mkfs'
CANDIDATES = {'wega': 'src/common/cmd/mkfs'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'mkfs')
