"""Corpus of sld (host/recon/corpusrun.py): the fixed and random command lines of fixtures.py (SOPTS: every option with its errors) on the segmented test objects
(made once by the original scc and cas; with the kernel objects of usr/sys when the tree has them); the original against the
shipped build and the host build. The settings of the reconstruction tools stay in progcfg.py."""
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

_s = importlib.util.spec_from_file_location('fixtures_sld', os.path.join(HERE, 'fixtures.py'))
fx = importlib.util.module_from_spec(_s)
_s.loader.exec_module(fx)

NAME = 'sld'
ORIG = 'bin/sld'
PROG = 'sld'
CANDIDATES = {'host': 'host/ld/sld'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'

LIBS = {'lib/scrt0.o': 'seg/crt0.o', 'lib/slibc.a': 'seg/slibc.a', 'lib/slibm.a': 'trees/binutils/a/slibm.a'}	# the libraries and the start-up file of the case, not those of the system
PRE, POST = 'host: chmod 444 ro; mv lib $Z8K_OVERLAY/lib\n', 'host: rm -r $Z8K_OVERLAY/lib\n'
PREP = casefile.Tree('trees/sld', LIBS)


def generate(g):
    lines = list(fx.SFIXED)
    nfixed = len(lines)
    lines += [' '.join(a) for a in fx.rnd_seg(50, 1)]
    for i, l in enumerate(lines):
        text = 'step: sld %s\n' % l
        if i == 0:
            text += 'expect: exit 0\nexpect: file t contains _main\n'
        yield g.case(None, PREP, PRE + text + POST, name='%s%03d' % ('f' if i < nfixed else 'r', i), sources=[])
    for i in range(0, len(fx.SOPTS), 6):	# six command lines a case, the output of each under a name of its own
        text = ''.join('step: sld %s\nhost: test ! -f t || mv t t%d; test ! -f a.out || mv a.out a.out%d\n' % (l, k, k) for k, l in enumerate(fx.SOPTS[i:i + 6]))
        yield g.case(None, PREP, PRE + text + POST, name='o%03d' % (i // 6), sources=[])
    for k, l in enumerate(fx.SUNDEF):
        yield g.case(None, PREP, PRE + 'step: sld %s\nhost: test ! -f t || wc -c < t; test ! -f t || head -c 24 t | od -b; rm -f t\n' % l + POST, name='u%03d' % k,
                     sources=[])
    for i, l in enumerate(fx.SMORE):
        yield g.case(None, PREP, PRE + 'step: sld %s\n' % l + POST, name='m%03d' % i, sources=[])
