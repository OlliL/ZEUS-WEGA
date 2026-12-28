#!/usr/bin/env python3
"""changelog_links.py [check]: the form of CHANGELOG.md. GitHub links a bare #123 in issues and commits only, not in a file of the
repository: every #123 and [#123] becomes a link where it stands, [#123](ADDRESS). In the newest release (the first "## ") the entries
of each chapter stand in the order of the alphabet, by the names of their programs; those of one program keep their order.
check: only says whether the file is up to date (exit status 1 when not)."""
import os
import re
import sys

F = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'CHANGELOG.md')
URL = 'https://github.com/OlliL/ZEUS-WEGA/issues/'


def links(s):
    s = re.sub(r'\n*(^\[#\d+\]: .*\n?)+\Z', '\n', s, flags=re.M)	# the list of addresses there was until 3.3
    s = re.sub(r'\[#(\d+)\](?!\()', r'#\1', s)
    return re.sub(r'(?<![\[\w&/])#(\d+)\b', lambda m: '[#%s](%s%s)' % (m.group(1), URL, m.group(1)), s)


def names(entry):
    """the names an entry begins with: **a**, **b**; without one its text"""
    t = re.sub(r'^\((ZEUS|WEGA) only\) ', '', entry[2:])
    m = re.match(r'\*\*.+?\*\*(, \*\*.+?\*\*)*', t)
    return [x.lower() for x in re.findall(r'\*\*(.+?)\*\*', m.group(0))] if m else [t.strip('`/').lower()]


def ordered(s):
    m = re.search(r'^## .*?(?=^## |\Z)', s, flags=re.M | re.S)
    # a chapter: entries, each with its lines indented behind it
    new = re.sub(r'(?:^- .*\n(?:^ +\S.*\n)*)+', lambda c: ''.join(sorted(re.findall(r'^- .*\n(?:^ +\S.*\n)*', c.group(0), flags=re.M), key=names)), m.group(0), flags=re.M)
    return s[:m.start()] + new + s[m.end():]


def main():
    old = open(F, encoding='utf-8').read()
    new = ordered(links(old))
    if sys.argv[1:] == ['check']:
        print('CHANGELOG.md: ' + ('up to date' if new == old else 'run host/tools/changelog_links.py'))
        return new != old
    open(F, 'w', encoding='utf-8').write(new)
    return 0


if __name__ == '__main__':
    sys.exit(main())
