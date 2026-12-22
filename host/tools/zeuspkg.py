#!/usr/bin/env python3
"""zeuspkg.py - the files of ZEUS 3.21 by package: the work list of increment 200, step 1.

Usage: zeuspkg.py [-o REPORT.md]      (default host/ZEUSPKG.md)

Every file of tmp/zeus321_root (and every file of tmp/wega31_root that ZEUS lacks) gets a package and its class
(wegarootcmp.py: same, strings only, newer SCCS revision, other content, only in ZEUS, only in WEGA). The package of a
file WEGA has too is the one its source has in src/ (host/COVERAGE.md: src/SIDE/cmd/NAME, src/SIDE/lib/NAME, head,
man, uts, etc); a file only ZEUS has goes by the rules of ZEUS_ONLY (path prefixes), else by the package of the files
of WEGA in its directory, else it is a command of its own (cmd/NAME). Per package: the counts, the bytes of ZEUS, the
compilers of the WEGA build (COVERAGE.md) and the build marks of the ZEUS binaries (host/recon/datemap.py: the crt0
stamps, the shipped libc of 09/83, D12 old/new).
"""
import argparse
import collections
import importlib.util
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'host', 'recon'))
import paths  # noqa: E402


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


cmp = _load('wegarootcmp', os.path.join(HERE, 'wegarootcmp.py'))
datemap = _load('datemap', os.path.join(REPO, 'host', 'recon', 'datemap.py'))

WEGA = os.path.join(REPO, 'tmp', 'wega31_root')
ZEUS = os.path.join(REPO, 'tmp', 'zeus321_root')
COVERAGE = os.path.join(REPO, 'host', 'COVERAGE.md')

# files only in ZEUS: (prefix of the path, package); the first that matches
ZEUS_ONLY = [
    ('usr/lib/learn/', 'cmd/learn'), ('usr/bin/learn', 'cmd/learn'),
    ('usr/man/', 'man'), ('usr/include/', 'head'),
    ('usr/sys/icp/', 'icp'), ('etc/icpcntrl', 'icp'), ('etc/icpload', 'icp'),
    ('usr/sys/', 'uts'), ('zeus', 'uts'), ('fpp.u.code', 'uts'), ('usr/stand/', 'cmd/standalone'),
    ('usr/games/', 'games'), ('dev/', 'dev'),
    ('usr/lib/uucp/', 'cmd/uucp'), ('usr/spool/uucp', 'cmd/uucp'), ('bin/uu', 'cmd/uucp'),
    ('usr/lib/acct/', 'cmd/acct'), ('bin/acctcom', 'cmd/acct'),
    ('usr/lib/libz8000.a', 'lib/libu8000'), ('usr/lib/slibz8000.a', 'lib/libu8000'),
    ('usr/lib/libacu.a', 'lib/libacu'), ('usr/lib/slibacu.a', 'lib/libacu'), ('usr/acu/', 'lib/libacu'),
    ('usr/lib/libdm.a', 'lib/libdm'), ('usr/lib/slibdm.a', 'lib/libdm'),
    ('usr/lib/vtz/', 'cmd/vtz'), ('usr/bin/vtzset', 'cmd/vtz'),
    ('usr/spool/queuer/', 'cmd/queuer'), ('usr/spool/at/', 'cmd/at'),
    ('usr/src/', 'usr/src'), ('usr/pub/voldump', 'cmd/voldump'),
    ('etc/utmp', 'data'), ('usr/adm/wtmp', 'data'), ('usr/spool/mail/', 'data'), ('usr/lib/cronlog', 'data'),
    ('.login', 'etc'), ('.logout', 'etc'), ('.profile', 'etc'),
]
MIXED = {'', 'bin', 'etc', 'lib', 'usr/bin', 'usr/lib', 'usr', 'usr/pub'}	# directories of many packages
# the stages of the work (owner 2026-12-22): 1 the compiler and all libraries (with the headers and the tools that make
# them), 2 the packages whose files are the same or differ only in the copyright and crt0 strings, 3 those with more
# changes than the strings, 4 the real further developments (a newer SCCS revision, files only in ZEUS); apart: the
# kernel, the manual pages, the frame of the release (device nodes, the lists .contents, data files, etc)
STAGE1 = {'head', 'cmd/cc', 'cmd/cas', 'cmd/ld', 'cmd/sld', 'cmd/ar', 'cmd/yacc', 'cmd/lex'}
APART = {'uts': 'kernel', 'icp': 'kernel', 'man': 'man', 'dev': 'frame', 'contents': 'frame', 'data': 'frame',
         'etc': 'frame', 'usr/src': 'frame', 'other': 'frame'}


