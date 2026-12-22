"""Corpus of cpp (host/recon/corpusrun.py): every C source of src/common/cmd and src/common/lib (with the other files of its directory),
`cpp -I. NAME t.i`; the original against the shipped build and the host build. The settings of the reconstruction tools
stay in progcfg.py."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import corpusc  # noqa: E402
import paths  # noqa: E402

NAME = 'cpp'
ORIG = 'lib/cpp'
PROG = 'cpp'
CANDIDATES = {'wega': 'src/common/cmd/cc/cpp/cpp', 'host': 'host/cc/cpp/cpp'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
ROOT_FILES = ['usr/include']
TIMEOUT = 20


def HOST_ENV(root):
    """the host cpp reads the include directory of the system from CPP_INCLUDE"""
    return {'CPP_INCLUDE': os.path.join(root, 'usr', 'include')}


def normalize(what, data):
    """the host cpp names the include directory as it was given (CPP_INCLUDE: that of the root the original runs on, WEGA's
    or ZEUS's), the original as /usr/include"""
    for r in (corpusc.root(), paths.ZEUS_ROOT):
        inc = os.path.join(r, 'usr', 'include')
        data = data.replace(inc, '/usr/include') if isinstance(data, str) else data.replace(inc.encode(), b'/usr/include')
    return data


# expectations on chosen cases (the original really preprocesses them)
EXPECT = {'src/common/lib/libc/common/gen/abs.c': 'expect: exit 0\nexpect: file t.i contains abs(arg)\n'}


def generate(g):
    for src in g.c_sources():
        b = os.path.basename(src)
        yield g.case(src, corpusc.prepare_cpp, 'step: cpp -I. %s t.i\n' % b + EXPECT.get(g.name(src), ''))
    yield from casefile.generate(g, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tests.txt'), PROG)
