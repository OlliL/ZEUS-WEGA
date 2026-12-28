#!/usr/bin/env python3
"""mklayout.py check|write ROOT ...: the layouts of the kernel's structures (increment 162 step 5), measured with the system built:
the members of each structure of STRUCTS are read from its header below ROOT/usr/include/sys, a program that prints the offset and the size of
every member is compiled with ROOT/bin/scc and run under z8k-emu. The kernel and the programs that read its memory (ps, pstat, adb ...) are
compiled with these headers; the memory of the machine (mkmachine.py) and the user block of ptrace (z8k-emu trace.c) must have the same layout.
  kernel_layout.zeus.json     the table of mkmachine.py: {struct: {'size': N, 'members': {name: [offset, size, element size]}}}
  ../z8k-emu/ulayout.h        the members trace.c writes, USIZE and UBASE
check (checkall, after the build): both files are as measured below every ROOT, else exit status 1 and what differs; write: they are written, then the
emulator is to be built again. The offsets are never written by hand. kernel_layout.json is the table of WEGA 3.1 and is not measured any more.
Environment: EMU (default host/z8k-emu/z8k-emu)."""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TABLE = os.path.join(HERE, 'kernel_layout.zeus.json')
HEADER = os.path.join(HERE, '..', 'z8k-emu', 'ulayout.h')
# the members of struct user that trace.c writes
TRACE = ('u_uid', 'u_gid', 'u_ruid', 'u_rgid', 'u_tsize', 'u_dsize', 'u_ssize', 'u_signal', 'u_state', 'u_sep', 'u_segmented', 'u_fpstate')
# the headers in the order the kernel's sources include them (pstat.c, ps.c, df.c), and the structures measured
INCLUDES = ['param.h', 'signal.h', 'conf.h', 'tty.h', 'inode.h', 'text.h', 'proc.h', 'dir.h', 's.out.h', 'mmu.h',
            'user.h', 'file.h', 'mount.h', 'filsys.h', 'fblk.h', 'map.h', 'sysinfo.h']
STRUCTS = {'proc': 'proc.h', 'xproc': 'proc.h', 'user': 'user.h', 'inode': 'inode.h', 'text': 'text.h', 'file': 'file.h',
           'tty': 'tty.h', 'mount': 'mount.h', 'filsys': 'filsys.h', 'fblk': 'fblk.h', 'segd': 'mmu.h', 'clist': 'tty.h',
           'sysinfo': 'sysinfo.h'}


def members(text, name):
    """the members of struct name in the header text: [(member, is_array)]; a nested struct or union is one member"""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    # the kernel without the network, which is the one delivered: what stands under #ifdef INET is left out, its #else stays
    text = re.sub(r'(?m)^#ifdef INET\n((?:(?!#(?:else|endif)).*\n)*)(?:#else.*\n((?:(?!#endif).*\n)*))?#endif.*$', lambda m: m[2] or '', text)
    text = '\n'.join(l for l in text.split('\n') if not l.lstrip().startswith('#'))
    m = re.search(r'\bstruct\s+%s\s*\{' % name, text)
    if not m:
        raise SystemExit('mklayout: no struct %s' % name)
    i, depth, decl, out = m.end(), 1, '', []
    while depth:
        c = text[i]
        i += 1
        if c == '{':
            depth += 1
            if depth == 2:
                decl += ' {} '
            continue
        if c == '}':
            depth -= 1
            continue
        if depth > 1:
            continue
        if c != ';':
            decl += c
            continue
        d = decl.strip()
        decl = ''
        if not d:
            continue
        if '{}' in d:	# struct { ... } NAME, union { ... } NAME
            parts = [d.split('{}', 1)[1]]
        else:
            first = re.match(r'(unsigned\s+|signed\s+)?(struct\s+\w+|union\s+\w+|\w+)\s*', d)
            parts = d[first.end():].split(',')
        for p in parts:
            p = p.strip()
            n = re.search(r'(\w+)\s*(\[|$)', p.replace('*', ' '))
            if n:
                out.append((n.group(1), '[' in p))
    return out


