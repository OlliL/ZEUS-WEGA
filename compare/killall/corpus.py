"""Corpus of killall (host/recon/corpusrun.py): the sh script /etc/killall of WEGA 3.1 against the program of ZEUS 3.21
(src/common/cmd/killall.c), on the cases of compare/killall/tests.txt. The two differ by intent: the marks (differs.wega.json). The script takes the
processes from the original /bin/ps -ef and its own terminal from who am i (utmp in the layer); the program reads the process table and spares its process
group and the first two entries. Both read the process table of the case (machine: proc lines, host/tools/mkmachine.py: the memory of
the machine, read through /dev/kmem and /dev/mem; it cannot make the one of the kernel of ZEUS: increment 255, so the corpus runs on WEGA only). The processes
of the model are no host processes: a kill of their numbers is written to $Z8K_KILLLOG (z8k-emu) and granted, the case reads it with cat."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'killall'
ORIG = 'etc/killall'
PROG = 'killall'
CANDIDATES = {'wega': 'src/common/cmd/killall'}
SYSTEMS = ('wega',)	# the process table of the kernel of ZEUS: increment 255
INSTALLED = True
VERSION = '3.21'
TIMEOUT = 120
PRE = ['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console',
       'host: mkdir -p $Z8K_OVERLAY/etc $Z8K_OVERLAY/tmp && python3 $WEGA_HOST/tools/mkutmp.py $Z8K_OVERLAY/etc/utmp console:me tty1:bob tty2:amy']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/killall', prefix=PRE)
