#!/usr/bin/env python3
"""corpusref.py - the corpora against their recorded results (increment 301): no original program is run or read.

  corpusref.py check  [-s SYSTEM] [-f CASE] [-v] [-n] CORPUS ...   run the programs of 3.3 and compare with compare/CORPUS/expected.txt;
                      a corpus with a host program (CANDIDATES 'host'): that one against the native one, on the same inputs (-n: not)
  corpusref.py record [-s SYSTEM] [-f CASE] CORPUS ...             write expected.txt (only for a change that is meant: CORP-4); every case runs twice

The roots: SHIP_ZEUS and SHIP_WEGA (default tmp/root.zeus, tmp/root.wega), made by host/tools/mkroot.py from the installed trees. The cases, the
starting files and one run of a case: corpusrun.py, whose functions do the work here; the case format: casefile.py.
JOBS: cases at a time. CORPUS_TMP: the work directories (default /dev/shm). REFDIR: DIR/CORPUS.txt instead of compare/CORPUS/expected.txt.

expected.txt, sorted by case, so that `git diff` shows what a change does:
  == CASE              the result is the same on both systems; == CASE (zeus), == CASE (wega): of one
  step N PROG: exit=S  the output of the step follows, then what it wrote on the diagnostic output
  file MODE NAME       a file left behind, its contents follow; "as given": as the case gave it, "as X": as the file X of the case or of the system
  " " TEXT             a line; "~" TEXT: one with other characters than ASCII, \\xNN, or shortened; "\\ no newline": it ends without
  " " ADDRESS HEX      a binary file; "*": the lines between are as the one above
What repeats is written once (short()):
  \\{TEXT*N}           in a line that starts with ~: TEXT stands N times here
  \\ N lines more, as the P above over and over      the addresses of a hex dump go on
"""
import concurrent.futures
import difflib
import fnmatch
import os
import re
import shutil
import signal
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.realpath(os.path.join(HERE, '..', '..'))
ROOTS = {x: os.environ.get('SHIP_' + x.upper()) or os.path.join(REPO, 'tmp', 'root.' + x) for x in ('zeus', 'wega')}
SCR = os.environ.get('CORPUS_TMP') or ('/dev/shm' if os.path.isdir('/dev/shm') else '/tmp') + '/corpusref.%d' % os.getuid()
REFDIR = os.environ.get('REFDIR')
for _s, _r in ROOTS.items():
    if not os.path.isdir(os.path.join(_r, 'bin')):
        sys.exit('corpusref: no root of %s at %s: host/tools/mkroot.py INSTALL %s %s' % (_s, _r, _s, _r))
os.environ.update(WEGA_ROOT=ROOTS['wega'], ZEUS_ROOT=ROOTS['zeus'], SHIP_WEGA=ROOTS['wega'], SHIP_ZEUS=ROOTS['zeus'], CORPUS_TMP='%s/%d' % (SCR, os.getpid()),
                  CORPUS_OBJECTS=os.path.join(REPO, 'compare', 'objects', 'out'))
sys.path.insert(0, HERE)
import corpusrun as cr  # noqa: E402


class Zlib:
    """zlib of corpusrun: every file it takes the checksum of is kept by it"""
    blobs = {}

    def __getattr__(self, n):
        return getattr(zlib, n)

    def crc32(self, data):
        c = zlib.crc32(data)
        self.blobs[(len(data), c)] = data
        return c


import zlib  # noqa: E402
cr.zlib = Zlib()


def text(data, out):
    """the lines of data, as the head says"""
    if not data:
        return
    ls = data.split(b'\n')
    last = ls.pop()
    for l, end in [(x, 1) for x in ls] + ([(last, 0)] if last else []):
        if all(32 <= c < 127 or c == 9 for c in l):
            out.append(' ' + l.decode('ascii'))
        else:
            out.append('~' + ''.join('\\\\' if c == 92 else chr(c) if 32 <= c < 127 or c == 9 else '\\x%02x' % c for c in l))
        if not end:
            out.append('\\ no newline')


