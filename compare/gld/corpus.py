"""Corpus of gld (host/recon/corpusrun.py): the fixed and random command lines of fixtures.py on the segmented test objects of
sld and the libraries and damaged objects of gld (made once by the original tools); the original against the WEGA
build (src/wega/cmd/gld.c) and the host build."""
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

_s = importlib.util.spec_from_file_location('fixtures_gld', os.path.join(HERE, 'fixtures.py'))
fx = importlib.util.module_from_spec(_s)
_s.loader.exec_module(fx)

NAME = 'gld'
ORIG = 'bin/gld'
PROG = 'gld'
CANDIDATES = {'host': 'host/ld/gld'}
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 60
NATIVE_NA = ['u5']	# a directory as an object: what read gives is the machine's

LIBS = {'lib/scrt0.o': 'seg/crt0.o', 'lib/slibc.a': 'seg/slibc.a', 'lib/slibm.a': 'trees/binutils/a/slibm.a'}	# the libraries and the start-up file of the case, not those of the system
PRE, POST = 'host: chmod 444 ro; mv lib $Z8K_OVERLAY/lib\n', 'host: rm -r $Z8K_OVERLAY/lib\n'
PREP = casefile.Tree('trees/gld', LIBS)
PREPREL = casefile.Tree('trees/gldrel', LIBS)


def generate(g):
    lines = list(fx.GFIXED) + [' '.join(a) for a in fx.rnd_gld(50, 1)]
    for i, l in enumerate(lines):
        text = 'step: gld %s\n' % l
        if i == 1:
            text += 'expect: exit 0\nexpect: file t contains _main\n'
        yield g.case(None, PREP, PRE + text + POST, name='%s%03d' % ('f' if i < len(fx.GFIXED) else 'r', i),
                     sources=[])
    for i, l in list(enumerate(fx.OWN)) + [('u%d' % i, l) for i, l in enumerate(fx.OWNUNDEF)]:
        yield g.case(None, PREP, PRE + 'step: gld %s\n' % l + POST, name='o%03d' % i if isinstance(i, int) else i, sources=[])
    for i, (l, want) in enumerate(fx.REL):
        yield g.case(None, PREPREL, PRE + 'step: gld %s\n%s\n' % (l, want) + POST, name='l%03d' % i, sources=[])
