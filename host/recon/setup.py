#!/usr/bin/env python3
"""setup.py NAME [ORIG] - the mechanical start of the reconstruction of a nonsegmented program (host/HOWTO_reconstruct.md, chapter 3).

ORIG is the path below ORIG_ROOT (default bin/NAME; ORIG_ROOT=DIR in the environment names the tree the program comes from). In order:
  1. the SCCS lines of the original (the own source files, their versions and dates) and the stamp of its start-up;
  2. the System III source (tmp/sys3/usr/src/cmd/NAME.c or cmd/NAME/), copied unchanged to src/common/cmd/NAME.c or
     src/common/cmd/NAME/; an existing target is kept;
  3. compare/NAME/progcfg.py (kept when it exists), the inventory of the functions (inventory.py), the end of the own code OWN_LIM: the libc of
     the system built here is laid over the program; it starts at its first member of at least 32 bytes and the members right before it. A program
     linked with an older libc shares only a part of the members with ours (its printf is another one): then OWN_LIM lies too far behind, by some functions of
     the libc. It is a proposal, corrected by the listing (odis.py) and the call graph;
  4. compare/NAME/findings.json (own_table.py).
Prints a report. Writes only src/common/cmd/NAME.c (or NAME/), compare/NAME/ and tmp/tmp/NAME/inv.json. Exit status 1 when a step fails.
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import paths  # noqa: E402
import zcode  # noqa: E402
from sout import SOut  # noqa: E402

REPO = paths.REPO
SYS3 = os.path.join(REPO, 'tmp', 'sys3', 'usr', 'src', 'cmd')


def sccs(data):
    out = [m.group(1).decode('latin-1').strip() for m in re.finditer(rb'@\[\$\]([^\0\n]*)', data)]
    return [' '.join(t.split()[:4]) for t in out if t]


def copy_source(name):
    for src, dst in ((name + '.c', name + '.c'), (name, name)):
        p, q = os.path.join(SYS3, src), os.path.join(REPO, 'src', 'common', 'cmd', dst)
        if os.path.exists(q):
            return 'src/common/cmd/%s (kept)' % dst
        if os.path.exists(p):
            (shutil.copytree if os.path.isdir(p) else shutil.copy2)(p, q)
            return 'tmp/sys3/usr/src/cmd/%s -> src/common/cmd/%s' % (src, dst)
    return 'none in System III (then Plexus, System V, the unix-history-archive: SRC-1)'


def norm(t):
    return re.sub(r'%[0-9A-Fa-f]{1,8}\b', 'A', t)


def load(path):
    o = SOut(open(path, 'rb').read())
    c = o.segs[0]['code']
    return bytes(o.image)[:c], c


def members():
    """(name, code, instructions with the addresses masked) of every member of the libc of the system"""
    with tempfile.TemporaryDirectory(dir=paths.RECON_TMP) as d:
        shutil.copy(os.path.join(paths.WEGA_ROOT, 'lib', 'libc.a'), os.path.join(d, 'l.a'))
        subprocess.run([paths.EMU, '-r', paths.WEGA_ROOT, '/bin/ar', 'x', 'l.a'], cwd=d, capture_output=True, timeout=120, check=True)
        out = []
        for f in sorted(os.listdir(d)):
            if f.endswith('.o'):
                code, c = load(os.path.join(d, f))
                if c:
                    out.append((f[:-2], code, [norm(t) for _, t in zcode.insns(code, 0, c, False)]))
    return out


def libc_start(path):
    """(address, first member, bytes found, bytes from there) or None"""
    gc, cg = load(path)
    while cg > 1 and gc[cg - 2:cg] == b'\0\0':                   # E711: the code is padded with zeros to 256 bytes
        cg -= 2
    a = list(zcode.insns(gc, 0, cg, False))
    addr, text = [x for x, _ in a], [norm(t) for _, t in a]
    mem, walk = members(), []                                    # walk: (address, size, member)
    i = next(k for k, x in enumerate(addr) if x >= 0x10)         # behind the jump of crt0
    while i < len(a):
        fit = [(len(c), n, len(t)) for n, c, t in mem if text[i:i + len(t)] == t]
        if fit:
            size, n, k = max(fit)
            walk.append((addr[i], size, n))
            i += k
        else:
            i += 1
    k = next((n for n, w in enumerate(walk) if w[1] >= 32), None)
    if k is None:
        return None
    # the small members right before it, not a lone ret (the end of the own function before)
    while k > 0 and walk[k - 1][1] > 2 and walk[k - 1][0] + walk[k - 1][1] == walk[k][0]:
        k -= 1
    return walk[k][0], walk[k][2], sum(w[1] for w in walk[k:]), cg - walk[k][0]


PROGCFG = '''"""Configuration of the recon toolkit (host/recon/progcfg.py) for %(name)s (nonsegmented); written by host/recon/setup.py."""
NAME = '%(name)s'
ORIG = '%(orig)s'
%(root)sOWN_LIM = 0x%(lim)04x    # the end of the own code (crt0 and the program): %(why)s
%(strip)sCC = '/bin/cc'
'''


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    name = sys.argv[1]
    orig = sys.argv[2] if len(sys.argv) > 2 else 'bin/' + name
    path = os.path.join(paths.ORIG_ROOT, orig)
    data = open(path, 'rb').read()
    print('SCCS:     %s' % ('; '.join(sccs(data)) or '-'))
    if data[:2] not in (b'\xe7\x07', b'\xe7\x11'):
        sys.exit('stopped:  magic %s, not a nonsegmented program (E707, E711); a segmented one: progcfg.py by hand, own_table_seg2.py' % data[:2].hex())
    print('SOURCE:   %s' % copy_source(name))
    stripped = bool(SOut(data).flag & 1)
    cdir, tdir = os.path.join(REPO, 'compare', name), os.path.join(REPO, 'tmp', 'tmp', name)
    os.makedirs(cdir, exist_ok=True)
    os.makedirs(tdir, exist_ok=True)
    pc = os.path.join(cdir, 'progcfg.py')
    if os.path.exists(pc):
        print('PROGCFG:  kept')
    else:
        lc = libc_start(path)
        end = load(path)[1]
        why = '%s of the libc starts here' % lc[1] if lc else 'no member of the libc found, the end of the text'
        root = '' if paths.ORIG_ROOT == os.path.join(REPO, 'tmp', 'wega31_root') else 'ORIG_ROOT = %r\n' % (os.path.relpath(paths.ORIG_ROOT, REPO) if paths.ORIG_ROOT.startswith(REPO + '/') else os.path.abspath(paths.ORIG_ROOT))
        with open(pc, 'w') as f:
            f.write(PROGCFG % {'name': name, 'orig': orig, 'root': root, 'lim': lc[0] if lc else end, 'why': why,
                               'strip': 'ORIG_LIM = 0x10000  # the original is stripped\n' if stripped else ''})
        print('OWN_LIM:  0x%04x, %s%s' % (lc[0] if lc else end, why, '; %d of the %d bytes from there are members of our libc' % lc[2:] if lc else ''))
    print('STRIPPED: %s' % ('yes' if stripped else 'no'))
    env = dict(os.environ, RECON_PROG=name)
    inv = os.path.join(tdir, 'inv.json')
    with open(inv, 'w') as f:
        subprocess.run([sys.executable, os.path.join(HERE, 'inventory.py')], env=env, stdout=f, check=True)
    json.load(open(inv))
    r = subprocess.run([sys.executable, os.path.join(HERE, 'own_table.py'), inv], env=env, capture_output=True, text=True, check=True)
    print('FUNCTIONS: %s' % r.stdout.strip())


if __name__ == '__main__':
    main()
