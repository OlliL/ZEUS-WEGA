"""Corpus of uimage (host/recon/corpusrun.py): the original /usr/bin/uimage against the build (src/common/cmd/plz/uimage, ztoc.1.c
written from the binary, ccv0 without -O), on the cases of compare/uimage/tests.txt (host/recon/casefile.py): zobj files made
by the original plzsys and plzcg (the test modules of host/recon/plzcat.d, segmented and not) and by as -z (PLZ/ASM), -v, -o,
and the messages of the command line."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uimage'
ORIG = 'usr/bin/uimage'
PROG = 'uimage'
CANDIDATES = {'wega': 'src/common/cmd/plz/uimage/uimage', 'host': 'host/plzdriver/uimage'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60
NATIVE_NA = ['no-temp']		# the guest /tmp without space (machine: space): the host candidate takes the host's /tmp


def normalize(what, data):
    """the host candidate is called by its path (the usage and the messages name argv[0])"""
    if isinstance(data, str):
        data = data.replace('not wega compatible', 'not unix compatible')	# the texts of ZEUS in both systems (owner, 2026-12-23)
        data = re.sub(r'/\S*\.prog/uimage', 'uimage', data)
    return data


def host_fixed(name, orig, host, kept, d):
    """noinput: the original passes no name for the %s of "no input file specified" (what its stack holds), the host
    version argv[0]; all else equal"""
    if name != 'noinput':
        return None
    cut = lambda r: [re.sub(r'(?m)^.*: no input file specified$', ': no input file specified', x) for x in r['steps']]
    return 'noname' if cut(orig) == cut(host) and orig['tree'] == host['tree'] else None


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uimage')
