"""Corpus of reserv (taper) of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/bin/reserv against the shipped build of
src/zeus/cmd/reserv.c, on the cases of compare/reserv/tests.txt (host/recon/casefile.py). WEGA has no reserv. Every case makes the nodes of
two cartridge drives (bits 3 and 4 of the minor number; the major number 40, as the 1 of ZEUS is another device in the /dev of the emulator) and of a 9-track tape, and /usr/spool/reserv as reservrc does."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'reserv'
ORIG = 'usr/bin/reserv'
PROG = 'reserv'
CANDIDATES = {'wega': 'src/zeus/cmd/reserv'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
ROOT_WRITES = ['usr/spool/reserv/']
TIMEOUT = 12
INSTALLED = True	# the steps of sh -c find the candidate at its place


def generate(g):
    pre = ['machine: user 0 0', 'machine: pids', 'machine: time 500000000',	# pids: the number in the queue file, which -f kills
           'host: mkdir -p $Z8K_OVERLAY/usr/spool/reserv',
           'step: /etc/mknod /dev/rct0 c 40 4', 'step: /etc/mknod /dev/nrct0 c 40 0', 'step: /etc/mknod /dev/ct0 b 40 4',
           'step: /etc/mknod /dev/rct1 c 40 12', 'step: /etc/mknod /dev/rmt0 c 3 192', 'step: /etc/mknod /dev/mt0 b 9 192',
           'step: /bin/chmod 666 /dev/rct0 /dev/nrct0 /dev/rct1 /dev/rmt0 /dev/mt0']
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'reserv', prefix=pre)
