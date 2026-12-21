#!/usr/bin/env python3
"""covnotes.py - the coverage of a corpus into the program's findings.json (increment 175 B4).

  covnotes.py OUT [NAME ...]          take the measurement of corpuscov.py (OUT/NAME.funcs) into compare/NAME/findings.json
  covnotes.py -r NAME 'REASON' [FUNC ...]   set the reason of the program (no FUNC) or of the functions named
  covnotes.py -l [NAME ...]           list the programs: percent, functions not complete, those without a reason

findings.json gets "coverage": {"measured", "reached", "of" (instructions of the own code), "reason" (why the rest is not
reached: what is not worth a case or cannot be one), "functions": {NAME: {"reached": "HIT/ALL", "reason"}}}: every
function that the corpus does not run completely. A reason of a function is kept across measurements; a function that is
complete now is dropped. A function without a reason of its own has that of the program. FINDINGS.md shows it
(host/recon/findings.py -w NAME). Without NAME: every program with a NAME.funcs in OUT; a program without a findings.json gets one with the coverage
alone.
"""
import json
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))


def jpath(name):
    return os.path.join(REPO, 'compare', name, 'findings.json')


def load(name):
    with open(jpath(name)) as f:
        return json.load(f)


def save(name, d):
    with open(jpath(name), 'w') as f:
        json.dump(d, f, indent=1, ensure_ascii=False)
        f.write('\n')


def read_funcs(path):
    hit = tot = None
    funcs = {}
    for line in open(path):
        m = re.match(r'# \S+ .*: (\d+) of (\d+) instructions', line)
        if m:
            hit, tot = int(m.group(1)), int(m.group(2))
            continue
        f = line.split()
        if len(f) >= 4 and re.match(r'[0-9a-f]+$', f[0]):
            m = re.search(r'(\d+)/\s*(\d+)', line)
            if m:
                funcs[f[1]] = '%s/%s' % (m.group(1), m.group(2))
    return hit, tot, funcs


def take(out, names):
    for name in names:
        fp = os.path.join(out, name + '.funcs')
        if not os.path.exists(fp) or not os.path.isdir(os.path.dirname(jpath(name))):
            continue
        hit, tot, funcs = read_funcs(fp)
        if hit is None:
            continue
        if os.path.exists(jpath(name)):
            d = load(name)
        else:	# a program without findings: the coverage alone
            d = {'note': 'This file holds only the coverage of the corpus.'}
        old = d.get('coverage', {})
        of = old.get('functions', {})
        c = {'measured': time.strftime('%Y-%m-%d'), 'reached': hit, 'of': tot}
        if old.get('reason'):
            c['reason'] = old['reason']
        c['functions'] = {}
        for k, r in funcs.items():
            e = {'reached': r}
            if of.get(k, {}).get('reason'):
                e['reason'] = of[k]['reason']
            c['functions'][k] = e
        d['coverage'] = c
        save(name, d)


def reason(name, text, funcs):
    d = load(name)
    c = d.setdefault('coverage', {})
    if not funcs:
        c['reason'] = text
    for k in funcs:
        c.setdefault('functions', {}).setdefault(k, {})['reason'] = text
    save(name, d)


def listing(names):
    for name in names:
        if not os.path.exists(jpath(name)):
            continue
        c = load(name).get('coverage')
        if not c or not c.get('of'):
            continue
        fs = c.get('functions', {})
        nr = sum(1 for e in fs.values() if not e.get('reason'))
        print('%-16s %5.1f %%  %4d functions, %4d without a reason of their own%s' % (
            name, 100.0 * c['reached'] / c['of'], len(fs), nr, '' if c.get('reason') else ', NO REASON'))


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    if a[0] == '-r':
        reason(a[1], a[2], a[3:])
    elif a[0] == '-l':
        names = a[1:] or sorted(os.listdir(os.path.join(REPO, 'compare')))
        listing(names)
    else:
        out = a[0]
        names = a[1:] or sorted(n[:-6] for n in os.listdir(out) if n.endswith('.funcs'))
        take(out, names)


if __name__ == '__main__':
    main()