def stage(k, n):
    if sum(n.values()) == n['only_wega']:
        return 'WEGA only'
    if k in STAGE1 or k.startswith('lib'):
        return '1'
    if k in APART:
        return APART[k]
    if n['newer'] or n['only_zeus']:
        return '4'
    return '3' if n['other'] else '2'


CLASSES = ['identical', 'strings', 'newer', 'other', 'only_zeus', 'only_wega']
TITLES = {'identical': 'same', 'strings': 'strings', 'newer': 'newer', 'other': 'other', 'only_zeus': 'only ZEUS',
          'only_wega': 'only WEGA'}


def coverage():
    """installed file of WEGA -> (source, compiler) from host/COVERAGE.md"""
    out = {}
    for line in open(COVERAGE, encoding='utf-8'):
        if not line.startswith('| `'):
            continue
        cells = [c.strip() for c in line.strip().strip('|').split(' | ')]
        f = cells[0].strip('`')
        if len(cells) >= 6:
            src, comp = cells[2].strip('`'), cells[4]
        else:
            src, comp = cells[1].strip('`'), '-'
        out[f] = (src, comp)
    return out


def package_of_source(src, f):
    p = src.split('/')
    if len(p) < 3 or p[0] != 'src':
        return 'other'
    kind = p[2]
    if kind == 'cmd':
        name = p[3] if len(p) > 3 else os.path.basename(f)
        return 'cmd/' + re.sub(r'\.(c|sh|y|l|s)$', '', name)
    if kind == 'lib':
        return 'lib/' + p[3] if len(p) > 3 else 'lib'
    return kind


def side_of_source(src):
    p = src.split('/')
    return p[1] if len(p) > 1 and p[0] == 'src' else '-'


