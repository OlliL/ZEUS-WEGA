#!/usr/bin/env python3
"""casecheck.py: every case that waits for a text of the terminal (operator: at 'TEXT' ...) has an expectation (HOWTO_reconstruct.md, CORP-7).
When the text never comes, the rest of the dialogue is not typed; the original and ours do the same then, and only an expectation shows it.
Called by checkall.sh; not a part of corpusrun.py, whose change would make the store .corpus stale. Exit status 1 when a case has none."""
import glob
import os
import re
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'compare'))
WAITS = re.compile(r'(?m)^operator:.*\bat\s+[\'"]')
EXPECTS = re.compile(r'(?m)^(expect(-\w+)?:|-- expect\b)')


def cases():
    for f in sorted(glob.glob('*/tests.txt')):
        with open(f, encoding='latin-1') as fp:
            for b in re.split(r'(?m)^== ', fp.read())[1:]:
                yield f.split('/')[0] + ' ' + b.split('\n', 1)[0].strip(), b
    for f in sorted(glob.glob('*/cases/*/case')):
        with open(f, encoding='latin-1') as fp:
            yield f.split('/')[0] + ' ' + f.split('/')[2], fp.read()


waiting = [(n, bool(EXPECTS.search(b))) for n, b in cases() if WAITS.search(b)]
bad = [n for n, ok in waiting if not ok]
for n in bad:
    print('no expect: %s' % n)
print('casecheck: %d cases wait for a text of the terminal, %d without an expectation' % (len(waiting), len(bad)))
sys.exit(1 if bad else 0)
