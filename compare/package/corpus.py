"""Corpus of package (host/recon/corpusrun.py): the csh script /etc/package of ZEUS 3.21 (src/zeus/cmd/package.sh: takes an optional package from the
release tape) on the cases of compare/package/tests.txt: the questions and the free blocks. There is no tape in the emulator: tar ends with its message."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'package'
ORIG = 'etc/package'
PROG = 'package'
CANDIDATES = {'wega': 'src/zeus/cmd/package.sh'}
SYSTEMS = ('zeus',)	# only ZEUS has the release tape
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 20
ROOT_WRITES = ['usr/adm/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/package', prefix=['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console', 'machine: device root image:r.img', 'machine: device usr image:u.img', 'step: /etc/mknod /dev/rct1 c 40 12',
                                 'host: for i in r u; do python3 $WEGA_HOST/tools/wegafs.py format $i.img 1000 500000000; done'])
