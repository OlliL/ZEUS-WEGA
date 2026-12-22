"""Corpus of lex (host/recon/corpusrun.py): the original /usr/bin/lex against the build (src/common/cmd/lex: System III lex,
ccv1l, libc-v3), on the cases of compare/lex/tests.txt (host/recon/casefile.py): specifications with definitions,
character classes, start conditions, trailing context, REJECT-free actions, the options -t -v -n -f -c -r, errors (unknown
option, no input file, bad specification); the output lex.yy.c (or stdout with -t) and the statistics of -v."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lex'
ORIG = 'usr/bin/lex'
PROG = 'lex'
CANDIDATES = {'wega': 'src/common/cmd/lex/lex', 'host': 'host/lex/lex'}


def host_fixed(name, orig, host, kept, d):
    """two-files (issue #412): behind the last argument lex takes the first string of the environment as a file name;
    the environment of the host program is not the one of the guest: the name differs, all else is equal"""
    if name != 'two-files':
        return None
    cut = lambda r: [re.sub(r'Cannot open file .*', 'Cannot open file ENV', x) for x in r['steps']]
    return 'environ' if cut(orig) == cut(host) and orig['tree'] == host['tree'] else None


def HOST_ENV(root):
    """the host lex reads its driver /usr/lib/lex/ncform below WEGA_ROOT"""
    return {'WEGA_ROOT': root}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'lex t.in')
