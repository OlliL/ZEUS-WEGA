"""Corpus of pstat (host/recon/corpusrun.py): the original /bin/pstat against the build. The cases are the blocks of
compare/pstat/tests.txt (host/recon/casefile.py: the format; the default step is pstat). The machine is the one of
the corpus of ps (the template dump of tests.txt): its memory live through /dev/kmem and as the crash dump core
(through kva.c): the usage, a core that cannot be opened, a namelist that cannot be read, the process table (-p, -ap). Every case has an
expectation on the original, written from the source."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'pstat'
ORIG = 'bin/pstat'
PROG = 'pstat'
CANDIDATES = {'wega': 'src/common/cmd/pstat/pstat'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TESTS = os.path.join(HERE, 'tests.txt')


def normalize(name, data):
    """core: the memory the case starts with (made with the kernel of the tree, no result), by its size"""
    return b'the memory, %d bytes' % len(data) if name == 'core' and isinstance(data, bytes) and len(data) > 1000000 else data


def generate(g):
    return casefile.generate(g, TESTS, 'pstat', prefix=['machine: pids'])
