"""Corpus of slink (host/recon/corpusrun.py): the original /usr/bin/slink of ZEUS 3.21 against the build (src/common/cmd/slink.c), on the
cases of compare/slink/tests.txt (host/recon/casefile.py). The modules are members of /lib/libc.a."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'slink'
ORIG = 'usr/bin/slink'
PROG = 'slink'
CANDIDATES = {'wega': 'src/common/cmd/slink'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'
INPUT_FILES = ['lib/libc.a', 'bin/sync', 'lib/scrt0.o']	# what the cases work on: the original's on both sides
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'slink',
                             prefix=['machine: pids', 'step: /bin/ar x /lib/libc.a abs.o strlen.o strcpy.o ctype_.o'])
