#!/usr/bin/env python3
"""coverage.py [--zeus] [-o FILE] - what is missing in src/ for a complete WEGA installation (writes host/COVERAGE.md; --zeus:
the root of ZEUS 3.21 and the install tree of the ZEUS build, CHECK_TMP/install.zeus, host/COVERAGE_ZEUS.md).

One table per directory of the WEGA root. Status of a file:
  exact    a source exists and what it builds (make install) or its copy is byte-identical with the original
  partial  a source exists and its product is built (make install), but not identical (OPEN of checkall.sh)
  source   a source exists, nothing of it is built or installed yet
  sys3     no source yet, a file of the same name is in the System III tree (tmp/sys3): a start
  todo     no source, nothing to start from
The built files are taken from an install tree (INSTALL, default CHECK_TMP/install of checkall.sh: run `checkall.sh -b` first).
Compiler and libraries of a built file come from the commands of make (buildcmds.py, on the built tree beside INSTALL); one not
found is an error; for a file without source the dating of OLDCC_DATES.md
(D12: data layout of the compiler, D1: frame layout) is shown. Environment: WEGA (the WEGA root), SYS3, INSTALL.
"""
import filecmp
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
SRC = os.path.join(REPO, 'src')
sys.path.insert(0, HERE)
import buildcmds  # noqa: E402  (the commands of make: compiler and libraries of a file)
import placement  # noqa: E402  (the tree of increment 178: src/common, src/wega)


def newp(p):
    """the path below src/ now of the path p of the tree before increment 178 (cmd/..., lib/..., head/...)"""
    return placement.map_old('src/' + p, None)[4:]


def oldp(p):
    """p below src/ without its side (common/, wega/): the form of the rules below"""
    return p.split('/', 1)[1] if p.split('/', 1)[0] in ('common', 'wega', 'zeus') else p


def side(p):
    return p.split('/', 1)[0] if p.split('/', 1)[0] in ('common', 'wega', 'zeus') else 'common'
import paths  # noqa: E402
WEGA = os.environ.get('WEGA') or paths.WEGA_ROOT
SYS3 = os.environ.get('SYS3') or os.path.join(REPO, 'tmp', 'sys3')
INSTALL = os.environ.get('INSTALL') or os.path.join(os.environ.get('CHECK_TMP', '/tmp/wega_check'), 'install')
DATES = os.path.join(REPO, 'old', 'OLDCC_DATES.md')

# the sections, in order; a file goes to the first whose prefix it has
SECTIONS = [('root', ''), ('bin', 'bin/'), ('etc', 'etc/'), ('lib', 'lib/'), ('usr/bin', 'usr/bin/'), ('usr/lib', 'usr/lib/'),
            ('usr/sys', 'usr/sys/'), ('usr/other', 'usr/'), ('usr/include', 'usr/include/'), ('usr/man', 'usr/man/')]
LAST = ['usr/include', 'usr/man']
SKIP = ('tmp/', 'dev/', 'z/', '.wegafs-manifest.tsv')

# a built file whose source is not found by its name: root path -> the source (below src/)
SOURCE = {'bin/cc': 'cmd/cc', 'bin/scc': 'cmd/cc', 'bin/cas': 'cmd/cas', 'bin/ld': 'cmd/ld', 'bin/sld': 'cmd/sld',
          'bin/cp': 'cmd/mv.c', 'bin/ln': 'cmd/mv.c', 'bin/mv': 'cmd/mv.c', 'bin/pburn': 'cmd/pburn',
          'bin/hd': 'cmd/od.c', 'bin/rmail': 'cmd/mail.c',
          'bin/ex': 'cmd/ex', 'bin/edit': 'cmd/ex', 'bin/vi': 'cmd/ex', 'bin/view': 'cmd/ex',
          'lib/ex2.13strings': 'cmd/ex', 'usr/lib/ex2.13preserve': 'cmd/ex', 'usr/lib/ex2.13recover': 'cmd/ex',
          'usr/bin/strip': 'cmd/strip.c', 'usr/bin/ranlib': 'cmd/ranlib.c', 'bin/size': 'cmd/size.c',
          'lib/cpp': 'cmd/cc/cpp', 'lib/cparse': 'cmd/cc/cparse', 'lib/scparse': 'cmd/cc/cparse', 'lib/codgen': 'cmd/cc/codgen',
          'lib/scodgen': 'cmd/cc/codgen', 'lib/popt': 'cmd/cc/popt', 'lib/spopt': 'cmd/cc/popt', 'pb.image': 'cmd/BOOT0',
          'lib/libc.a': 'lib/libc', 'lib/crt0.o': 'lib/libc/nonseg/csu', 'lib/slibc.a': 'lib/libc', 'lib/scrt0.o': 'lib/libc/seg/csu', 'etc/dump': 'cmd/dump.c', 'etc/dumpdir': 'cmd/dumpdir.c',
          'etc/restor': 'cmd/restor.c', 'etc/umfs': 'cmd/mfs.sh', 'etc/mlf': 'cmd/mlf.sh',
          'etc/makelost+found': 'cmd/mlf.sh',
          'usr/lib/spell': 'cmd/spell', 'usr/lib/learn/tee': 'cmd/learn/tee.c'}


