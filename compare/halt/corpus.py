"""Corpus of halt (host/recon/corpusrun.py): the original csh script /etc/halt against src/common/cmd/halt.sh, at its place in the tree
(INSTALLED), on the cases of compare/halt/tests.txt. /etc is a directory of the layer (the case's motd, utmp), the terminals of the
logged in users are image files (machine: device ttyN image:FILE). The script waits 30 seconds (sleep 30)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'halt'
ORIG = 'etc/halt'
PROG = 'halt'
CANDIDATES = {'wega': 'src/common/cmd/halt.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
ENV = {'TZ': 'EST5EDT'}	# the times of the cases
INSTALLED = True
ROOT_COPY = ['etc/motd']
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/halt',
                             prefix=['machine: user 0 0', 'machine: time 600000000', 'host: : > t2; python3 $WEGA_HOST/tools/mkutmp.py $Z8K_OVERLAY/etc/utmp console:me tty2:bob',
                                     'machine: device tty2 image:t2'])
