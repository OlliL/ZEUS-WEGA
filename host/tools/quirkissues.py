#!/usr/bin/env python3
"""quirkissues.py - the quirks of host/KNOWLEDGE.md as GitHub issues of ZEUS-WEGA (increment 195, step "The quirks as GitHub
issues", taken forward 2026-12-21, owner).

  quirkissues.py prepare            one template per quirk, tmp/tmp/quirk-issues/Qnnnn.json (not in git), its mark [Qnnnn] in front of
                                    the program of its rows in KNOWLEDGE.md (runs once); from the two tables "Bugs and
                                    quirks of the originals" and "Quirks fixed in the shipped build"; the rows of both tables
                                    that describe the same quirk (the same program, a text alike) become one template; a row
                                    that has an issue already is left out
  quirkissues.py create [-n N]      the next N templates (default 50) as issues (gh issue create); after each issue its mark in
                                    KNOWLEDGE.md becomes the reference [#N](url), then the template goes
  quirkissues.py relabel [-n]       the issues made already get the labels and the title the templates have now (-n: only show);
                                    the prog: labels nobody uses any more are deleted
  quirkissues.py status             the templates left, the rows with and without an issue

Title `ORIGIN/PROGRAM: ...`; labels: the origin (`common`, `wega`, `zeus`: where the source lies, host/COVERAGE.md), the area
(`area:lib`, `area:toolchain`, `area:kernel`, `area:cmd`: GitHub finds labels only by their whole name), `prog:NAME` (a library
without its s and .a: libPW),
`fixed-in-shipped` (the quirk is in the second table). Every quirk is kept by the byte-identical build; an issue is closed when the
quirk is fixed (3.3). The kind of a quirk (bug, quirk, dead code, undefined) is not set: the text does not tell it reliably.
Done 2026-12-21 (#1 to #567); the tables were then deleted from KNOWLEDGE.md: prepare, create, relabel, status find no rows
any more (kept as the record of how the issues were made).
"""
import difflib
import json
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
KNOW = os.path.join(REPO, 'host', 'KNOWLEDGE.md')
DRAFTS = os.path.join(REPO, 'tmp', 'tmp', 'quirk-issues')
GH_REPO = 'OlliL/ZEUS-WEGA'
URL = 'https://github.com/%s/issues/' % GH_REPO
TABLES = (('## Bugs and quirks of the originals', 'kept'), ('## Quirks fixed in the shipped build', 'fixed-in-shipped'))
REF = re.compile(r'^\| \[#(\d+)\]\(' + re.escape(URL) + r'\d+\) ')
MARK = re.compile(r'^\| \[(Q\d{4})\] ')
PAUSE = 2.0		# seconds between two issues (GitHub limits the making of content)


def rows():
    """(table label, line number, line, cells) of every data row of the two tables"""
    lines = open(KNOW, encoding='utf-8').read().split('\n')
    out = []
    for head, label in TABLES:
        i = lines.index(head)
        j = i + 1
        while j < len(lines) and not lines[j].startswith('## '):
            l = lines[j]
            if l.startswith('| ') and not l.startswith('| Program ') and not re.match(r'^\|[-| ]+\|$', l):
                cells = [c.strip() for c in l.strip().strip('|').split(' | ')]
                out.append((label, j, l, cells))
            j += 1
    return out


def prog_of(cell):
    """the program of a row: a plain first word (`mount (`main`, ...)` -> mount), else the basename of its first `path`
    (`/bin/adb` -> adb)"""
    cell = MARK.sub('| ', REF.sub('| ', '| ' + cell))[2:]
    if cell and cell[0] != '`':
        p = cell.split()[0].rstrip(',')
    else:
        m = re.search(r'`([^`]+)`', cell)
        p = m.group(1) if m else 'unknown'
    p = os.path.basename(p.split()[0].rstrip('/')) or p
    p = re.sub(r'[^A-Za-z0-9_.+-]', '', p) or 'unknown'
    m = re.match(r'^s?(lib\w+?)(-v\d+)?\.a$', p)	# a library: one name for both forms (libPW.a, slibPW.a: libPW)
    return m.group(1) if m else p