def zeus_only_package(f, dirpkg):
    if os.path.basename(f) == '.contents':
        return 'contents'
    for pre, pkg in ZEUS_ONLY:
        if f.startswith(pre):
            return pkg
    d = os.path.dirname(f)
    while d not in MIXED:
        if d in dirpkg:
            return dirpkg[d]
        d = os.path.dirname(d)
    return 'cmd/' + os.path.basename(f)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('-o', default=os.path.join(REPO, 'host', 'ZEUSPKG.md'))
    a = ap.parse_args()
    cov = coverage()
    wfiles, zfiles = cmp.files_below(WEGA), cmp.files_below(ZEUS)
    # the package of a directory of WEGA (all its files from one package)
    bydir = collections.defaultdict(set)
    for f, (src, _) in cov.items():
        bydir[os.path.dirname(f)].add(package_of_source(src, f))
    dirpkg = {d: next(iter(s)) for d, s in bydir.items() if len(s) == 1 and d not in MIXED}
    libc = datemap.libc_names()
    pk = collections.defaultdict(lambda: {'n': collections.Counter(), 'bytes': 0, 'side': set(), 'comp': set(),
                                          'crt0': [], 'libc83': 0, 'bin': 0, 'd12': collections.Counter(), 'files': []})
    for f in sorted(wfiles | zfiles):
        inw, inz = f in wfiles, f in zfiles
        if f in cov:
            src, comp = cov[f]
            pkg, side = package_of_source(src, f), side_of_source(src)
        elif inz:
            pkg, side, comp = zeus_only_package(f, dirpkg), 'new', '-'
        else:
            pkg, side, comp = 'other', '-', '-'
        if inw and inz:
            c = cmp.classify(f, WEGA, ZEUS, True, True)
            c = c[0] if isinstance(c, tuple) else c
            c = c if c in ('identical', 'strings', 'newer') else 'other'
        else:
            c = 'only_zeus' if inz else 'only_wega'
        r = pk[pkg]
        r['n'][c] += 1
        r['side'].add(side)
        r['files'].append((f, c))
        if comp not in ('-', ''):
            r['comp'].add(comp)
        if inz:
            p = os.path.join(ZEUS, f)
            if os.path.isfile(p) and not os.path.islink(p):
                r['bytes'] += os.path.getsize(p)
                s = datemap.scan(p, libc) if not f.endswith('.o') else None
                if s:
                    r['bin'] += 1
                    if s['crt0']:
                        r['crt0'].append(s['crt0'][1])
                    r['libc83'] += 1 if s['libc83'] else 0
                    r['d12'][datemap.verdict(s)] += 1
    lines = ['# ZEUS 3.21 by package (generated)', '',
             'Generated by `host/tools/zeuspkg.py` (do not edit): every file of `tmp/zeus321_root` and every file of `tmp/wega31_root`',
             'that ZEUS lacks, by package (the work list of increment 200). Classes (`host/tools/wegarootcmp.py`): same (byte-identical),',
             'strings (only the copyright and crt0 strings differ), newer (a newer SCCS revision in ZEUS), other (another content),',
             'only ZEUS, only WEGA. Side: where the package of WEGA lies in `src/` (common, wega), `new` for one only ZEUS has.',
             'WEGA cc: the compilers of the WEGA build (`host/COVERAGE.md`). ZEUS binaries: the programs (s.out) of ZEUS in the',
             'package, the range of their crt0 stamps, how many have the libc of 09/83, D12 old/new (`host/recon/datemap.py`).',
             'Stage: the order of the work (owner 2026-12-22, `stage()`): 1 the compiler and all libraries, 2 same or strings only,',
             '3 strings and more, 4 the further developments (newer, only ZEUS); kernel, man, frame apart.', '',
             '| Package | Stage | Side | ZEUS files | ' + ' | '.join(TITLES[c] for c in CLASSES) +
             ' | ZEUS bytes | WEGA cc | ZEUS binaries | crt0 stamps | libc 09/83 | D12 |',
             '|---|---|---|---:|' + '---:|' * len(CLASSES) + '---:|---|---:|---|---:|---|']
    tot = collections.Counter()
    sorder = {'1': 0, '2': 1, '3': 2, '4': 3, 'kernel': 4, 'man': 5, 'frame': 6, 'WEGA only': 7}
    order = sorted(pk, key=lambda k: (sorder[stage(k, pk[k]['n'])], -(sum(pk[k]['n'].values()) - pk[k]['n']['only_wega']), k))
    nstage = collections.defaultdict(lambda: [0, 0, 0])
    for k in order:
        r = pk[k]
        nz = sum(r['n'].values()) - r['n']['only_wega']
        for c in CLASSES:
            tot[c] += r['n'][c]
        tot['bytes'] += r['bytes']
        tot['zeus'] += nz
        dates = sorted(r['crt0'], key=datemap.key)
        rng = (dates[0] if dates[0] == dates[-1] else '%s .. %s' % (dates[0], dates[-1])) if dates else '-'
        d12 = ', '.join('%s %d' % (v, n) for v, n in sorted(r['d12'].items())) or '-'
        st = stage(k, r['n'])
        nstage[st][0] += 1
        nstage[st][1] += nz
        nstage[st][2] += r['bytes']
        lines.append('| %s | %s | %s | %d | %s | %d | %s | %d | %s | %d | %s |' % (
            k, st, ', '.join(sorted(r['side'])), nz, ' | '.join(str(r['n'][c] or '') for c in CLASSES), r['bytes'],
            ', '.join(sorted(r['comp'])) or '-', r['bin'], rng, r['libc83'], d12) if r['bin'] else
            '| %s | %s | %s | %d | %s | %d | %s | | | | |' % (
            k, st, ', '.join(sorted(r['side'])), nz, ' | '.join(str(r['n'][c] or '') for c in CLASSES), r['bytes'],
            ', '.join(sorted(r['comp'])) or '-'))
    lines.append('| **all** (%d packages) | | | %d | %s | %d | | | | | |' % (
        len(pk), tot['zeus'], ' | '.join(str(tot[c]) for c in CLASSES), tot['bytes']))
    lines += ['', '## The stages', '', '| Stage | Packages | ZEUS files | ZEUS bytes |', '|---|---:|---:|---:|']
    lines += ['| %s | %d | %d | %d |' % (st, v[0], v[1], v[2]) for st, v in sorted(nstage.items(), key=lambda x: sorder[x[0]])]
    lines += ['', '## The files of each package', '']
    for k in sorted(pk):
        lines.append('- **%s**: %s' % (k, ', '.join('`%s` (%s)' % (f, TITLES[c]) for f, c in pk[k]['files'])))
    with open(a.o, 'w', encoding='utf-8') as out:
        out.write('\n'.join(lines) + '\n')
    print('%s: %d packages, %d files of ZEUS, %d only in WEGA' % (a.o, len(pk), tot['zeus'], tot['only_wega']))


if __name__ == '__main__':
    main()