def binary(d):
    return b'\0' in d or sum(not (32 <= c < 127 or c in (7, 8, 9, 10, 12, 13, 27)) for c in d) * 10 > len(d)


def hexdump(d, out):
    prev = None
    for i in range(0, len(d), 16):
        l = d[i:i + 16]
        if l == prev and i + 16 < len(d):
            if out[-1] != ' *':
                out.append(' *')
            continue
        prev = l
        out.append(' %06x  %-39s  %s' % (i, ' '.join(l[k:k + 2].hex() for k in range(0, len(l), 2)), ''.join(chr(c) if 32 <= c < 127 else '.' for c in l)))


TREE = {}	# the files of the tree of the system: (size, checksum): the first path


def tree_files(root):
    TREE.clear()
    for dp, dn, fn in os.walk(root):
        dn.sort()
        for f in sorted(fn):
            p = os.path.join(dp, f)
            if os.path.isfile(p) and not os.path.islink(p) and os.path.getsize(p) > 100:
                d = open(p, 'rb').read()
                TREE.setdefault((len(d), zlib.crc32(d)), p[len(root):])


LONG = re.compile(r'(\\x[0-9a-f]{2}|.)\1{63,}|((?:\\x[0-9a-f]{2}|[^\\]){2,40}?)\2{15,}')
HEX = re.compile(r' [0-9a-f]{6,}  ([0-9a-f]{2,4} )')