def files(root):
    out = []
    for dp, dn, fn in os.walk(root):
        for f in fn:
            p = os.path.join(dp, f)
            if os.path.isfile(p) and p[len(root):].lstrip('/') not in ('.complete', '.wegafs-manifest.tsv'):
                out.append(os.path.relpath(p, root))
    return sorted(out)


def kind(rel):
    if rel.startswith('usr/man/'):
        return 'man'
    if rel.startswith('usr/include/'):
        return 'header'
    try:
        d = open(os.path.join(WEGA, rel), 'rb').read(512)
    except OSError:
        return '?'
    if d[:2] in (b'\xe7\x07', b'\xe7\x11', b'\xe6\x07', b'\xe7\x01', b'\xe7\x05', b'\xe7\x09', b'\xe7\x0b'):
        return 'binary %s' % d[:2].hex().upper()
    if d[:1] in (b'\xe6', b'\xe7') and len(d) > 1:
        return 'binary %s' % d[:2].hex().upper()
    if d[:2] == b'\xff\x65':
        return 'archive'
    if d and sum(1 for c in d if 32 <= c < 127 or c in (9, 10, 13)) >= 0.95 * len(d):
        return 'text'
    return 'data'


def sys3_index():
    idx = {}
    if not os.path.isdir(SYS3):
        return idx
    for rel in files(SYS3):
        idx.setdefault(os.path.basename(rel), []).append(rel)
    return idx


def sys3_candidate(idx, rel, k):
    """a file of the System III tree that can be the start: for a binary the source of the same name (not a document)"""
    name = os.path.basename(rel)
    if k.startswith('binary') or k == 'archive':
        names = [name + e for e in ('.c', '.s', '.y', '.l', '.sh', '.f')]
    else:
        names = [name]
    cands = []
    for n in names:
        cands += [c for c in idx.get(n, []) if '/docs/' not in c and not c.startswith('usr/src/man/docs')]
    cands.sort(key=lambda p: (0 if p.startswith('usr/src') else 1, len(p)))
    return cands[0] if cands else None


_INSTALLS = None


def installed_by(rel):
    """the directory below src/ whose Makefile installs the root file rel ($(PREFIX)/rel, also through a variable that
    names a directory below $(PREFIX)), or None"""
    global _INSTALLS
    if _INSTALLS is None:
        _INSTALLS = []
        for dp, dn, fn in os.walk(SRC):
            if 'Makefile' not in fn:
                continue
            try:
                text = read_make(os.path.join(dp, 'Makefile'))	# with its parts (the install lines of src/common/cmd are there)
            except OSError:
                continue
            if '$(PREFIX)' not in text:
                continue
            for var, val in re.findall(r'^(\w+)\s*=\s*(\$\(PREFIX\)\S*)\s*$', text, re.M):
                text = text.replace('$(%s)' % var, val)
            _INSTALLS.append((os.path.relpath(dp, SRC), text))
    name = os.path.basename(rel)
    d = os.path.dirname(rel)
    for src, text in _INSTALLS:
        if src.startswith('wega/' if ZEUS else 'zeus/'):	# the other system installs nothing here
            continue
        if re.search(r'\$\(PREFIX\)/+%s(\s|$)' % re.escape(rel), text):
            return src
        if d and re.search(r'^\s*-?cp\b[^\n]*\b%s\b[^\n]*\$\(PREFIX\)/+%s/?\s*$' % (re.escape(name), re.escape(d)), text, re.M):
            return src
        # for f in a b c ; do cp $$f $(PREFIX)/d/$$f ; done (remote: putfile, getfile)
        for lst, line in re.findall(r'for\s+\w+\s+in\s+([^$;\n]+);(.*)$', text, re.M):
            if name in lst.split() and re.search(r'\$\(PREFIX\)/+%s/\$\$' % re.escape(d), line):
                return src
        # for f in $(LIST); do cp $$f $(PREFIX)/d/$$f; done
        for var, line in re.findall(r'for\s+\w+\s+in\s+\$\((\w+)\)(.*)$', text, re.M):
            if not re.search(r'\$\(PREFIX\)/+%s/\$\$' % re.escape(d), line):
                continue
            m = re.search(r'^%s\s*=((?:.*\\\n)*.*)$' % var, text, re.M)
            if m and name in m.group(1).replace('\\\n', ' ').split():
                return src
    return None


