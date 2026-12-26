"""Corpus of uucico (host/recon/corpusrun.py): the original /usr/lib/uucp/uucico of ZEUS 3.21 against the build (src/common/cmd/uucp: the sources of
System III with the changes of ZEUS, the shipped cc), on the cases of compare/uucico/tests.txt (host/recon/casefile.py)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'uucico'
ORIG = 'usr/lib/uucp/uucico'
PROG = 'uucico'
CANDIDATES = {'wega': 'src/common/cmd/uucp/uucico'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INSTALLED = True
ENV = {'TZ': 'MEZ-1'}	# set, not used: the programs empty TZ and take the zone of the kernel (-60 and summer time in the emulator); without TZ they write to address 0 (issue #625)
TIMEOUT = 120
ROOT_WRITES = ['usr/spool/', 'usr/lib/uucp/', 'usr/work/', 'usr/hans/', 'etc/', 'tmp/']

PRE = ['machine: time 600000000', 'machine: user 0 0', 'machine: pids', 'machine: pace 10 3']


def normalize(name, data):
    """the packets that -x9 prints ( >> ... << with the checksum, >,... <): behind the text of a message the buffer holds what the stack or the heap
    held, other bytes in every link of the program"""
    if not isinstance(data, str):
        return data
    # the rest of a packet that is still on the line (imsg): its first character changes too, with the stack of the run (, - . / so far)
    data = re.sub(r'(?m)^ >[^>\\\n](.*<\s*)$', r' >,\1', data)
    return re.sub(r'(?m)^ (>>|>,).*<<?\s*$', r' \1 a packet', data)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/uucp/uucico', prefix=PRE)
