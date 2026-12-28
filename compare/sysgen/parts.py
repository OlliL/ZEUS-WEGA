#!/usr/bin/env python3
"""parts.py LAYER ROOT: what sysgen made, against what the system was delivered with (increment 301): the kernel, the boot program and dev/LIB2 in words, so that
the recorded result does not change with every change of the kernel. No addresses, no sizes: they move with it."""
import os
import sys

sys.path.insert(0, os.path.join(os.environ['WEGA_HOST'], 'tools'))
import sout  # noqa: E402
import war  # noqa: E402


def rd(*p):
    p = os.path.join(*p)
    return open(p, 'rb').read() if os.path.exists(p) else None


def parts(d):
    """{(name, section): content}"""
    s = sout.SOut(d)
    img = {}
    for i, k, o, n in s.section_ranges():
        g = s.segs[i]
        img[(g['segno'], k)] = (g['coff' if k == 'text' else 'doff'] * 256, s.image[o:o + n])
    by = {}
    for y in s.symbols:
        if y['type'] & 0x20:
            t = sout.symtype(y['type']).split('|')[0].lower()
            k = 'text' if 'text' in t or 'code' in t else 'data' if 'data' in t else 'bss' if 'bss' in t else t
            by.setdefault((y['segt'], k), set()).add((y['value'] & 0xffff, y['name']))
    out = {}
    for (seg, k), v in by.items():
        base, b = img.get((seg, k), (0, None))
        a = sorted({x for x, n in v})
        nxt = dict(zip(a, a[1:] + [None]))
        for x, n in v:
            out[(n, k)] = None if b is None or x < base else b[x - base:nxt[x] - base if nxt[x] else None]
    return s, out


def kernel(new, old):
    a, x = parts(new)
    b, y = parts(old)
    print('  magic %04x' % a.magic)
    for w, p, q in (('new', x, y), ('missing', y, x)):
        for n, k in sorted(set(p) - set(q)):
            print('  %s: %s %s' % (w, k, n))
    for n, k in sorted(x):	# the contents of the other tables hold addresses: not told
        if n == '_version':
            print('  ' + x[n, k].split(b'\0')[0].decode('latin-1').replace('@[$]', ''))


layer, root = sys.argv[1:3]
for f, o in (('usr/sys/conf/wega', 'wega'), ('usr/sys/conf/boot', 'boot')):
    n = rd(layer, f)
    print(f + ('' if n is None else ':'), 'not made' if n is None else 'as delivered' if n == rd(root, o) else 'another one')
    if n and n != rd(root, o) and o == 'wega':
        kernel(n, rd(root, o))
n, o = rd(layer, 'usr/sys/dev/LIB2'), rd(root, 'usr/sys/dev/LIB2')
if n is not None:
    a, b = ([(m['name'], m['body']) for m in war.members(x)] for x in (n, o))
    print('usr/sys/dev/LIB2: members' + (' in the order delivered' if [x for x, _ in a] == [x for x, _ in b] else ': ' + ' '.join(x for x, _ in a)))
    for m, d in a:
        if (m, d) not in b:
            print('  %s: %s' % (m, 'other content' if m in dict(b) else 'new'))
