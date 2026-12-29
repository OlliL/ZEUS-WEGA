"""Corpus of adventure (host/recon/corpusrun.py): the original /usr/games/adventure of ZEUS 3.21 with its files in /usr/games/lib (adventure,
advheader, advsaver) against the build (src/common/cmd/games/adv: the game of 4.1cBSD as ZEUS changed it), on the cases of
compare/adventure/tests.txt (host/recon/casefile.py). The expectations come from the source and the man page adventure(6).
/usr/games/adventure only executes /usr/games/lib/adventure: the candidate needs the whole tree of its system (SHIP_ZEUS), where make
install put the four files. The dwarfs and other chances come from rand; srand gets the time, fixed for each case (machine: time)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'adventure'
ORIG = 'usr/games/adventure'
PROG = 'adventure'
CANDIDATES = {'wega': 'src/common/cmd/games/adv/adventure'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'
TIMEOUT = 20
IN_TMP = True
ROOT_WRITES = ['usr/adm/wtmp']	# date writes the change of the clock there
PRE = ('machine: user 5 0', 'machine: console')


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'adventure', prefix=PRE)
