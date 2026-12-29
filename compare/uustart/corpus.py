"""Corpus of uustart (host/recon/corpusrun.py): the script /usr/lib/uucp/uustart (src/common/cmd/uucp/uustart.sh: uulog, then uucico -r1) on the cases
of compare/uustart/tests.txt; uulog and uucico are those of the tree under test (corpora of their own)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uustart'
ORIG = 'usr/lib/uucp/uustart'
PROG = 'uustart'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uustart.sh'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program, it gets this one
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
ENV = {'TZ': 'MEZ-1'}	# set, not used (issue #625)
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/uucppublic/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'tmp/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uustart', prefix=['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console',
                                 'host: cd $Z8K_OVERLAY && mkdir -p usr/spool/uucp usr/spool/uucppublic/receive usr/spool/mail usr/lib/uucp etc tmp && chmod 777 usr/spool/uucp usr/spool/uucppublic usr/spool/uucppublic/receive tmp && '
                                 'mkdir -p usr/work && chmod 777 usr/work && printf "other Never tty7 9600 tty7 x login:\\n" > usr/lib/uucp/L.sys && echo ", /" > usr/lib/uucp/USERFILE',
                                 'host: python3 $WEGA_HOST/tools/mkutmp.py $Z8K_OVERLAY/etc/utmp console:adm'])