def paths_of(cell):
    """the installed files a row names (`/bin/adb`, `/usr/lib/libcurses.a`), without the leading /"""
    return [p.lstrip('/') for p in re.findall(r'`(/[^`\s]+)`', cell)]


_COV = None


# programs that host/COVERAGE.md cannot place (no installed file of that name): (origin, path below src/ for the area)
SPECIAL = {
    'kernel': ('wega', 'uts'), 'sprofil': ('wega', 'uts'),
    '8-bit': ('wega', 'uts'),		# the coupling software of the 8-bit part (the drives, COPYDISK): the machine of WEGA
    'SCCS': ('common', 'cmd/sccs'), 'spellprog': ('common', 'cmd/spell'), 'oldlibc': ('common', 'lib/oldlibc'),
}
TOOLCHAIN = ('cmd/cc', 'cmd/cas', 'cmd/ld', 'cmd/sld', 'cmd/gld', 'cmd/plz', 'cmd/as')


def source(cell, prog):
    """(origin, area) of a row: origin common, wega or zeus, where the source lies; area lib, toolchain, kernel or cmd
    (host/COVERAGE.md: installed file -> source)"""
    global _COV
    if _COV is None:
        _COV = {}
        for l in open(os.path.join(REPO, 'host', 'COVERAGE.md'), encoding='utf-8'):
            m = re.match(r'^\| `([^`]+)` \| [^|]* \| `src/(common|wega|zeus)/([^`]+)`', l)
            if m:
                _COV[m.group(1)] = (m.group(2), m.group(3))
    hit = SPECIAL.get(prog)
    if hit is None:
        hit = next((_COV[p] for p in paths_of(cell) if p in _COV), None)
    if hit is None:
        hit = next((v for rel, v in _COV.items() if os.path.basename(rel) == prog), None)
    if hit is None:
        hit = next((v for rel, v in _COV.items() if re.match(r'^s?%s(-v\d+)?\.a$' % re.escape(prog), os.path.basename(rel))), None)
    if hit is None:		# a package whose programs have other names (doscopy: dosls, doscp, ...)
        hit = next((v for v in _COV.values() if ('/' + v[1] + '/').find('/%s/' % prog) >= 0 or
                    os.path.basename(v[1]) in (prog + '.c', prog + '.s')), None)
    if hit is None:
        raise SystemExit('no source found for %r (%s): add it to SPECIAL' % (prog, cell[:60]))
    side, path = hit
    area = ('lib' if path.startswith('lib/') else 'kernel' if path.startswith('uts') else
            'toolchain' if path.startswith(TOOLCHAIN) or path in ('cmd/gld.c', 'cmd/ranlib.c', 'cmd/nm.c', 'cmd/strip.c', 'cmd/size.c')
            else 'cmd')
    return side, area


# the same quirk in both tables, or a quirk of a compiler that the shipped build works around in a program (owner 2026-12-21):
# (the start of the quirk of the row of the second table, the start of the quirk of the row of the first table) -> one issue
MERGE = [
    ('plzcg compiles the LONG division for a divisor of 2^31', 'plzcg compiles the LONG division (ldiv, lmod, lshr'),
    ('the segment byte of the symbol _stkseg comes from the stack', '(a binary of Zilog) setsects calls putsym(7, "_stkseg"'),
    ('`jused` is not set back for the next section', '`jused` (list entries in use) is never set back'),
    ('"void function %s cannot return value" names the function', '`void f() { return 1; }`: "void function %s cannot return value"'),
    ('the usage message (awk without arguments) comes before syminit', '`if (*NR > 0)` before syminit has set NR'),
    ('a2 to a10 declared `char`', '`char *fmt, *a1, a2, ..., a10`'),
    ('the build of 07/82 (ccv0) indexes `t[maplow(a)-\'a\']', 'an element of an array of arrays whose column index holds an assignment'),
    ('`vlist[abs(HASH(PAIR(\'%\',0),NN))]` (v_pn)', 'the difference of an unsigned constant and an int constant is folded'),
]


