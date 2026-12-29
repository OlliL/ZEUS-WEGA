#!/usr/bin/env python3
"""changelog_links.py [check]: the issue numbers of CHANGELOG.md as links. GitHub links a bare #123 in issues and commits only, not in a
file of the repository: every #123 becomes [#123], and the list of the addresses at the end of the file is made new.
check: only says whether the file is up to date (exit status 1 when not)."""
import os
import re
import sys

F = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'CHANGELOG.md')
URL = 'https://github.com/OlliL/ZEUS-WEGA/issues/'


def links(s):
    s = re.sub(r'\n*(^\[#\d+\]: .*\n?)+\Z', '\n', s, flags=re.M)
    s = re.sub(r'(?<![\[\w&/])#(\d+)\b', r'[#\1]', s)
    n = sorted({int(x) for x in re.findall(r'\[#(\d+)\]', s)})
    return s.rstrip('\n') + '\n\n' + ''.join('[#%d]: %s%d\n' % (x, URL, x) for x in n)


def main():
    old = open(F, encoding='utf-8').read()
    new = links(old)
    if sys.argv[1:] == ['check']:
        print('CHANGELOG.md: ' + ('up to date' if new == old else 'run host/tools/changelog_links.py'))
        return new != old
    open(F, 'w', encoding='utf-8').write(new)
    return 0


if __name__ == '__main__':
    sys.exit(main())
