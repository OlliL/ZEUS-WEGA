"""Corpus of xq (host/recon/corpusrun.py): the original /usr/bin/xq against the build (src/common/cmd/queuer: xq.c written from
the binary, the modules of dqueuer with the stamps of 11/18/83; ccvq, the shipped libc), on the cases of
compare/xq/tests.txt (host/recon/casefile.py): the man page (xq.1) and the messages of the source. A case that needs the
active configuration file starts the original /etc/dqueuer first (its child stays behind, the runner ends it after the
last step; between the steps the runner waits until it sleeps); requests are made by the original /usr/bin/nq. The process numbers and the clock of
the machine are fixed (the pid of dqueuer and the times in the files of /usr/spool/queuer)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'xq'
ORIG = 'usr/bin/xq'
PROG = 'xq'
CANDIDATES = {'wega': 'src/common/cmd/queuer/xq'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60
RC_UNDEFINED = True	# main ends without return or exit: the exit status is what r2 holds (KNOWLEDGE.md)
ROOT_WRITES = ['usr/spool/queuer/', 'usr/spool/mail/', 'usr/lib/be', 'bin/pwd', 'tmp/']
# The printers: /dev/lp and /dev/tty6 are there (what is printed goes to /dev/null), but the configuration has both devices down, so that
# the requests stay in their queues; a case that prints takes a device up (xq -Ud) or brings its own configuration.
PRE = ('machine: pids', 'machine: time 600000000', 'machine: device lp host:/dev/null', 'machine: device tty6 host:/dev/null',
       'host: mkdir -p "$Z8K_OVERLAY/usr/spool/queuer" && sed "s/^D1,R/D1,D/" "$WEGA_ROOT/usr/spool/queuer/config" '
       '> "$Z8K_OVERLAY/usr/spool/queuer/config"')


def normalize(name, data):
    """a request file is written by the original nq (not under test): it holds the working directory of the run (a
    directory of the host, compare/nq) and counts by its length only"""
    if 'requestdir/' in name and isinstance(data, bytes):
        return bytes(len(data))
    return data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'xq', prefix=PRE)
