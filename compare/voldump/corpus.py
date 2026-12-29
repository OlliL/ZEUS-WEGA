"""Corpus of voldump and voldump.run (host/recon/corpusrun.py): the csh scripts of /usr/pub of ZEUS 3.21 (src/zeus/cmd/voldump.sh, voldump.run.sh) on
the cases of compare/voldump/tests.txt: ff and volcopy on an image of a disk; the tape is a file (volcopy itself: compare/volcopy)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'dumpzeus'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'voldump'
ORIG = 'usr/pub/voldump'
PROG = 'voldump'
CANDIDATES = {'wega': 'src/zeus/cmd/voldump.sh'}
SYSTEMS = ('zeus',)	# only ZEUS has the nine track tape
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
ENV = {'HOME': '/usr'}	# without a .cshrc: that of / sets the path


def after_step(argv, rc, out, err, rd):
    """the i-number of the list of ff: that of the host"""
    return re.sub(r'(volcopy -l -i) \d+', r'\1 N', out), err

def normalize(name, data):
    """the tape has the i-number of the list in its label"""
    return b'a tape, %d bytes' % len(data) if name == 't.img' and isinstance(data, bytes) else data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/pub/voldump', prefix=['env: PATH=/usr/pub:/bin:/usr/bin:/etc'] + dumppre.pre() + ['machine: console', 'machine: pace 20', 'machine: device rmd2 image:t.img', "host: python3 -c \"open('t.img', 'wb').write(bytes(400 * 512))\" && mkdir -p $Z8K_OVERLAY/etc/log $Z8K_OVERLAY/zz $Z8K_OVERLAY/usr && : > $Z8K_OVERLAY/etc/log/filesave.log"])
