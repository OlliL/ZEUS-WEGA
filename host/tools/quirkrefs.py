#!/usr/bin/env python3
"""quirkrefs.py - the references to the quirk tables of host/KNOWLEDGE.md in the tree, turned to the GitHub issues of the
quirks (increment 178, step 7b; the issues: host/tools/quirkissues.py).

  quirkrefs.py scan [FILE]     every reference (KNOWLEDGE.md in src, old, compare, host but the increments): its program (by the
                               path of the file and the names beside it), the issues of that program, the best by the names
                               its text shares with the quirk; written as a TSV (default tmp/tmp/quirkrefs.tsv): file, line,
                               kind (quirk: the text names the quirk tables; other: another section of KNOWLEDGE.md), decision
                               (auto: one issue clearly; review: several or none), the issue, the candidates, the line
  quirkrefs.py apply [FILE]    the rows of the TSV with something in their column `issue` (auto, or filled in by hand: N, N,M or
                               prog:NAME): the reference in the line becomes "issue #N", "issues #N, #M" or "the issues labelled
                               prog:NAME"
Done 2026-12-21 (178 step 7b); the tables of KNOWLEDGE.md were deleted afterwards: kept as the record.
"""
import csv
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import quirkissues as Q  # noqa: E402

OUT = os.path.join(REPO, 'tmp', 'tmp', 'quirkrefs.tsv')
QUIRKY = re.compile(r'quirk|Quirks fixed|Bugs and', re.I)
STOP = {'the', 'and', 'for', 'with', 'its', 'not', 'that', 'this', 'are', 'from', 'into', 'but', 'one', 'when', 'which', 'what',
        'than', 'has', 'was', 'each', 'after', 'before', 'only', 'also', 'every', 'bin', 'lib', 'usr', 'etc', 'kept', 'shipped',
        'quirks', 'quirk', 'knowledge', 'host', 'original', 'originals', 'src', 'common', 'wega', 'cmd', 'see', 'row', 'table'}
# the reference in a line: KNOWLEDGE.md with what names the table or the program behind it
REF = re.compile(r'(?:host/)?KNOWLEDGE\.md`?(?:,? ?(?:the )?(?:"?(?:Bugs and quirks of the originals|Quirks fixed in the shipped build)"?'
                 r'|shipped quirks|quirks)(?: of [^);,"]*)?)?')


def toks(s):
    return {w.lower() for w in re.findall(r'[A-Za-z_][A-Za-z0-9_.]{2,}', s)} - STOP


def issues():
    """the issues of the quirk tables: number -> (program, text of its rows)"""
    out = {}
    for label, ln, line, cells in Q.rows():
        m = Q.REF.match(line)
        if not m:
            continue
        n = int(m.group(1))
        cell = Q.REF.sub('| ', '| ' + cells[0])[2:]
        prog = Q.prog_of(cell)
        p, t = out.get(n, (prog, ''))
        out[n] = (p, t + ' ' + ' '.join(cells))
    return out


def programs_of(path, text):
    """the programs a file and its text are about"""
    ps = set()
    p = path.split('/')
    if p[0] == 'compare' and len(p) > 2:
        ps.add(p[1])
    if p[0] == 'src' and len(p) > 3:
        rel = '/'.join(p[2:])
        if Q._COV is None:
            Q.source('`/bin/cat`', 'cat')		# loads host/COVERAGE.md
        for inst, (side, src) in Q._COV.items():
            if rel.startswith(src.rstrip('/') + '/') or rel == src:
                ps.add(Q.prog_of('`/%s`' % inst))
        if p[2] == 'lib' and len(p) > 3:
            ps.add(Q.prog_of('`/%s.a`' % p[3]))
    if p[0] in ('host', 'old') and len(p) > 2:
        for x in p[1:-1]:
            ps.add(x)
        if p[1] == 'cc' and len(p) > 2:
            ps.add(p[2])
    for m in re.findall(r'/(?:bin|lib|etc|usr/bin|usr/lib)/([\w.+-]+)', text):
        ps.add(Q.prog_of('`/x/%s`' % m))
    return ps


def scan(out):
    iss = issues()
    byprog = {}
    for n, (p, t) in iss.items():
        byprog.setdefault(p, []).append(n)
    r = subprocess.run(['git', 'grep', '-n', 'KNOWLEDGE', '--', 'src', 'old', 'compare', 'host', ':!host/KNOWLEDGE.md',
                        ':!host/increments', ':!host/PLZ', ':!host/tools/quirkrefs.py', ':!host/tools/quirkissues.py'],
                       cwd=REPO, stdout=subprocess.PIPE, universal_newlines=True)
    rows = []
    cache = {}
    for l in r.stdout.splitlines():
        f, ln, text = l.split(':', 2)
        ln = int(ln)
        if f not in cache:
            cache[f] = open(os.path.join(REPO, f), encoding='utf-8', errors='replace').read().split('\n')
        ctx = ' '.join(cache[f][max(0, ln - 4):ln + 2])
        i = text.find('KNOWLEDGE')
        kind = 'quirk' if QUIRKY.search(text[i:i + 90]) else 'other'
        progs = programs_of(f, ctx)
        cands = sorted({n for p in progs for n in byprog.get(p, [])})
        ct = toks(ctx)
        sc = sorted(((len(ct & toks(iss[n][1])) / max(1, len(ct | toks(iss[n][1]))), n) for n in cands), reverse=True)
        decision, issue = 'review', ''
        if kind == 'quirk' and sc:
            if len(sc) == 1 or (sc[0][0] >= 0.08 and sc[0][0] >= 2 * sc[1][0]):
                decision, issue = 'auto', str(sc[0][1])
        elif kind == 'other':
            decision = 'other'
        rows.append([f, ln, kind, decision, issue, ' '.join('#%d:%.2f' % (n, s) for s, n in sc[:4]), text.strip()[:200]])
    with open(out, 'w', newline='') as fh:
        w = csv.writer(fh, delimiter='\t')
        w.writerow(['file', 'line', 'kind', 'decision', 'issue', 'candidates', 'text'])
        w.writerows(rows)
    from collections import Counter
    print(out, dict(Counter((x[2], x[3]) for x in rows)))
    return 0


def apply(path):
    n = 0
    rows = list(csv.DictReader(open(path), delimiter='\t'))
    byfile = {}
    for r in rows:
        v = r['issue'].strip()
        if v:
            byfile.setdefault(r['file'], []).append((int(r['line']), v))
    for f, refs in byfile.items():
        p = os.path.join(REPO, f)
        lines = open(p, encoding='utf-8').read().split('\n')
        for ln, v in refs:
            if v.startswith('prog:'):
                txt = 'the issues labelled %s' % v
            else:
                ns = [x.strip().lstrip('#') for x in v.split(',')]
                txt = ('issue #%s' if len(ns) == 1 else 'issues #%s') % ', #'.join(ns)
            new, k = REF.subn(txt, lines[ln - 1], count=1)
            if k:
                lines[ln - 1] = new
                n += 1
            else:
                print('%s:%d: no reference found' % (f, ln))
        open(p, 'w', encoding='utf-8').write('\n'.join(lines))
    print('%d references turned to issues' % n)
    return 0


def main():
    a = sys.argv[1:]
    if a[:1] == ['scan']:
        return scan(a[1] if len(a) > 1 else OUT)
    if a[:1] == ['apply']:
        return apply(a[1] if len(a) > 1 else OUT)
    print(__doc__)
    return 2


if __name__ == '__main__':
    sys.exit(main())