def title_of(prog, text):
    t = unpipe(re.sub(r'`', '', text))
    m = re.search(r'[;:] ', t[30:])
    if m:
        t = t[:30 + m.start()]
    if len(t) > 90:
        t = t[:90].rsplit(' ', 1)[0].rstrip(',;:(') + ' …'
    t += ')' * max(0, t.count('(') - t.count(')'))
    return '%s: %s' % (prog, t)


def unkept(t):
    """the text of a rebuild cell without its leading "kept" (every quirk is kept by the byte-identical build)"""
    return re.sub(r'^[Kk]ept\b[;:,.]?\s*', '', t).strip()


def unpipe(t):
    return t.replace('\\|', '|')


def prepare():
    if any(REF.match(r[2]) or MARK.match(r[2]) for r in rows()):
        raise SystemExit('the tables have marks or issues already: prepare runs once (the marks name the templates)')
    os.makedirs(DRAFTS, exist_ok=True)
    for f in os.listdir(DRAFTS):
        os.remove(os.path.join(DRAFTS, f))
    rs = rows()
    first = [r for r in rs if r[0] == 'kept']
    second = [r for r in rs if r[0] == 'fixed-in-shipped']
    quirk = lambda r: r[3][1] if len(r[3]) > 1 else ''
    groups, joined, used = [], {}, set()
    for r in first:
        g = [r]
        groups.append(g)
        joined[r[1]] = g
    for a2, a1 in MERGE:
        r2 = [r for r in second if quirk(r).startswith(a2)]
        r1 = [r for r in first if quirk(r).startswith(a1)]
        if len(r2) != 1 or len(r1) != 1:
            raise SystemExit('MERGE: %d and %d rows for %r / %r' % (len(r2), len(r1), a2, a1))
        joined[r1[0][1]].append(r2[0])
        used.add(r2[0][1])
    for r in second:
        if r[1] not in used:
            groups.append([r])
    marks = {}
    for n, g in enumerate(groups, 1):
        r0 = g[0]
        prog = prog_of(r0[3][0])
        side, area = source(r0[3][0], prog)
        shipped = [r for r in g if r[0] == 'fixed-in-shipped']
        labels = sorted({side, 'area:' + area, 'prog:' + prog} | ({'fixed-in-shipped'} if shipped else set()))
        c0 = r0[3] + [''] * (4 - len(r0[3]))
        body = ['## Program', '', unpipe(c0[0]), '', '## Behaviour of the original', '', unpipe(c0[1]), '']
        if shipped:
            body += ['## Fixed in the shipped build', '']
            for r in shipped:
                c = r[3] + [''] * (4 - len(r[3]))
                if r is not r0:
                    body += ['%s: %s' % (unpipe(c[0]), unpipe(c[1])), '']
                if unkept(c[2]):
                    body += [unpipe(unkept(c[2])), '']
        ev = []
        for r in g:
            c = r[3] + [''] * (4 - len(r[3]))
            if c[3] and c[3] not in ev:
                ev.append(c[3])
        if r0[0] == 'kept' and unkept(c0[2]):
            body += ['## Notes', '', unpipe(unkept(c0[2])), '']
        body += ['## Evidence', ''] + ['- ' + unpipe(e) for e in ev] + ['']
        body += ['## Origin', '', 'Found while restoring WEGA 3.1 (tag `v3.1-wega`); formerly %s of `host/KNOWLEDGE.md` (%s).' % (
            'a row' if len(g) == 1 else 'rows', ', '.join('"%s"' % ('Bugs and quirks of the originals' if r[0] == 'kept'
                                                                  else 'Quirks fixed in the shipped build') for r in g)), '']
        t = {'title': '%s/%s: %s' % (side, prog, title_of(prog, quirk(r0)).split(': ', 1)[1]), 'labels': labels,
             'body': '\n'.join(body).rstrip() + '\n', 'rows': [r[2] for r in g]}
        mark = 'Q%04d' % n
        t['mark'] = mark
        with open(os.path.join(DRAFTS, mark + '.json'), 'w', encoding='utf-8') as fh:
            json.dump(t, fh, ensure_ascii=False, indent=1)
        marks.update({r[1]: mark for r in g})
    lines = open(KNOW, encoding='utf-8').read().split('\n')
    for ln, mark in marks.items():
        lines[ln] = '| [%s] %s' % (mark, lines[ln][2:])
    open(KNOW, 'w', encoding='utf-8').write('\n'.join(lines))
    print('%d templates (%d rows; %d rows of the second table joined to one of the first) in %s' % (
        len(groups), len(rs), len(used), DRAFTS))
    return 0


