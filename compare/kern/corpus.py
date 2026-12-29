"""Corpus of functions of the kernel (host/recon/corpusrun.py): members of /usr/sys/sys/LIB1 and /usr/sys/dev/LIB2 of the system built, linked with a program that
stands in for the rest of the kernel: the record locks, mkseg, ulimit, setuid, sprofil, the clock module (WEGA). A function with a privileged
instruction (dvi, evi: b0rd, sread, the drivers) does not run here: it is seen in the boot in MAME only."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'kern'
ORIG = 'bin/scc'
PROG = 'scc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 40


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'scc')
