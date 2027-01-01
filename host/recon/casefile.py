"""casefile.py - the cases of a corpus written as blocks of one text file (compare/NAME/tests.txt), for corpusrun.py.

A block:
  == NAME                 a case; the lines up to the next "-- " line are the file t.in (the default input)
  -- FILE                 the following lines are the file FILE of the case (FILE may name a subdirectory: d/f)
  -- FILE < OBJECT        the file FILE of the case is a copy of the checked in object, library or program OBJECT (compare/objects/OBJECT, mode 755 or 644); `== object FILE < OBJECT`: every case of the file gets it
  -- case                 the following lines are lines of the case file (host:, step:, stdin:, env:, expect:, variant:, system:)
                          in their order; without a step the default step of the corpus is added at the end
  -- expect               the following lines are the whole output of the last step (expect: output is ...)
  == machine NAME [default]   no case: a template of machine lines (its "-- case" lines, only machine:); a case takes it
                          with "machine: use NAME" (its own machine lines come after the template's: a line of the same
                          kind and key replaces the template's, "machine: drop KIND KEY" removes one); default: the
                          template of every case without a use line ("machine: use none": no template). One use per
                          case, no template takes another one.
In the expected output @UID@ and @GID@ stand for the user and group number of the host user (@UID-8@: padded to 8 columns).
A line starting with # is a comment of the text file, everywhere (a file of a case cannot start a line with #; write
\\043). \\ooo in a line of a file is the byte of that octal value. A file section without lines is an empty file."""
import functools
import hashlib
import itertools
import os
import re
import shlex
import shutil

OBJECTS = os.environ.get('CORPUS_OBJECTS') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'compare', 'objects', 'out')


def put(src, dst):
    """a copy of a checked in file, its mode 755 or 644 whatever the umask of the checkout was"""
    shutil.copyfile(src, dst)
    os.chmod(dst, 0o755 if os.access(src, os.X_OK) else 0o644)


class Object(str):
    """the name of a checked in file, in place of the text of a file"""
    def __repr__(self):	# the key of the prepared input (corpusrun Generated.key): the contents count
        with open(os.path.join(OBJECTS, self), 'rb') as f:
            return '%s %s' % (str(self), hashlib.sha1(f.read()).hexdigest())


class Tree:
    """the starting files of a case: a copy of the checked in directory name, and files = {FILE: OBJECT} beside it. Every file gets the same time (git keeps none): the
    one the archives of the directory were made at; what is named in the file .late of the directory a later one"""
    TIME = 600000000

    def __init__(self, name, files=None):
        self.dir, self.files = os.path.join(OBJECTS, name), dict(files or {})
        h = hashlib.sha1()
        for d, dn, fn in os.walk(self.dir):
            dn.sort()
            for f in sorted(fn):
                h.update(os.path.relpath(os.path.join(d, f), self.dir).encode() + b'\0' + open(os.path.join(d, f), 'rb').read())
        self.__name__ = 'Tree %s %s %s' % (name, h.hexdigest(), sorted((f, repr(Object(o))) for f, o in self.files.items()))

    def __call__(self, src, work):
        shutil.copytree(self.dir, work, dirs_exist_ok=True, copy_function=put)
        for d, dn, fn in os.walk(work):
            os.chmod(d, 0o755)
        for f, o in self.files.items():
            os.makedirs(os.path.dirname(os.path.join(work, f)), exist_ok=True)
            put(os.path.join(OBJECTS, o), os.path.join(work, f))
        late = os.path.join(work, '.late')
        names = open(late).read().split() if os.path.exists(late) else []
        if names:
            os.remove(late)
        for d, dn, fn in os.walk(work):
            for f in fn:
                t = self.TIME + (100000 if f in names else 0)
                os.utime(os.path.join(d, f), (t, t))
        return True


def _bytes(line):
    return re.sub(r'\\([0-7]{3})', lambda m: chr(int(m.group(1), 8)), line)