def find_source(rel):
    """the path below src/ of the source of a root file, or None"""
    p = (zeus_source(rel) if ZEUS else None) or data_source(rel)
    if p:
        return p
    p = _find_source(rel)
    return newp(p) if p else zeus_source(rel)	# WEGA too has a few from there (nroff, troff)


def data_source(rel):
    """data that a loop of the Makefile installs by whole directories: the lessons of learn (some by system), the lists of quiz;
    the empty files"""
    with open(os.path.join(SRC, 'common/etc/empty')) as f:	# the files made empty: a list, "MODE PATH" a line
        if rel in [l.split()[1] for l in f if l.strip()]:
            return 'common/etc/empty'
    for pre, dirs in (('usr/lib/learn/', ('zeus/cmd/learn/lessons/' if ZEUS else 'wega/cmd/learn/lessons/', 'common/cmd/learn/lessons/')),
                      ('usr/games/', ('common/cmd/games/',))):
        for d in dirs if rel.startswith(pre) else ():
            if '/' in rel[len(pre):] and os.path.isfile(os.path.join(SRC, d + rel[len(pre):])):
                return d + rel[len(pre):]
    for pre, d in (('usr/include/', 'head/'), ('usr/man/', 'man/')):	# what only this system has: a loop over ls installs it
        p = ('zeus/' if ZEUS else 'wega/') + d + rel[len(pre):]
        if rel.startswith(pre) and os.path.isfile(os.path.join(SRC, p)):
            return p
    return None


def zeus_source(rel):
    """a command of ZEUS with a source of its own in src/zeus/cmd goes before the one of WEGA with the same name"""
    if not re.match(r'^(bin|etc|usr/bin)/[^/]+$', rel):
        return None
    name = os.path.basename(rel)
    for p in ('zeus/cmd/%s.c' % name, 'zeus/cmd/%s.sh' % name):
        if os.path.exists(os.path.join(SRC, p)):
            return p
    for d in sorted(os.listdir(os.path.join(SRC, 'zeus', 'cmd'))):	# a directory: its Makefile makes the name in all (roff: nroff, troff)
        mk = os.path.join(SRC, 'zeus', 'cmd', d, 'Makefile')
        m = re.search(r'^all:(.*)$', read_make(mk), re.M) if os.path.exists(mk) else None
        if m and name in m.group(1).split():
            return 'zeus/cmd/' + d
    return None


