"""Corpus of nq (host/recon/corpusrun.py): the original /usr/bin/nq (lpr is a hard link of it) against the build
(src/common/cmd/queuer: nq.c written from the binary, the modules of dqueuer; ccvq),
on the cases of compare/nq/tests.txt (host/recon/casefile.py): the man page (nq.1) and the messages of the source. A case
that needs the active configuration file starts the original /etc/dqueuer first (its child stays behind, the runner ends
it after the last step; between the steps the runner waits until it sleeps); the requests are shown by the original /usr/bin/xq and by the request
files themselves. The process numbers and the clock of the machine are fixed."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'dqueuer'))
import casefile  # noqa: E402
import spoolfiles  # noqa: E402

NAME = 'nq'
ORIG = 'usr/bin/nq'
PROG = 'nq'
CANDIDATES = {'wega': 'src/common/cmd/queuer/nq'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60
RC_UNDEFINED = True	# main ends without return or exit: the exit status is what r2 holds (KNOWLEDGE.md)
ROOT_WRITES = ['usr/spool/queuer/', 'usr/spool/mail/', 'usr/lib/be', 'bin/pwd', 'tmp/']
# The printers: /dev/lp and /dev/tty6 are there (what is printed goes to /dev/null), but the configuration has both devices down, so that
# the requests stay in their queues; a case that prints takes a device up (xq -Ud) or brings its own configuration.
PRE = ('machine: pids', 'machine: time 600000000', 'machine: device lp host:/dev/null', 'machine: device tty6 host:/dev/null',
       'host: mkdir -p "$Z8K_OVERLAY/usr/spool/queuer" && sed "s/^D1,R/D1,D/" "$WEGA_ROOT/usr/spool/queuer/config" '
       '> "$Z8K_OVERLAY/usr/spool/queuer/config"',
       spoolfiles.dqueuer_for_all())

REQ = 470	# the size of a request (struct request of src/common/cmd/queuer/queuer.h)
CWD = 0xb4	# its rq_xb4: the working directory (/bin/pwd), 130 bytes


def normalize(name, data):
    """a request file: a 4-byte offset, then the requests; rq_xb4 of each request is the working directory of the
    run, a directory of the host that is not the same for the original and the build: masked"""
    if 'requestdir/' in name and isinstance(data, bytes):
        b = bytearray(data)
        for o in range(4, len(b) - REQ + 1, REQ):
            b[o + CWD:o + CWD + 130] = bytes(130)
        return bytes(b)
    return spoolfiles.normalize(name, data)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'nq', prefix=PRE)
