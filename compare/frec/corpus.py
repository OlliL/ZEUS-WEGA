"""Corpus of frec of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/frec against the shipped build of src/zeus/cmd/frec.c, on the
cases of compare/frec/tests.txt (host/recon/casefile.py). WEGA has no frec. The prefix is that of dump (host/recon/dumppre.py): the file
system /dev/rmd4; the original volcopy writes it to the tape /dev/rct0 of the emulator (host/z8k-emu/drv_tape.c)."""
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
    pre = dumppre.pre() + ['machine: tape ct0 t.tap',
                           "host: : > t.tap && mkdir -p $Z8K_OVERLAY/etc/log && "
                           ": > $Z8K_OVERLAY/etc/log/filesave.log"]
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'frec', prefix=pre)