def _find_source(rel):
    """the same in the paths of the tree before increment 178"""
    if rel in SOURCE:
        return SOURCE[rel]
    if rel.startswith('usr/include/'):
        p = 'head/' + rel[len('usr/include/'):]
        return p if os.path.exists(os.path.join(SRC, newp(os.path.join(p)))) else None
    if rel.startswith('usr/lib/font/'):
        return 'cmd/text/roff.d/fonts.d'
    if rel.startswith('usr/lib/term/'):
        return 'cmd/text/roff.d/terms.d'
    if rel.startswith('usr/lib/termv7/'):
        return 'cmd/text/roff.d/termv7.d'
    if rel.startswith('usr/man/'):
        p = 'man/' + rel[len('usr/man/'):]
        return p if os.path.exists(os.path.join(SRC, newp(os.path.join(p)))) else None
    name = os.path.basename(rel)
    if rel.startswith('etc/') and os.path.exists(os.path.join(SRC, newp(os.path.join(rel)))):
        return rel
    if os.path.exists(os.path.join(SRC, newp(os.path.join('cmd', name + '.sh')))):
        return 'cmd/%s.sh' % name
    if name.startswith('dos') and os.path.isdir(os.path.join(SRC, newp(os.path.join('cmd', 'doscopy')))) and rel.startswith('usr/bin/'):
        return 'cmd/doscopy'
    if name.startswith('sa.') and rel.count('/') == 0:
        return 'cmd/standalone'
    for e in ('.y', '.c'):		# a yacc source before the C file it makes (egrep.y -> egrep.c)
        if os.path.exists(os.path.join(SRC, newp(os.path.join('cmd', name + e)))):
            return 'cmd/%s%s' % (name, e)
    if os.path.isdir(os.path.join(SRC, newp(os.path.join('cmd', name)))):	# a directory only: not a program left built in src/common/cmd
        return 'cmd/%s' % name
    return None


def read_make(path):
    """a Makefile with its parts beside it: Make.vars and the parts by install directory, Make.bin.1, Make.usr.bin.1 ...
    (src/common/cmd: too much for the make of WEGA in one file)"""
    d = os.path.dirname(path)
    parts = sorted(f for f in os.listdir(d) if re.match(r'Make\.[\w.]+$', f)) if os.path.isdir(d) else []
    top = open(path, errors='replace').read()
    inc = [os.path.join(d, f) for f in re.findall(r'^include\s+(\S*/\S+)$', top, re.M)]	# src/zeus/cmd: ../../common/cmd/Make.vars
    return '\n'.join([top] + [open(p, errors='replace').read() for p in [os.path.join(d, f) for f in parts] + inc if os.path.exists(p)])


def dating():
    """OLDCC_DATES.md: path -> 'D12 old, D1 tight'"""
    d = {}
    try:
        for l in open(DATES, errors='replace'):
            c = [x.strip() for x in l.strip().strip('|').split('|')]
            if len(c) >= 10 and re.match(r'^[a-z]', c[0]) and '/' in c[0] or (len(c) >= 10 and c[0].startswith('bin/')):
                d[c[0]] = 'D12 %s, D1 %s' % (c[7], c[9])
    except OSError:
        pass
    return d


ZEUS = False


