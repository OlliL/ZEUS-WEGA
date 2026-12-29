"""Corpus of uuto and uupick (host/recon/corpusrun.py): the scripts /bin/uuto and /bin/uupick (src/common/cmd/uucp/uuto.sh, uupick.sh; one manual
page) on the cases of compare/uuto/tests.txt: uuto calls uucp of the tree under test, uupick picks what lies in the public directory."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uuto'
ORIG = 'bin/uuto'
PROG = 'uuto'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uuto.sh'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program, it gets this one
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 60
ENV = {'TZ': 'MEZ-1'}	# set, not used (issue #625)
ROOT_WRITES = ['usr/spool/uucp/', 'usr/spool/uucppublic/', 'usr/spool/mail/', 'usr/lib/uucp/', 'usr/work/', 'tmp/']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'uuto', prefix=['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console',
                                 'host: cd $Z8K_OVERLAY && mkdir -p usr/spool/uucp usr/spool/uucppublic/receive usr/spool/mail usr/lib/uucp etc tmp && chmod 777 usr/spool/uucp usr/spool/uucppublic usr/spool/uucppublic/receive tmp && '
                                 'mkdir -p usr/work && chmod 777 usr/work && printf "other Never tty7 9600 tty7 x login:\\n" > usr/lib/uucp/L.sys && echo ", /" > usr/lib/uucp/USERFILE',
                                 'host: python3 $WEGA_HOST/tools/mkutmp.py $Z8K_OVERLAY/etc/utmp console:adm'])
