"""Corpus of adb (host/recon/corpusrun.py): the original /bin/adb against the build. The cases are the blocks of
compare/adb/tests.txt (host/recon/casefile.py: the format): adb on programs of the WEGA tree with their symbols
(nonsegmented, separate I and D, segmented), the commands on the standard input: disassembly, the formats, expressions,
variables, maps, externals, the settings, the errors, ! and the command files, -k on the memory of the machine, and a process run
under adb (:r, breakpoints, single steps, signals). Every case has an expectation on
the original."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'adb'
ORIG = 'bin/adb'
PROG = 'adb'
TIMEOUT = 20
CANDIDATES = {'wega': 'src/common/cmd/adb/adb'}
SYSTEMS = ('wega',)	# the program is not ZEUS's yet (host/OPEN_ZEUS)
INPUT_FILES = ['bin/bcmp', 'bin/bd', 'bin/fc'] + ['bin/' + f for f in ('cc', 'scc', 'cas', 'ld', 'sld')] + ['lib/' + f for f in (	# what makes the programs of the cases: the original's on both sides
    'cpp', 'cparse', 'codgen', 'popt', 'crt0.o', 'libc.a', 'scparse', 'scodgen', 'spopt', 'scrt0.o', 'slibc.a')]
TESTS = os.path.join(HERE, 'tests.txt')


def normalize(name, data):
    """core: the memory the case starts with (made with the kernel of the tree, no result), by its size"""
    return b'the memory, %d bytes' % len(data) if name == 'core' and isinstance(data, bytes) and len(data) > 1000000 else data


def generate(g):
    return casefile.generate(g, TESTS, 'adb t.in')