def gh(*a, inp=None):
    return subprocess.run(['gh'] + list(a), input=inp, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          universal_newlines=True)


_LABELS = None


def ensure_labels(labels):
    global _LABELS
    if _LABELS is None:
        r = gh('label', 'list', '--repo', GH_REPO, '--limit', '1000', '--json', 'name')
        _LABELS = {x['name'] for x in json.loads(r.stdout or '[]')}
    for l in labels:
        if l not in _LABELS:
            color = {'common': 'c5def5', 'wega': 'fef2c0', 'zeus': 'd4c5f9', 'fixed-in-shipped': 'bfd4f2', 'area:lib': 'f9d0c4', 'area:toolchain': 'c2e0c6', 'area:kernel': 'e99695', 'area:cmd': 'd4c5f9'}.get(l, 'ededed')
            r = gh('label', 'create', l, '--repo', GH_REPO, '--color', color)
            if r.returncode and 'already exists' not in r.stderr:
                raise SystemExit('label %s: %s' % (l, r.stderr.strip()))
            _LABELS.add(l)


def reference(mark, num):
    """the rows of KNOWLEDGE.md with the mark [Qnnnn] get [#num](url) in its place"""
    text = open(KNOW, encoding='utf-8').read()
    old = '| [%s] ' % mark
    if old not in text:
        raise SystemExit('mark %s not in KNOWLEDGE.md' % mark)
    open(KNOW, 'w', encoding='utf-8').write(text.replace(old, '| [#%d](%s%d) ' % (num, URL, num)))


def create(n):
    fs = sorted(f for f in os.listdir(DRAFTS) if f.endswith('.json')) if os.path.isdir(DRAFTS) else []
    if not fs:
        print('no templates left (prepare first?)')
        return 0
    # an issue made by a run whose answer got lost (network, ^C): its hidden mark is found in the latest issues, the template
    # is then only referenced, not made again (the list, not the search: the search index comes late)
    r = gh('issue', 'list', '--repo', GH_REPO, '--state', 'all', '--limit', '200', '--json', 'number,body')
    if r.returncode:
        print('gh issue list failed: %s' % r.stderr.strip()[:200])
        return 1
    made = {}
    for i in json.loads(r.stdout or '[]'):
        m = re.search(r'<!-- template (Q\d{4}) -->', i.get('body') or '')
        if m:
            made[m.group(1)] = i['number']
    done = 0
    for f in fs[:n]:
        p = os.path.join(DRAFTS, f)
        t = json.load(open(p, encoding='utf-8'))
        if '| [%s] ' % t['mark'] not in open(KNOW, encoding='utf-8').read():
            print('%s: its mark is not in KNOWLEDGE.md any more, skipped' % f)
            continue
        if t['mark'] in made:
            reference(t['mark'], made[t['mark']])
            os.remove(p)
            print('#%d %s (made before, its answer was lost: only referenced)' % (made[t['mark']], t['title']))
            continue
        ensure_labels(t['labels'])
        a = ['issue', 'create', '--repo', GH_REPO, '--title', t['title'], '--body-file', '-']
        for l in t['labels']:
            a += ['--label', l]
        r = gh(*a, inp=t['body'] + '\n<!-- template %s -->\n' % t['mark'])
        m = re.search(r'/issues/(\d+)', r.stdout)
        if r.returncode or not m:
            print('%s: gh failed: %s' % (f, (r.stderr or r.stdout).strip()[:200]))
            return 1
        num = int(m.group(1))
        reference(t['mark'], num)
        os.remove(p)
        done += 1
        print('#%d %s' % (num, t['title']))
        time.sleep(PAUSE)
    left = len(fs) - done
    print('%d issues made, %d templates left' % (done, left))
    return 0