def blocks(path, first='t.in'):
    """[(name, {file: text}, case lines, expected output or None)], the lines of a template put before the case's"""
    out = []
    cur = None
    sect = None
    every = {}	# == object: the files of every case
    for line in open(path, encoding='latin-1').read().split('\n'):
        if line.startswith('#'):
            continue
        if line.startswith('== object ') and ' < ' in line:
            f, o = line[10:].split(' < ')
            every[f.strip()] = Object(o.strip())
            cur = None
            continue
        if line.startswith('== '):
            cur = [line[3:].strip(), {first: ''}, [], None]
            sect = first
            out.append(cur)
            continue
        if cur is None:
            continue
        if line.startswith('-- '):
            sect = line[3:].strip()
            if ' < ' in sect:
                sect, o = [w.strip() for w in sect.split(' < ')]
                cur[1][sect] = Object(o)
                continue
            if sect == 'expect':
                cur[3] = ''
            elif sect != 'case':
                cur[1].setdefault(sect, '')
            continue
        if sect == 'case':
            if line.strip():
                cur[2].append(line)
        elif sect == 'expect':
            cur[3] += line + '\n'
        elif isinstance(cur[1][sect], Object):
            if line.strip():
                raise ValueError('%s: %s: lines behind the object %s' % (path, cur[0], sect))
        else:
            cur[1][sect] += _bytes(line) + '\n'
    for b in out:	# the blank lines before the next block belong to no file
        for f in [f for f in b[1] if not isinstance(b[1][f], Object)]:
            b[1][f] = b[1][f].rstrip('\n') + '\n' if b[1][f].strip('\n') else ''
        if b[1][first] == '' and first not in [f for f in b[1] if f != first] and not any(first in l for l in b[2]):
            del b[1][first]	# the default file only when it has lines or is named
        b[1].update((f, o) for f, o in every.items() if f not in b[1] and not b[0].startswith('machine '))
        if b[3] is not None:
            b[3] = b[3].rstrip('\n') + '\n'
    return _templates(path, out)


def _templates(path, out):
    tpl, default, cases = {}, None, []
    for b in out:
        w = b[0].split()
        if w[:1] != ['machine']:
            cases.append(b)
            continue
        if len(w) not in (2, 3) or len(w) == 3 and w[2] != 'default' or w[1] in tpl or w[1] == 'none':
            raise ValueError('%s: == machine NAME [default] (%s)' % (path, b[0]))
        if [l for l in b[2] if not l.startswith('machine:')] or [l for l in b[2] if l.split()[1:2] in (['use'], ['drop'])]:
            raise ValueError('%s: template %s: only machine lines, no use or drop' % (path, w[1]))
        if len(w) == 3:
            if default:
                raise ValueError('%s: two default templates' % path)
            default = w[1]
        tpl[w[1]] = b[2]
    for b in cases:
        use = [l for l in b[2] if l.split()[:2] == ['machine:', 'use']]
        if len(use) > 1 or use and len(use[0].split()) != 3:
            raise ValueError('%s: %s: one "machine: use NAME"' % (path, b[0]))
        name = use[0].split()[2] if use else default
        if name and name != 'none' and name not in tpl:
            raise ValueError('%s: %s: no template %s' % (path, b[0], name))
        b[2] = (tpl[name] if name and name != 'none' else []) + [l for l in b[2] if l not in use]
    return cases


def prepare(files, src, work):
    for f, text in files:
        p = os.path.join(work, f)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        if isinstance(text, Object):
            put(os.path.join(OBJECTS, text), p)
            continue
        with open(p, 'w', encoding='latin-1') as fh:
            fh.write(text)
    return True


def objects(names):
    """{FILE: OBJECT} as files of a case"""
    return {f: Object(o) for f, o in names.items()}


