"""Corpus of strip (host/recon/corpusrun.py): the command lines of compare/binutils/tree.py on the corpus tree made there
(objects, executables and libraries of the WEGA tree, byte swapped, damaged and odd files, archives) and those of compare/strip/tests.txt (casefile.py); the original against the
shipped build and the host build."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'binutils'))
import tree  # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'strip'
ORIG = 'usr/bin/strip'
PROG = 'strip'
CANDIDATES = {'wega': 'src/common/cmd/strip', 'host': 'host/binutils/strip'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
ROOT_FILES = ['bin/ar', 'bin/sh']


# the host build has no rcopy (8 bit files); its temporary file and errors are not those of WEGA
NATIVE_NA = ['eight-bit', 'short', 'full-*']


def generate(g):
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), PROG)
    yield from tree.generate(g, PROG, {3: 'expect: output contains "unable to open"\n'})
