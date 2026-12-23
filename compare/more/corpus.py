"""Corpus of more (host/recon/corpusrun.py): the original /bin/more (link page) against the build. The cases are the
blocks of compare/more/tests.txt (host/recon/casefile.py: the format; the default step is more a). more
reads its commands from the standard error, which is the terminal of the machine (`console tty`): the keys are typed ahead, a small
terminal of the case (TERMCAP, 8 lines) has readable control strings: <C> clear, <E> erase, <S> <s> standout."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'more'
ORIG = 'bin/more'
PROG = 'more'
INSTALLED = True	# the steps through sh -c must find the candidate
CANDIDATES = {'wega': 'src/common/cmd/more/more'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ALIASES = {'page': 'bin/page'}
ROOT_WRITES = ['usr/lib/more.help']
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'more a')