def one(g, name, files, lines):
    """a case of a corpus.py that writes its cases itself"""
    return g.case(None, functools.partial(prepare, tuple(sorted(files.items()))), '\n'.join(lines) + '\n', name=name, sources=[])


def owner(text):
    """@UID@ and @GID@ in an expectation: the numbers of the user who runs the corpus (the files of the host steps belong to him);
    @UID-8@: left-justified in 8 columns (the owner column of ls -l)"""
    def one(m):
        v = str(os.getuid() if m.group(1) == 'UID' else os.getgid())
        return v.ljust(int(m.group(2))) if m.group(2) else v
    return re.sub(r'@(UID|GID)(?:-(\d+))?@', one, text)


def generate(g, path, default_step, first='t.in', prefix=()):
    """the cases of the text file path; prefix: case lines put before the lines of every case"""
    names = set()
    for name, files, lines, want in blocks(path, first):
        if name in names:	# its directory has the name: two would take it from each other
            raise ValueError('%s: two cases %s' % (path, name))
        names.add(name)
        own = any(l.startswith('machine: user ') for l in lines)	# the user of the case takes the place of the one for all
        lead = list(itertools.takewhile(lambda l: not l.startswith(('step:', 'host:')), lines))	# env: before the first step is for every step: it goes before the host lines of prefix
        pre = [l for l in prefix if not (own and l.startswith('machine: user '))]
        isenv = lambda l: l.startswith('env:')
        lines = [l for l in pre + lead if isenv(l)] + [l for l in pre + lead if not isenv(l)] + lines[len(lead):]	# env: the later one wins: that of the case
        if not any(l.startswith('step:') for l in lines):
            lines = lines + ['step: ' + default_step]
        text = '\n'.join(lines) + '\n'
        if want is not None:
            text += 'expect: output is %s\n' % shlex.quote(owner(want).replace('\\', '\\\\').replace('\n', '\\n'))
        yield g.case(None, functools.partial(prepare, tuple(sorted(files.items()))), text, name=name, sources=[])


def library(g, directory, libs='', prefix=(), after=()):
    """the cases of a library (LIB-1): every directory/NAME.c is a program that calls its functions, compares their results with what the man page or the source
    says and ends with the line "result: N wrong". It is compiled and linked by cc and by scc (libNAME.a and slibNAME.a) and run. A line "case: LINE" in the comment at
    the head of the program is a line of its case: a stdin:, an operator:, an env:, a machine: or host: line (before the compiler runs), an expect: (after the run),
    "libs: WORDS" in the place of libs, "args: WORDS" for the program, "known: WHY" when a fault that has an issue keeps it from ending so (then its own
    expect: lines say what happens today)"""
    for f in sorted(os.listdir(directory)):
        if not f.endswith('.c'):
            continue
        with open(os.path.join(directory, f), encoding='latin-1') as h:
            text = h.read()
        own = [l.split('case: ', 1)[1].rstrip() for l in text.split('*/', 1)[0].split('\n') if 'case: ' in l]
        pick = {k: [l[len(k) + 2:] for l in own if l.startswith(k + ': ')] for k in ('libs', 'args', 'expect', 'stdin', 'operator', 'known')}
        lines = [l for l in own if l.split(':')[0] not in pick]
        for cc in ('cc', 'scc'):
            yield one(g, '%s_%s' % (f[:-2], cc), {f: text}, list(prefix) + lines + ['step: /bin/%s -O -o t %s %s' % (cc, f, (pick['libs'] or [libs])[0]),
                      'step: sh -c %s' % shlex.quote(' '.join(['./t'] + pick['args']))] + ['stdin: ' + l for l in pick['stdin']] + ['operator: ' + l for l in pick['operator']] + ([] if pick['known'] else ["expect: output contains 'result: 0 wrong'", 'expect: exit 0']) +
                      ['expect: ' + l for l in pick['expect']] + ['host: rm -f t t.o %s.o' % f[:-2]] + list(after))
