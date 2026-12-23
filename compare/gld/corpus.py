"""Corpus of gld (host/recon/corpusrun.py): the fixed and random command lines of fixtures.py on the segmented test objects of
sld and the libraries and damaged objects of gld (made once by the original tools); the original against the WEGA
build (src/wega/cmd/gld.c) and the host build."""
import glob
import importlib.util
import os

HERE = os.path.dirname(os.path.abspath(__file__))
_s = importlib.util.spec_from_file_location('ld_corpus', os.path.join(HERE, '..', 'ld', 'corpus.py'))
_ld = importlib.util.module_from_spec(_s)
_s.loader.exec_module(_ld)

NAME = 'gld'
ORIG = 'bin/gld'
PROG = 'gld'
CANDIDATES = {'wega': 'src/wega/cmd/gld', 'host': 'host/ld/gld'}
SYSTEMS = ('wega',)	# the program is not ZEUS's yet (host/OPEN_ZEUS)
INPUT_FILES = ['lib/scrt0.o', 'lib/slibc.a', 'lib/slibib.a', 'usr/lib/slibib.a']	# what the cases work on: the original's on both sides
TIMEOUT = 60
NATIVE_NA = ['u*']	# fixtures.py OWNUNDEF
ROOT_FILES = ['lib/scrt0.o', 'lib/slibc.a', 'lib/slibib.a', 'usr/lib/slibib.a', 'z/bin/lib/slibib.a']
PREP_FILES = ['bin/scc', 'bin/cas', 'bin/ar', 'usr/bin/ranlib', 'lib/cpp', 'lib/scparse', 'lib/scodgen', 'lib/spopt',
              'usr/include', 'usr/sys']


def prepare(src, work):
    return _ld.made_in(work, [(_ld.fixtures('sld'), 'setup_seg'), (_ld.fixtures('gld'), 'setup_gld'), (_ld.fixtures('gld'), 'setup_own')], 'sbase')


def sources():
    return sorted(glob.glob(os.path.join(HERE, '..', 'ld', 'test', '*'))) + \
        [os.path.join(HERE, '..', 'sld', 'fixtures.py'), os.path.join(HERE, 'fixtures.py')]


def generate(g):
    fx = _ld.fixtures('gld')
    lines = list(fx.GFIXED) + [' '.join(a) for a in fx.rnd_gld(50, 1)]
    for i, l in enumerate(lines):
        text = 'step: gld %s\n' % l
        if i == 1:
            text += 'expect: exit 0\nexpect: file t contains _main\n'
        yield g.case(None, prepare, text, name='%s%03d' % ('f' if i < len(fx.GFIXED) else 'r', i),
                     sources=sources(), prep_files=PREP_FILES)
    for i, l in list(enumerate(fx.OWN)) + [('u%d' % i, l) for i, l in enumerate(fx.OWNUNDEF)]:
        yield g.case(None, prepare, 'step: gld %s\n' % l, name='o%03d' % i if isinstance(i, int) else i, sources=sources(), prep_files=PREP_FILES)
