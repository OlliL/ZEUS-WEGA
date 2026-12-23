"""Corpus of lint1 (host/recon/corpusrun.py): the original /usr/lib/lint1 against the build (src/common/cmd/lint: System III's
mip and lerror.c, msgbuf.c, lint.c with the WEGA sccsids, ccv1, libc-v9), at its place in the tree (INSTALLED);
the cases (compare/lint1/tests.txt, host/recon/casefile.py) run the script /usr/bin/lint, which runs the lint1 of the tree
and then lint1 on the intermediate file: the checks across files (arguments, values, multiple definitions, library)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lint1'
ORIG = 'usr/lib/lint1'
PROG = 'lint1'
CANDIDATES = {'wega': 'src/common/cmd/lint/lint1', 'host': 'host/lint1/lint1'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 120
ROOT_WRITES = ['tmp/']

PRE = ['machine: pids']
# the host candidate (host/lint1) runs only the cases of lint1 alone (p1-*): the others start it by the script /usr/bin/lint
NATIVE_NA = [n for n in (l[3:].strip() for l in open(os.path.join(HERE, 'tests.txt')) if l.startswith('== '))
             if not n.startswith('p1-')]


def host_fixed(name, orig, host, kept, d):
    """p1-null-pstk (issue #573): the original reads the initializer through the null pointer and gives up, the host
    program says "illegal initialization" and goes on"""
    if name != 'p1-null-pstk':
        return None
    s = host['steps'][0]
    return 'null-pstk' if 'illegal initialization' in s and 'cannot recover' in orig['steps'][0] else None


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/bin/lint', prefix=PRE)
