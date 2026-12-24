"""Corpus of frec of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/frec against the shipped build of src/zeus/cmd/frec.c, on the
cases of compare/frec/tests.txt (host/recon/casefile.py). WEGA has no frec. The prefix is that of dump (host/recon/dumppre.py): the file
system /dev/rmd4; the original volcopy writes it to the tape /dev/rct0, an image behind the disk rmd2 (as compare/volcopy). The emulator has
no tape (host/increments/255): no seek and no second reel; the file system is so small that frec reads on in place of a seek."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'frec'
ORIG = 'etc/frec'
PROG = 'frec'
CANDIDATES = {'wega': 'src/zeus/cmd/frec'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
TIMEOUT = 30


def generate(g):
    pre = dumppre.pre() + ['machine: device rmd2 image:t.img',
                           "host: python3 -c \"open('t.img', 'wb').write(bytes(400 * 512))\" && mkdir -p $Z8K_OVERLAY/etc/log && "
                           ": > $Z8K_OVERLAY/etc/log/filesave.log"]
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'frec', prefix=pre)
