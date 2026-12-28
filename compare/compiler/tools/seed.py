"""seed.py: the first files of cas, cpp and popt: the cases of compare/cas and compare/cpp, codgen's output"""
import sys, os, re, random, glob, subprocess, shlex
TOP = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); REPO = os.path.dirname(os.path.dirname(TOP)); os.chdir(REPO)
sys.path[:0] = ['compare/compiler/tools/cas', 'host/recon', 'host/tools']
import casgen, casefile
D = sys.argv[1]
for p in ('cas', 'popt'): os.makedirs(D + '/' + p, exist_ok=True)
w = lambda f, t: open(D + '/' + f, 'w', encoding='latin-1').write(t)
r = random.Random(1)
for m in ('ns', 'ss', 'sl'):	# every opcode, a few operands of each
    by = {}
    for _, t, _ in casgen.opcodes(m): by.setdefault((t.split('\t')[0], re.sub(r'\d+', '0', t)), []).append(t)
    L = [r.choice(v) for v in by.values()]
    for k in range(0, len(L), 250): w('cas/op_%s_%02d.s' % (m, k // 250), ('.seg\n' if m != 'ns' else '') + '.code\n' + ''.join('\t%s\n' % t for t in L[k:k + 250]))
    F = [t for _, t, _ in casgen.fuzz(m)] if m != 'ss' else []
    r.shuffle(F)
    for k in range(12 if F else 0): w('cas/fz_%s_%02d.s' % (m, k), ('.seg\n' if m != 'ns' else '') + '.code\n' + ''.join('\t%s\n' % t for t in F[k * 100:k * 100 + 100]))
for seg in (0, 1):
    for d in casgen.ALL: w('cas/rel_%d_%s.s' % (seg, d), casgen.reljump(seg, [d], False))
    w('cas/rel_%d_chain.s' % seg, casgen.reljump(seg, [], True))
for f in glob.glob('compare/compiler/tools/cas/jpr/*.s'):
    t = open(f, encoding='latin-1').read(); b = os.path.basename(f)
    w('cas/jpr_' + b, t); w('cas/sjpr_' + b, '.seg\n' + t)
for name, files, case, _ in casefile.blocks('compare/compiler/tools/cass.txt'):
    for f, t in files.items():
        if f.endswith('.s'): w('cas/%s_%s' % (name, f.replace('/', '_')), t)
# cpp: the cases as they are, with their runs
C = TOP + '/cpp'; runs = []
for name, files, case, _ in casefile.blocks('compare/cpp/tests.txt'):
    for f, t in files.items():
        if f.endswith('.in'): t = re.sub(r'(?m)^( *)%', r'\1#', t).replace(' @ ', ' % '); f = f[:-3]
        if name == 'options' and f == 't.c': f = 'options.c'
        os.makedirs(os.path.dirname(C + '/' + f), exist_ok=True); open(C + '/' + f, 'w', encoding='latin-1').write(t)
    for l in case:
        if l.startswith('host: awk'): subprocess.run(l[6:], shell=True, cwd=C)
        if l.startswith('step: cpp'):
            a = shlex.split(l[10:]); c = [x for x in a if x.endswith('.c')]
            if name == 'options': a = [('options.c' if x == 't.c' else x) for x in a]; c = ['options.c']
            if c: runs.append((c[0], 'cpp', a))
            else: runs.append((name + '.c', 'cpp', a))
open(C + '/runs', 'w').write(''.join('%s %s %s\n' % (a, b, ' '.join(shlex.quote(x) for x in c)) for a, b, c in runs))
# cas: its options on two files
open(TOP + '/cas/runs', 'w').write(''.join('jpr_%s.s cas %s @\n' % (n, o) for n in ('OPT', 'OPT2') for o in ('-u -l', '-u -d', '-u -r', '-u -t', '-u -i', '-u -m', '-u -v', '-u -^', '-l', '-u -l -d', '-x', '-u -o /nodir/x')))
