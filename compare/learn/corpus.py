"""Corpus of the learn of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/bin/learn against the shipped build of src/common/cmd/learn, on the
cases of compare/learn/tests.txt (host/recon/casefile.py): small courses of the case's own directory (learn -DIR: the directory of the courses).
On WEGA, where learn is new and speaks German (src/wega/cmd/learn/messages.h), the original of ZEUS runs in the tree of WEGA beside ours: the messages
of both are compared as the English ones, each German message is put back into that with the same name."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'learn'
ORIG = 'usr/bin/learn'
PROG = 'learn'
CANDIDATES = {'wega': 'src/common/cmd/learn/learn'}
SYSTEMS = ('zeus', 'wega')
NEW_IN_WEGA = 'z/bin/learn'
VERSION = '3.21'
TIMEOUT = 60


def messages(system):
    """{name: text} of the messages.h of the system"""
    t = open(os.path.join(HERE, '..', '..', 'src', system, 'cmd', 'learn', 'messages.h'), encoding='latin-1').read()
    return {n: m.encode('latin-1').decode('unicode_escape') for n, m in re.findall(r'(?m)^#define\s+(M_\w+)\s+"(.*)"\s*$', t)}


def table():
    """[(pattern of the German message, the English one)], the longest first; %s is what stands there, M_STILL is put into M_WRONG"""
    en, de = messages('zeus'), messages('wega')
    assert set(en) == set(de), 'messages.h: %s' % (set(en) ^ set(de))
    out = []
    for n in sorted(de, key=lambda n: -len(de[n])):
        if de[n] == en[n] or n == 'M_STILL':
            continue
        pat = re.escape(de[n]).replace(re.escape('\n'), '(?:\r?\n)')
        if n == 'M_WRONG':
            pat = pat.replace('%s', '(%s|)' % re.escape(de['M_STILL']))
        else:
            pat = pat.replace('%s', '(.*?)')
        out.append((n, re.compile(pat), en[n]))
    return en, de, out


EN, DE, TABLE = table()


def english(t):
    for n, pat, en in TABLE:
        def put(m, n=n, en=en):
            w = m.group(1) if '%s' in en else ''
            if n == 'M_WRONG':
                w = EN['M_STILL'] if w else ''
            e = en.replace('%s', w)
            return e.replace('\n', '\r\n') if '\r\n' in m.group(0) else e
        t = pat.sub(put, t)
    return t


# ls -l in a lesson: the owner is the user of the host, the date that of the run
LS = re.compile(r'(?m)^(-[rwx-]{9} +\d+) \S+ +\S+( +\d+) [A-Z][a-z][a-z] [ \d]\d [ \d]\d[:\d]\d\d ')


def after_step(argv, rc, out, err, rd):
    out, err = (LS.sub(r'\1 owner group\2 date ', t.decode('latin-1')).encode('latin-1') if isinstance(t, bytes) else LS.sub(r'\1 owner group\2 date ', t) for t in (out, err))
    return tuple(english(t.decode('latin-1')).encode('latin-1') if isinstance(t, bytes) else english(t) for t in (out, err))


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'learn -. sub')
