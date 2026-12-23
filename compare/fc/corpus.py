"""Corpus of fc (host/recon/corpusrun.py): the original /bin/fc against the build. The cases are the blocks of
compare/fc/tests.txt (host/recon/casefile.py: the format): rudimentary, the paths of src/wega/cmd/fse/fc.c that do not start
fse: the usage, a compilation without errors (/bin/cc) and one whose errors name no file (a file that cannot be read), which are
printed. Every case has an expectation on the original, written from the source."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'fc'
ORIG = 'bin/fc'
PROG = 'fc'
CANDIDATES = {'wega': 'src/wega/cmd/fse/fc'}
SYSTEMS = ('wega',)	# the program is not ZEUS's yet (host/OPEN_ZEUS)
INPUT_FILES = ['bin/' + f for f in ('cc', 'scc', 'cas', 'ld', 'sld')] + ['lib/' + f for f in (	# what makes the programs of the cases: the original's on both sides
    'cpp', 'cparse', 'codgen', 'popt', 'crt0.o', 'libc.a', 'scparse', 'scodgen', 'spopt', 'scrt0.o', 'slibc.a')]
ROOT_WRITES = ['bin/fse', 'bin/cc']	# the cases without an editor or a compiler
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'fc t.c', first='t.c')