def relabel(dry):
    """the issues made already: labels and title as the templates make them now (area, the name of a library); the prog:
    labels no issue uses any more are deleted"""
    want = {}
    for label, ln, line, cells in rows():
        m = REF.match(line)
        if not m or int(m.group(1)) in want:
            continue
        cell = REF.sub('| ', '| ' + cells[0])[2:]
        prog = prog_of(cell)
        side, area = source(cell, prog)
        want[int(m.group(1))] = (side, area, prog)
    r = gh('issue', 'list', '--repo', GH_REPO, '--limit', '1000', '--state', 'all', '--json', 'number,title,labels')
    cur = {i['number']: i for i in json.loads(r.stdout or '[]')}
    used = set()
    for n, (side, area, prog) in sorted(want.items()):
        i = cur.get(n)
        if not i:
            continue
        have = {l['name'] for l in i['labels']}
        new = {x for x in have if not x.startswith(('prog:', 'area:')) and x not in ('common', 'wega', 'zeus')} | {
            side, 'area:' + area, 'prog:' + prog}
        used |= new
        title = '%s/%s: %s' % (side, prog, i['title'].split(': ', 1)[1]) if ': ' in i['title'] else i['title']
        add, rem = sorted(new - have), sorted(have - new)
        if not add and not rem and title == i['title']:
            continue
        print('#%d %s %s %s' % (n, '+' + ','.join(add) if add else '', '-' + ','.join(rem) if rem else '',
                                 'title' if title != i['title'] else ''))
        if dry:
            continue
        ensure_labels(add)
        a = ['issue', 'edit', str(n), '--repo', GH_REPO]
        for l in add:
            a += ['--add-label', l]
        for l in rem:
            a += ['--remove-label', l]
        if title != i['title']:
            a += ['--title', title]
        r = gh(*a)
        if r.returncode:
            print('#%d: gh failed: %s' % (n, r.stderr.strip()[:200]))
            return 1
        time.sleep(PAUSE)
    used |= {l for f in os.listdir(DRAFTS) if f.endswith('.json') for l in json.load(open(os.path.join(DRAFTS, f)))['labels']}
    r = gh('label', 'list', '--repo', GH_REPO, '--limit', '1000', '--json', 'name')
    for l in sorted(x['name'] for x in json.loads(r.stdout or '[]')):
        if l.startswith('prog:') and l not in used:
            print('label %s: no issue, no template%s' % (l, '' if dry else ' (deleted)'))
            if not dry:
                gh('label', 'delete', l, '--repo', GH_REPO, '--yes')
    return 0


def status():
    rs = rows()
    withref = sum(1 for r in rs if REF.match(r[2]))
    marked = sum(1 for r in rs if MARK.match(r[2]))
    left = len([f for f in os.listdir(DRAFTS) if f.endswith('.json')]) if os.path.isdir(DRAFTS) else 0
    print('rows: %d with an issue, %d with a mark (template), %d with neither; templates left: %d' % (
        withref, marked, len(rs) - withref - marked, left))
    return 0


def main():
    a = sys.argv[1:]
    if a and a[0] == 'relabel':
        return relabel('-n' in a)
    if not a or a[0] not in ('prepare', 'create', 'status'):
        print(__doc__)
        return 2
    if a[0] == 'prepare':
        return prepare()
    if a[0] == 'status':
        return status()
    n = 50
    if len(a) > 2 and a[1] == '-n':
        n = int(a[2])
    return create(n)


if __name__ == '__main__':
    sys.exit(main())
