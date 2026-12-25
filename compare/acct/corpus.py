"""Corpus of the scripts of the accounting (host/recon/corpusrun.py): chargefee, ckpacct, dodisk, lastlogin, monacct, nulladm, prctmp, prdaily,
prtacct, remove, runacct, sdisk, shutacct, startup, turnacct of /usr/lib/acct (src/common/cmd/acct/*.sh) on the cases of compare/acct/tests.txt
(host/recon/casefile.py). One corpus for all of them, as they call each other (runacct nearly all): the original with the programs of its root
against the complete tree of the shipped build. The programs themselves (acctcms, acctcon1 ...) have corpora of their own."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'acct'
ORIG = 'usr/lib/acct/runacct'
PROG = 'runacct'
CANDIDATES = {'wega': 'src/common/cmd/acct/runacct.sh'}
SYSTEMS = ('zeus', 'wega')
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 120
ENV = {'TZ': 'EST5EDT'}
INPUT_FILES = ['etc/passwd']	# the names loginlog gets
ROOT_WRITES = ['usr/adm/', 'usr/spool/mail/', 'tmp/']
PRE = ['machine: user 0 0', 'machine: pids', 'machine: time 600000000', 'machine: console', 'machine: pace 20',
       'host: cd $Z8K_OVERLAY && mkdir -p tmp usr/spool/mail usr/adm/acct/nite usr/adm/acct/sum usr/adm/acct/fiscal && chmod 777 tmp usr/spool/mail && : > usr/adm/wtmp && chmod 664 usr/adm/wtmp',
       # the holidays of the year of the clock (acctcon1 wants them edited once a year)
       'host: mkdir -p $Z8K_OVERLAY/usr/lib/acct && sed "1s/^19[0-9]*/1989/" $WEGA_ROOT/usr/lib/acct/holidays > $Z8K_OVERLAY/usr/lib/acct/holidays']


def normalize(name, data):
    """the time a file was last written (ls -l, the heading of pr): that of the host; pacct: the number of its records, as the order in
    which the processes of a pipe end is not fixed"""
    if isinstance(data, bytes) and re.search(r'/S?pacct[\d.]*$', name):
        return b'%d records' % (len(data) // 32)
    if isinstance(data, bytes) and ('/rprt' in name or '/active' in name):
        return re.sub(rb'(?m)[A-Z][a-z][a-z] [ 0-3]\d \d\d:\d\d 20\d\d|(?<=\d )[A-Z][a-z][a-z] [ 0-3]\d \d\d:\d\d(?= \w+$)', b'DATE', data)
    return data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'runacct', prefix=PRE)
