"""Corpus of vhm (host/recon/corpusrun.py): the original /usr/games/vhm of ZEUS 3.21 against the build (src/common/cmd/games/vhm.c,
vhm.init.c, vhm.strings.c, written from the binary; ccv0, libcurses-v1, libtermlib-v1, libc-v1), on the cases of
compare/vhm/tests.txt (host/recon/casefile.py). There is no man page: the help text of the game and its messages are the source of
the expectations. vhm draws on a terminal: every case runs on the console of the machine (machine: console), the keys are its
standard input. The word is taken by chance: srand gets the time, which is fixed for each case (machine: time)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'vhm'
ORIG = 'usr/games/vhm'
PROG = 'vhm'
CANDIDATES = {'wega': 'src/common/cmd/games/vhm'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'
TIMEOUT = 20
IN_TMP = True
PRE = ('env: TERM=p8000-A', 'machine: user 5 0', 'machine: console')


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'vhm', prefix=PRE)
