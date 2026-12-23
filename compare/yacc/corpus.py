"""Corpus of yacc (host/recon/corpusrun.py): the original /usr/bin/yacc against the build (src/common/cmd/yacc: y1.c .. y4.c of
System III with Zilog's sccsids; sccv1, slibc-v11), on the cases of compare/yacc/tests.txt (host/recon/casefile.py):
grammars with the options -v (y.output), -d (y.tab.h), the skeleton /usr/lib/yaccpar of the tree, the conflicts and the
messages of the grammar reader (error, errori, errorc, errorii)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'yacc'
ORIG = 'usr/bin/yacc'
PROG = 'yacc'
CANDIDATES = {'wega': 'src/common/cmd/yacc/yacc', 'host': 'host/yacc/yacc'}


def HOST_ENV(root):
    """the host yacc reads its skeleton /usr/lib/yaccpar below WEGA_ROOT"""
    return {'WEGA_ROOT': root}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
TIMEOUT = 120


def fixed(name, data):
    """y.tab.c with the numbers as the slibc of ZEUS 3.21 (shipped build) and the host write %4d: the old slibc in the original
    has the sign in front of the padding, one character more (issue #609)"""
    if not name.endswith('y.tab.c'):	# x-forms: 1.y.tab.c ...
        return data
    return re.sub(rb'-( {1,3})(\d{1,3})(?=,| })', lambda m: m.group(1)[1:] + b'-' + m.group(2)
                  if len(m.group(1)) + len(m.group(2)) == 4 else m.group(0), data)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'yacc')
