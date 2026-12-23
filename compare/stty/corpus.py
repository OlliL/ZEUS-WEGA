"""Corpus of stty (host/recon/corpusrun.py): the original /bin/stty against the build (src/common/cmd/stty, stty.c of System III with the
WEGA tables, the shipped cc, libc-v15), on the cases of compare/stty/tests.txt (host/recon/casefile.py), on the console of the
emulator (machine: console, console keep: the console of the case, what a step sets a later one sees): every mode and speed of
the tables set and the settings printed (-g), from sane and from raw; no argument, -a, the control characters, a shell
with several stty, the messages."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'stty'
ORIG = 'bin/stty'
PROG = 'stty'
INSTALLED = True	# the steps through sh -c must find the candidate
CANDIDATES = {'wega': 'src/common/cmd/stty'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'stty')
