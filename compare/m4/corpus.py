"""Corpus of m4 (host/recon/corpusrun.py): the original /usr/bin/m4 against the build (src/common/cmd/m4), on the cases of
compare/m4/tests.txt (host/recon/casefile.py): the man page (m4.1) and every message and option of the source (V7 m4.c and m4y.y with the WEGA sccsids and the name wega, ccv0, libc-v1)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'm4'
ORIG = 'usr/bin/m4'
PROG = 'm4'
CANDIDATES = {'wega': 'src/common/cmd/m4/m4'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60
SHIPPED_FIXED = ('wega',)


def host_fixed(name, orig, host, kept, d):
    """wega: the build for WEGA defines unix too, as ZEUS 3.21 (owner, 2026-12-23); all else equal"""
    if name != 'wega' or orig['tree'] != host['tree']:
        return None
    want = [x.replace('on  no UNIX', 'on  UNIX') for x in orig['steps']]
    return 'unix' if want != orig['steps'] and want == host['steps'] else None


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'm4')