def line(l):
    if len(l) < 200 or l[0] not in ' ~' or HEX.match(l):
        return l
    b = l[1:].replace('\\', '\\\\') if l[0] == ' ' else l[1:]
    n = LONG.sub(lambda m: '\\{%s*%d}' % (m.group(1) or m.group(2), len(m.group(0)) // len(m.group(1) or m.group(2))), b)
    return l if n == b else '~' + n


def short(ls):
    ls = [line(l) for l in ls]
    key = [l[l.index('  ') + 2:] if HEX.match(l) else l for l in ls]
    free = [l[:1] in ' ~' and l != ' *' for l in ls]	# output and contents only, never the lines of the form itself
    out = []
    last = {}
    i = 0
    n = len(ls)
    while i < n:
        best = (0, 0)
        p = i - last.get(key[i], i) if free[i] else 0
        if 0 < p <= 1024 and all(free[i - p:i]):
            j = i
            while j < n and free[j] and key[j] == key[j - p]:
                j += 1
            if j - i >= max(4, p):
                best = (j - i, p)
        for k in range(i, i + max(best[0], 1)):
            last[key[k]] = k
        if best[0]:
            out.append('\\ %d lines more, as the %d above over and over' % best)
            i += best[0]
        else:
            out.append(ls[i])
            i += 1
    return out


def render(r, indir):
    """a result as the lines of its block"""
    out = []
    there = {}
    made = set()
    for dp, dn, fn in os.walk(indir) if indir else []:
        dn.sort()
        for f in sorted(fn):
            p = os.path.join(dp, f)
            if os.path.isfile(p) and os.path.getsize(p):
                there.setdefault(open(p, 'rb').read(), os.path.relpath(p, indir))
    for s in r['steps']:
        head, _, body = s.partition('\n')
        out.append(head)
        text(body.encode('utf-8', 'surrogateescape') if any(ord(c) > 255 for c in body) else body.encode('latin-1'), out)
    for l in r['tree'].split('\n') if r['tree'] else []:
        m = re.match(r'f (\d+) (\d+) ([0-9a-f]{8}) (\d+) (.*)$', l, re.S)
        if not m:
            out.append(l)
            continue
        d = cr.zlib.blobs[(int(m.group(2)), int(m.group(3), 16))]
        p = os.path.join(indir, m.group(5)) if indir and not m.group(5).startswith('/') else ''
        given = os.path.isfile(p) and open(p, 'rb').read() == d
        k = (int(m.group(2)), int(m.group(3), 16))
        if not given and d in there:
            given = ' as %s%s' % (there[d], '' if there[d] in made else ' given')
        elif not given and k in TREE:
            given = ' as %s' % TREE[k]
        out.append('file %s %s%s%s' % (m.group(1), m.group(5), ' links=' + m.group(4) if m.group(4) != '1' else '', (given if given is not True else ' as given') if given else ' empty' if not d else ''))
        if not given and d:	# the next one with the same bytes refers to this one
            there[d] = m.group(5)
            made.add(m.group(5))
        if not given:
            (hexdump if binary(d) else text)(d, out)
    for u in r.get('undeclared', []):
        out.append('undeclared write ' + u)
    return short(out)	# what repeats once (short.py)


def jobs(cfg, system, filt):
    """(label, function that gives the starting files, case, variant) of every case of the system"""
    for cname, cdir in cr.cases(cfg):
        case = cr.parse_case(open(os.path.join(cdir, 'case')).read(), cname)
        case['_dir'] = cdir
        yield cname, (lambda t, d=os.path.join(cdir, 'in'): d), case
    if hasattr(cfg, 'generate'):
        for g in cfg.generate(cr.Gen()):
            if not filt or filt in g.name:
                case = cr.parse_case(g.text, g.name)
                case['_dir'] = None
                yield g.name, g.indir, case


keep_dirs = os.environ.get('CORPUS_KEEP')	# DIR/CORPUS/SYSTEM/CASE.N/{native,host}: what both programs left behind, where they differ


def run(name, system, filt, twice, host):
    """{label: the lines} of the corpus on the system, what went wrong, the number of cases of the host program (host: run it too)"""
    cfg = cr.load(name)
    if system not in cr.systems(cfg):
        return {}, [], 0
    binary = getattr(cfg, 'CANDIDATES', {}).get('host') if host else None
    binary = binary and os.path.join(REPO, binary)
    if binary and not os.path.exists(binary):
        return {}, ['%s: the host program is not built' % binary], 0
    if isinstance(cfg.ORIG, dict):
        cfg.ORIG = cfg.ORIG[system]
    cfg.CANDPATH = cfg.ORIG
    cr.ROOT = ROOTS[system]	# ROOT: what $WEGA_ROOT is in a host line
    cr.SYSNAME = system
    cr.SYSENV = {k: v for k, v in dict(cr.SYSTEMS[system][1], **getattr(cfg, 'ENV', {})).items() if v is not None}
    work = os.path.join(cr.WORK, cfg.NAME + '.' + system)
    tree_files(ROOTS[system])
    todo = []
    for cname, getin, case in jobs(cfg, system, filt):
        if (filt and filt not in cname) or system not in cr.case_systems(case, cfg, cname):
            continue
        for vi, var in enumerate(case['variants'] or [{'env': {}, 'words': []}]):
            vt = ' '.join(['%s=%s' % kv for kv in var['env'].items()] + var['words'])
            todo.append((cname + ('[%s]' % vt if vt else ''), '%s.%d' % (cname.replace('/', '_'), vi), getin, case, var))
    bad = []
    native = []
    same, known = [], set()	# of the cases of HOST_KNOWN: without a difference (of all variants: the entry goes), with one

    def host_one(label, base, indir, case, var, r1, rd1):
        """the host program on the same case, against the result of the native one"""
        rd = os.path.join(work, 'host', base)
        r1 = {'steps': r1['steps'], 'tree': r1['tree']}
        keep = cfg.host_keep(rd1) if hasattr(cfg, 'host_keep') else None
        r2 = cr.run_case(cfg, indir, case, var, 'host', binary, rd)
        native.append(label)
        why = next((w for p, w in getattr(cfg, 'HOST_KNOWN', {}).items() if fnmatch.fnmatchcase(label.split('[')[0], p)), None)
        if r1 == {'steps': r2['steps'], 'tree': r2['tree']}:
            if why:
                same.append((label.split('[')[0], why))
        elif why:
            known.add(label.split('[')[0])
        elif not (hasattr(cfg, 'host_fixed') and cfg.host_fixed(label.split('[')[0], r1, r2, keep, rd)):
            bad.append('%s (%s): HOST differs from native: %s' % (label, system, cr.explain(r1, {'steps': r2['steps'], 'tree': r2['tree']})[0][:1500]))
            if keep_dirs:
                shutil.copytree(rd1, os.path.join(keep_dirs, name, system, base, 'native'), symlinks=True, dirs_exist_ok=True)
                shutil.copytree(rd, os.path.join(keep_dirs, name, system, base, 'host'), symlinks=True, dirs_exist_ok=True)
                for x, r in (('native', r1), ('host', r2)):
                    open(os.path.join(keep_dirs, name, system, base, 'steps.' + x), 'w', encoding='latin-1').write('\n'.join(r['steps']))
        clean(rd)

    def clean(rd):
        for d in (rd, rd + '.overlay', rd + '.prog', rd + '.hroot'):	# a case may leave a directory nobody may write
            for dp, dn, fn in os.walk(d):
                os.chmod(dp, 0o755)
            shutil.rmtree(d, ignore_errors=True)

    def one(j):
        label, base, getin, case, var = j
        given = os.path.join(work, 'in', base)
        indir = getin(given)
        if indir is None:
            return label, None
        res = []
        for k in range(1 + twice):
            rd = os.path.join(work, 'prog', base)
            r = cr.run_case(cfg, indir, case, var, 'prog', None, rd)
            res.append([re.sub(r'[\w/.-]*/%d/%s' % (os.getpid(), re.escape(rd.split('/%d/' % os.getpid(), 1)[-1])), '@CASE@', l) if '/%d/' % os.getpid() in l else l for l in render(r, indir)])	# the directory of the case: another one in every run
            e = cr.check_expect(case, r, rd)
            if k == 0 and binary and not (cr.mline(case, 'user') is not None or any(fnmatch.fnmatchcase(label.split('[')[0], p) for p in getattr(cfg, 'NATIVE_NA', ())) or
                                          system == 'wega' and 'zeus' in (case['system'] or cr.systems(cfg))):	# (the same program on both)
                host_one(label, base, indir, case, var, r, rd)
            clean(rd)
        clean(given)
        obj = os.path.join(REPO, 'compare', 'objects')
        if obj and any(obj in l for l in res[0]):	# a message about it: the case did not get its file
            bad.append('%s (%s): a file of compare/objects is missing: %s' % (label, system, [l for l in res[0] if obj in l][0][:200]))
        if e:
            bad.append('%s (%s): %s' % (label, system, '; '.join(e)[:300]))
        if twice and res[0] != res[1]:
            bad.append('%s (%s): UNSTABLE\n    %s' % (label, system, '\n    '.join(list(difflib.unified_diff(res[0], res[1], lineterm='', n=0))[2:10])))
        return label, res[0]
    with concurrent.futures.ThreadPoolExecutor(max(int(os.environ.get('JOBS', '3')), getattr(cfg, 'JOBS', 0))) as ex:
        res = dict(ex.map(one, todo))
    if not todo and not filt:
        bad.append('%s: no case at all' % system)
    for k, v in res.items():
        if v is None:
            bad.append('%s (%s): SKIPPED, no input could be made' % (k, system))
    for k, w in sorted(set(same)):
        if k not in known:
            bad.append('%s (%s): HOST_KNOWN says %s, but the host program does the same as the native one' % (k, system, w))
    shutil.rmtree(work, ignore_errors=True)
    return {k: v for k, v in res.items() if v is not None}, bad, len(native)


def load(p):
    """{(label, system or ''): the lines}"""
    d = {}
    cur = None
    for l in open(p, encoding='ascii').read().split('\n')[:-1] if os.path.exists(p) else []:
        if l.startswith('== '):
            m = re.match(r'== (.*?)(?: \((zeus|wega)\))?$', l)
            cur = d.setdefault((m.group(1), m.group(2) or ''), [])
        elif cur is not None:
            cur.append(l)
    return d


def main():
    a = sys.argv[1:]
    if not a or a[0] not in ('check', 'record'):
        print(__doc__)
        return 2
    mode = a.pop(0)
    only = filt = None
    show = 12
    host = True
    while a and a[0][0] == '-':
        o = a.pop(0)
        if o == '-s':
            only = a.pop(0)
        elif o == '-f':
            filt = a.pop(0)
        elif o == '-v':
            show = 400
        elif o == '-n':
            host = False
    os.umask(0o022)
    signal.signal(signal.SIGINT, cr.stopped)	# as main of corpusrun: what the steps inherit does not depend on the caller
    signal.signal(signal.SIGTERM, cr.stopped)
    signal.signal(signal.SIGQUIT, signal.SIG_DFL)
    signal.signal(signal.SIGHUP, lambda n, f: None)
    signal.pthread_sigmask(signal.SIG_SETMASK, [])
    sys.stdout.reconfigure(line_buffering=True)
    if REFDIR:
        os.makedirs(REFDIR, exist_ok=True)
    rc = 0
    for name in a:
        t = time.monotonic()
        f = '%s/%s.txt' % (REFDIR, name) if REFDIR else os.path.join(REPO, 'compare', name, 'expected.txt')
        res = {}
        native = 0
        bad = []
        for s in [only] if only else ['zeus', 'wega']:
            r, b, k = run(name, s, filt, mode == 'record', host and mode == 'check')
            bad += b
            native += k
            if r:
                res[s] = r
        if mode == 'record':
            old = load(f) if filt or only else {}
            for s, r in res.items():
                for k, v in r.items():
                    if (k, '') in old:	# one for both: apart, together again below when they are the same
                        x = old.pop((k, ''))
                        old[(k, 'zeus')], old[(k, 'wega')] = x, x
                    old[(k, s)] = v
            for k, s in list(old):
                if s == 'zeus' and old.get((k, 'wega')) == old[(k, s)]:
                    old[(k, '')] = old.pop((k, s))
                    del old[(k, 'wega')]
            with open(f, 'w', encoding='ascii') as o:
                for (k, s), v in sorted(old.items()):
                    o.write('\n'.join(['== %s%s' % (k, ' (%s)' % s if s else '')] + v) + '\n')
            both = sum(not s for k, s in old)
            print('%s: %d results, %d of both systems; %d KB, %d problems, %.0f s' % (name, len(old), both, os.path.getsize(f) // 1024, len(bad), time.monotonic() - t))
        else:
            ref = load(f)
            n = d = 0
            for s in [only] if only else ['zeus', 'wega']:
                r = res.get(s, {})
                for k, v in r.items():
                    n += 1
                    w = ref.get((k, s), ref.get((k, '')))
                    if w != v:
                        d += 1
                        print('DIFF %s %s (%s)%s' % (name, k, s, ': no recorded result' if w is None else ''))
                        for l in list(difflib.unified_diff(w or [], v, 'recorded', 'now', lineterm='', n=2))[2:2 + show] if w is not None else []:
                            print('    ' + l)
                if not filt:
                    for k, s2 in ref:
                        if k not in r and s2 in ('', s):
                            d += 1
                            print('DIFF %s %s (%s): recorded, but no case' % (name, k, s))
            if not n:
                print('DIFF %s: no case' % name)
                d = 1
            print('%s: %d of %d as recorded%s, %.0f s' % (name, n - d, n, ', %d cases on the host too' % native if native else '', time.monotonic() - t))
            rc |= d > 0
        for b in bad:
            print('  ' + b)
        rc |= bool(bad)
    shutil.rmtree(os.environ['CORPUS_TMP'], ignore_errors=True)
    return rc


if __name__ == '__main__':
    sys.exit(main())
