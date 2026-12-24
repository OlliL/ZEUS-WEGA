"""Corpus of volcopy of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/volcopy against the shipped build of src/zeus/cmd/volcopy.c, on
the cases of compare/volcopy/tests.txt (host/recon/casefile.py). WEGA has no volcopy. The prefix is that of dump
(host/recon/dumppre.py): the file system /dev/rmd4. The emulator has no tape (host/increments/255): the tape is a special file rct0
of the directory (volcopy knows a tape by its name) with the numbers of the disk rmd2 (mknod), it does not rewind, so the cases go as far as the labels and the questions."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'volcopy'
ORIG = 'etc/volcopy'
PROG = 'volcopy'
CANDIDATES = {'wega': 'src/zeus/cmd/volcopy'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
TIMEOUT = 15


def generate(g):
    pre = dumppre.pre() + ['machine: device rmd3 image:y.img', 'machine: device rmd2 image:t.img', 
                           "host: cp z.img y.img && printf 'other' | dd of=y.img bs=512 seek=300 conv=notrunc status=none && python3 -c \"open('t.img', 'wb').write(bytes(400 * 512))\" && mkdir -p $Z8K_OVERLAY/etc/log && "
                           ": > $Z8K_OVERLAY/etc/log/filesave.log"]
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'volcopy', prefix=pre)
