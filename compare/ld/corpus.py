"""Corpus of ld (host/recon/corpusrun.py): the fixed and random command lines of fixtures.py on its test objects and
archives (made once by the original cc, ar, ranlib: one prepared directory for all cases); the original against the shipped
build and the host build. sld and gld (compare/sld, compare/gld) use the same pattern. The settings of the reconstruction
tools stay in progcfg.py."""
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

_s = importlib.util.spec_from_file_location('fixtures_ld', os.path.join(HERE, 'fixtures.py'))
fx = importlib.util.module_from_spec(_s)
_s.loader.exec_module(fx)

NAME = 'ld'
ORIG = 'bin/ld'
PROG = 'ld'
CANDIDATES = {'host': 'host/ld/ld'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'

LIBS = {'lib/crt0.o': 'ns/crt0.o', 'lib/libc.a': 'ns/libc.a', 'lib/libm.a': 'trees/binutils/a/libm.a', 'lib/liby.a': 'trees/binutils/a/libm.a', 'lib/libl.a': 'trees/binutils/a/libm.a'}	# the libraries and the start-up file of the case, not those of the system
PRE, POST = 'host: mv lib $Z8K_OVERLAY/lib\n', 'host: rm -r $Z8K_OVERLAY/lib\n'
PREP = casefile.Tree('trees/ld', LIBS)


def generate(g):
    lines = list(fx.FIXED) + [' '.join(a) for a in fx.rnd(100, 1)]
    for i, l in enumerate(lines):
        text = 'step: ld %s\n' % l
        if i == 0:
            text += 'expect: exit 0\nexpect: file t contains _main\n'
        yield g.case(None, PREP, PRE + text + POST, name='%s%03d' % ('f' if i < len(fx.FIXED) else 'r', i), sources=[])
    for i, l in enumerate(fx.MORE):
        yield g.case(None, PREP, PRE + 'step: ld %s\n' % l + POST, name='m%03d' % i, sources=[])