def measure(root):
    """the layouts below root, and USIZE, UBASE"""
    emu = os.environ.get('EMU') or os.path.join(HERE, '..', 'z8k-emu', 'z8k-emu')
    head = os.path.join(root, 'usr', 'include', 'sys')
    w = tempfile.mkdtemp(prefix='mklayout.')
    try:
        src = ''.join('#include <sys/%s>\n' % h for h in INCLUDES if os.path.exists(os.path.join(head, h))) + 'main()\n{\n'
        for s, h in STRUCTS.items():
            src += '\tprintf("S %s %%d\\n", sizeof(struct %s));\n' % (s, s)
            for n, arr in members(open(os.path.join(head, h), encoding='latin-1').read(), s):
                e = '((struct %s *)0)->%s' % (s, n)
                src += '\tprintf("M %s %s %%ld %%d %%d\\n", (long)&%s, sizeof(%s), sizeof(%s));\n' % (
                    s, n, e, e, e + '[0]' if arr else e)
        src += '\tprintf("C USIZE %ld\\n", (long)USIZE);\n\tprintf("C UBASE %ld\\n", (long)UBASE);\n\texit(0);\n}\n'
        with open(os.path.join(w, 'lay.c'), 'w') as f:
            f.write(src)
        for a in (['/bin/scc', '-o', 'lay', 'lay.c'], ['./lay']):
            r = subprocess.run([emu, '-r', root] + a, cwd=w, capture_output=True, text=True, timeout=300)
            if r.returncode or not os.path.exists(os.path.join(w, 'lay')):
                raise SystemExit('mklayout: %s failed below %s:\n%s%s' % (a[0], root, r.stdout, r.stderr))
    finally:
        shutil.rmtree(w, ignore_errors=True)
    res = {s: {'size': 0, 'members': {}} for s in STRUCTS}
    con = {}
    for l in r.stdout.split('\n'):
        f = l.split()
        if f[:1] == ['S']:
            res[f[1]]['size'] = int(f[2])
        elif f[:1] == ['M']:
            res[f[1]]['members'][f[2]] = [int(f[3]) & 0xffff, int(f[4]), int(f[5])]
        elif f[:1] == ['C']:
            con[f[1]] = int(f[2])
    return res, con


def texts(res, con):
    """the two files"""
    t = '{\n' + ',\n'.join('  "%s": {"size": %d, "members": {%s}}' % (
        s, v['size'], ', '.join('"%s": %s' % (n, json.dumps(m)) for n, m in v['members'].items())) for s, v in res.items()) + '\n}\n'
    u = res['user']['members']
    h = ('/* ulayout.h - written by host/tools/mklayout.py, not by hand: the members of struct user that trace.c writes, as the kernel of src/ has them */\n'
         '#define UL_USIZE %d\t/* clicks of 256 bytes */\n#define UL_UBASE 0x%08XUL\n' % (con['USIZE'], con['UBASE'])
         + ''.join('#define %s %d\n' % (n.upper().replace('U_', 'UL_', 1), u[n][0]) for n in TRACE))
    return t, h


def read(p):
    return open(p).read() if os.path.exists(p) else ''


def main(args):
    if len(args) < 2 or args[0] not in ('check', 'write'):
        raise SystemExit(__doc__)
    bad = 0
    first = None
    for root in args[1:]:
        res, con = measure(os.path.abspath(root))
        t = texts(res, con)
        if args[0] == 'write' and first is None:
            for p, x in zip((TABLE, HEADER), t):
                with open(p, 'w') as f:
                    f.write(x)
        first = first or t
        for p, x in zip((TABLE, HEADER), t):
            if read(p) == x:
                continue
            bad = 1
            print('mklayout: %s is not as measured below %s; after a meant change: mklayout.py write ROOT, build z8k-emu again' % (os.path.relpath(p, os.path.join(HERE, '..')), root))
            if p == TABLE:
                old = json.loads(read(p) or '{}')
                for s, v in res.items():
                    o = old.get(s, {'size': None, 'members': {}})
                    d = ['size %s -> %s' % (o['size'], v['size'])] if o['size'] != v['size'] else []
                    d += ['%s %s -> %s' % (n, o['members'].get(n), v['members'].get(n)) for n in sorted(set(o['members']) | set(v['members'])) if o['members'].get(n) != v['members'].get(n)]
                    if d:
                        print('  struct %s: %s%s' % (s, '; '.join(d[:4]), ' ... (%d)' % len(d) if len(d) > 4 else ''))
    if not bad:
        print('mklayout: %d structures as measured below %d roots' % (len(STRUCTS), len(args) - 1))
    return bad


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
