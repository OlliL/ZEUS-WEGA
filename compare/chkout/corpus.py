"""Corpus of chkout (host/recon/corpusrun.py): the original /bin/chkout against the build. The cases are the blocks of
compare/chkout/tests.txt (host/recon/casefile.py: the format; the default file is a+, the chkfile of a, the default step
chkout -p a): the man pages chkout(1) and qcv(5) (a version, -v, -h, -p, -e, the files made, the keywords) and what the
source has besides (the diff commands a, c, d of diff -f, the messages and the exit status). Every case has an expectation
on the original, written from the man page or the source, not taken from a run.
Not in the corpus: $D$ (the time of the run in the guest's zone), a chkfile whose first line is not an & line (the original
writes through the null pointer)."""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'chkout'
ORIG = 'bin/chkout'
PROG = 'chkout'
CANDIDATES = {'wega': 'src/common/cmd/zsc/chkout', 'host': 'host/chkout/chkout'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
ENV = {'TZ': 'EST5EDT'}	# the times of the cases
TESTS = os.path.join(HERE, 'tests.txt')
TIMEOUT = 10


def normalize(what, data):
    """the host candidate is called by its path (the usage and the messages name argv[0])"""
    if isinstance(data, str):
        data = re.sub(r'/\S*\.prog/chkout', 'chkout', data)
    return data


def HOST_ENV(root):
    """the host chkout: the clock and the zone of the guest of the emulator (no TZ there: EST of the libc)"""
    return {'TZ': ''}


def generate(g):
    return casefile.generate(g, TESTS, 'chkout -p a', first='a+')