def main():
    global WEGA, INSTALL, ZEUS
    out = os.path.join(REPO, 'host', 'COVERAGE.md')
    a = sys.argv[1:]
    if a[:1] == ['--zeus']:	# the root of ZEUS 3.21 and the install tree of the ZEUS build (increment 207)
        ZEUS = True
        a = a[1:]
        WEGA = paths.ZEUS_ROOT
        INSTALL = os.environ.get('INSTALL') or os.path.join(os.environ.get('CHECK_TMP', '/tmp/wega_check'), 'install.zeus')
        out = os.path.join(REPO, 'host', 'COVERAGE_ZEUS.md')
    if a[:1] == ['-o']:
        out = a[1]
    if not os.path.isdir(INSTALL):
        print('coverage: no install tree %s (run checkall.sh -b first, or set INSTALL)' % INSTALL, file=sys.stderr)
        return 1
    idx = sys3_index()
    dates = {} if ZEUS else dating()	# OLDCC_DATES.md dates the binaries of WEGA
    tree = os.path.join(os.path.dirname(os.path.abspath(INSTALL)), 'tree', 'WEGA')	# beside the install tree (checkall.sh -b)
    if not os.path.isdir(tree):
        sys.exit('coverage.py: no built tree %s (run checkall.sh -b first)' % tree)
    made, lost = buildcmds.read('zeus' if ZEUS else 'wega', tree), []
    rows = {s[0]: [] for s in SECTIONS}
    for rel in files(WEGA):
        if rel.startswith(SKIP) or rel in SKIP:
            continue
        sec = None
        for s, pre in sorted(SECTIONS, key=lambda x: -len(x[1])):
            if pre and rel.startswith(pre):
                sec = s
                break
        if sec is None:
            sec = 'root' if '/' not in rel else None
        if sec is None:
            continue
        k = kind(rel)
        src = find_source(rel)
        orig = os.path.join(WEGA, rel)
        built = os.path.join(INSTALL, rel)
        cand = ''
        if os.path.exists(built):
            status = 'exact' if filecmp.cmp(orig, built, shallow=False) else 'partial'
            if not src:
                src = installed_by(rel) or '?'
        elif src:
            status = 'source'
        else:
            c = sys3_candidate(idx, rel, k)
            if c:
                status, cand = 'sys3', 'tmp/sys3/' + c
            else:
                status = 'todo'
        cc = lib = '-'
        if status in ('exact', 'partial') and (k.startswith(('binary', 'object')) or k == 'archive'):
            m = made.get(rel)
            if not m or m.lost or not m.tools:	# never a guess, never '-': the reader of the commands has to learn the case
                lost.append('%s: %s' % (rel, 'no command makes it' if not m else 'no compiler for ' + (' '.join(m.lost) or 'it')))
            else:
                cc = ', '.join(m.tools)
                lib = 'n/a (archive)' if k == 'archive' else 'n/a (object)' if m.kind == 'object' else ', '.join(m.libs) or 'none'
        if src == '?':
            m = made.get(rel)
            if m and m.where.startswith('src/'):
                src = re.sub(r'/build(/.*)?$', '', m.where[4:])
            else:
                lost.append('%s: no source' % rel)
        if status in ('sys3', 'todo') and k.startswith('binary'):
            cc = dates.get(rel, '-')
        rows[sec].append((rel, k, ('src/' + src) if src and status in ('exact', 'partial', 'source') else (cand or '-'), status, cc, lib))
    order = [s[0] for s in SECTIONS if s[0] not in LAST] + LAST
    anchor = lambda s: s.replace('/', '-')
    L = (['# ZEUS root and its sources', '', 'The same for the root of ZEUS 3.21 and the install tree of the ZEUS build (`coverage.py --zeus`, increment 207;',
          'partial: in host/OPEN_ZEUS; no dating of the binaries).', ''] if ZEUS else []) + ['# WEGA root and its sources', '',
         'Generated by `host/tools/coverage.py` (do not edit; run `checkall.sh -b` first for the install tree): what `src/` has for every',
         'file of the WEGA 3.1 root and what is still to do. **exact**: a source exists and its product (or copy) is byte-identical;',
         '**partial**: a source exists, the product is built and differs; **source**: a source exists, nothing is built from it',
         'yet; **sys3**: no source, a file of the same name is in',
         'the System III tree (a start); **todo**: nothing yet. Compiler and libc: of the build, for a file without source the dating',
         'of `old/OLDCC_DATES.md` (D12: data layout, D1: frame layout); an archive or an object is not linked (libc n/a).', '',
         '| Directory | files | exact | partial | source | sys3 | todo |', '|---|---|---|---|---|---|---|']
    tot = [0] * 6
    for s in order:
        r = rows[s]
        c = [len(r)] + [sum(1 for x in r if x[3] == st) for st in ('exact', 'partial', 'source', 'sys3', 'todo')]
        tot = [t + x for t, x in zip(tot, c)]
        L.append('| [%s](#%s) | %d | %d | %d | %d | %d | %d |' % ((s,) + (anchor(s),) + tuple(c)))
    L.append('| **all** | %d | %d | %d | %d | %d | %d |' % tuple(tot))
    L.append('')
    for s in order:
        r = rows[s]
        L += ['<a id="%s"></a>' % anchor(s), '## %s' % s, '']
        if s in LAST:
            L += ['| File | Source | Status |', '|---|---|---|']
            for rel, k, src, st, cc, lib in r:
                L.append('| `%s` | %s | %s |' % (rel, '`%s`' % src if src != '-' else '-', st))
        else:
            L += ['| File | Kind | Source | Status | Compiler | libc |', '|---|---|---|---|---|---|']
            for rel, k, src, st, cc, lib in r:
                L.append('| `%s` | %s | %s | %s | %s | %s |' % (rel, k, '`%s`' % src if src != '-' else '-', st, cc, lib))
        L.append('')
    if lost:	# the table is not written
        sys.exit('coverage.py: compiler or source not found (host/tools/buildcmds.py):\n  ' + '\n  '.join(lost))
    open(out, 'w').write('\n'.join(L))
    print('%s: %d files, exact %d, partial %d, source %d, sys3 %d, todo %d' % ((out,) + tuple(tot)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
