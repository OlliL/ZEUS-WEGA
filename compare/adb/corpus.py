"""Corpus of adb (host/recon/corpusrun.py): the original /bin/adb against the build. The cases are the blocks of
compare/adb/tests.txt (host/recon/casefile.py: the format): adb on programs of the WEGA tree with their symbols
(nonsegmented, separate I and D, segmented), the commands on the standard input: disassembly, the formats, expressions,
variables, maps, externals, the settings, the errors, ! and the command files, -k on the memory of the machine, and a process run
under adb (:r, breakpoints, single steps, signals). Every case has an expectation on
the original."""
import functools
import os
import shutil
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import paths  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'adb'
ORIG = 'bin/adb'
PROG = 'adb'
TIMEOUT = 20
CANDIDATES = {'wega': 'src/common/cmd/adb/adb'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['bin/' + f for f in ('cc', 'scc', 'cas', 'ld', 'sld')] + ['lib/' + f for f in (	# what makes the programs of the cases: the original's on both sides
    'cpp', 'cparse', 'codgen', 'popt', 'crt0.o', 'libc.a', 'scparse', 'scodgen', 'spopt', 'scrt0.o', 'slibc.a')]
TESTS = os.path.join(HERE, 'tests.txt')


def normalize(name, data):
    """core: the memory the case starts with (made with the kernel of the tree, no result), by its size; k: the copy of the kernel"""
    if name == 'k' and isinstance(data, bytes):	# the copy of the kernel, ours or the original's
        return b'the kernel'
    return b'the memory, %d bytes' % len(data) if name == 'core' and isinstance(data, bytes) and len(data) > 1000000 else data


def prepare(prep, src, work):
    """the three programs of WEGA 3.1 the cases look at (ZEUS has none of them): into the case, its first host line puts them into the layer"""
    prep(src, work)
    for f in ('bd', 'bcmp', 'fc'):
        shutil.copyfile(os.path.join(paths.WEGA_ROOT, 'bin', f), os.path.join(work, f))
        os.chmod(os.path.join(work, f), 0o755)
    return True


class Gen:
    """the cases of casefile, the programs beside the files of those that use them"""
    def __init__(self, g):
        self.g = g

    def case(self, src, prep, text, **kw):
        return self.g.case(src, functools.partial(prepare, prep) if 'mv bd bcmp fc ' in text else prep, text, **kw)


def generate(g):
    return casefile.generate(Gen(g), TESTS, 'adb t.in')
