#!/usr/bin/env python3
"""corpusrun.py - one run of a case of a corpus (increment 110): the starting files, the machine, the steps, what is left behind. The corpora are run by
host/recon/corpusref.py (host/tools/corpus.sh): the programs of 3.3 against the recorded results.

A corpus is compare/NAME/corpus.py:
  NAME, PROG          its name, the word of the steps that is the program under test
  ORIG                the path of the program in the root of its system (SHIP_ZEUS, SHIP_WEGA)
  CANDIDATES          {'host': PATH}: the host program of the compiler chain, run on the same cases and compared with the native one
  SYSTEMS             ('zeus', 'wega'): a run of its own for each; default ('wega',)
  ALIASES             {word: path}: further names of the program (cp, ln for mv)
  TIMEOUT             seconds per step, default 600
  ENV, HOST_ENV       the environment of every step; of the host program (or a function of its root)
  RC_UNDEFINED        True, or the names of cases or programs: the exit status is not recorded (main ends without exit)
  ROOT_COPY           files of the root a case may change: each case gets a copy in its layer, e.g. etc/mnttab
  ROOT_WRITES         paths of the root (a directory with a trailing /) the program may write without a copy: every other write into it that the case did not
                      put into the layer itself and that is a change at the end fails the case (z8k-emu Z8K_WRITELOG)
  INSTALLED           the program is also called from shells: the host program lies at its place in the case's layer over the root (z8k-emu Z8K_OVERLAY)
  IN_TMP              the case directory is the guest's /tmp/CASE.N.SIDE, its parent the guest /tmp: for programs that find their directory by pwd
  NATIVE_NA           patterns of the names of cases a host program cannot run (those with machine: user too)
  HOST_KNOWN          {pattern: the issue}: cases where the host program is known to do something else than the native one
  generate(g)         makes cases (host/recon/casefile.py: from tests.txt)
  normalize(what, data), after_step(argv, rc, out, err, dir)    cut what a run leaves undefined, before anything is recorded
  host_setup(dir), host_keep(dir), host_fixed(case, native, host, kept, dir)    for the host program: what it needs beside it; what is kept of the native
                      one's files; the name of the fix of the host program that explains every difference, else None
and the hand-written cases compare/NAME/cases/CASE/ (a file `case`, the starting files in `in/`). A shell script is run as execvp() of the libc does it: by /bin/csh
when its first byte is #, else by /bin/sh. The case file (one field per line, # a comment line):
  step: WORDS         a run of a WEGA program under the emulator; first word PROG (or a name of ALIASES of the corpus, e.g.
                      cp, ln for mv: {word: path}): the program under test (at
                      its place in the root; a host program lies beside the case directory), another: /bin/WORD of the root, or the path when
                      the word is one (/usr/bin/NAME); argv[0] is the word (z8k-emu -0), as a shell gives it; shell-like words, no
                      shell operators; a word with * ? [ is expanded in the case directory as by the shell, $V by the
                      words of the variant
  stdin: FILE         stdin of the step before (a file of the case directory after in/)
  env: NAME=VALUE     environment of the step before, or of every step when it comes before the first one
  host: LINE          a line of the host shell between the steps (preparation; WEGA_ROOT and WEGA_HOST (host) are
                      set; each line its own shell)
The whole run has umask 022 (the starting files, every step and host line), whatever the umask of the caller.
  signal: SIG after SECONDS | signal: SIG at 'TEXT' | signal: SIG at file NAME 'TEXT'
                      (after a step) the signal SIG (a WEGA name: INT QUIT ... USR1, or a number) to the process group
                      of the step, as ^C of a terminal: after SECONDS (and when every process of the step is
                      blocked, asleep in a system call: not while it starts under load), or when TEXT has
                      appeared in its output (or in the file NAME of the case directory); the processes are blocked then (3 seconds at most); the
                      stdin of the step stays open until then (a program that reads waits). A step killed by a signal
                      has exit=-N with the WEGA number N
                      (every step starts with INT and QUIT at their default and no signal blocked, as from a
                      terminal)
  operator: [at 'TEXT'] [insert driveN|ctN|mtN FILE] [type 'TEXT']
                      (after a step, any number, in order) what the operator does when TEXT has appeared in the
                      output of the step (after the text of the action before; without at: when the step starts):
                      puts the disk FILE into drive N (the disk stays in it for the next steps),
                      types TEXT (\n a newline) on the standard input; the stdin of the step stays open until the
                      last action; a signal: line between operator lines comes in its turn (at TEXT: after the text of the line before),
                      one behind them after the last action
  machine: KIND ARGS  the machine the steps run on (z8k-emu: the file machine of the run directory, machine_text below);
                      every case runs on one, WEGA's /dev (never the host's). A later line of the same kind and key replaces
                      an earlier one (MACHINE below; the prefix of the corpus, a template of tests.txt), drop KIND KEY
                      removes one. The kinds:
                      user UID GID: the steps run as the WEGA user UID, group GID (the kernel's permission rules, root is 0;
                        the owners of the files: those of the case belong to UID, GID, those of ROOT to root;
                        host/z8k-emu/README.md, "Users"); a host program does not run the case
                      time SECONDS: the clock of the guest stands at SECONDS since 1970: times written to files or printed
                        do not change between the runs
                      console [keep]: the minimal terminal: stdin/out of the steps are the console for isatty, ttyname,
                        the tty ioctls; /dev/console and /dev/tty are it. Its settings belong to one process (a fork is a
                        host fork); keep: to the case, every process and step sees what one of them set
                      console tty: the terminal as the kernel's driver makes it (z8k-emu tty.c): what is typed (stdin, operator: type) goes
                        through erase, kill, echo, RAW and CBREAK as the program has set them, ^C (\\177, the interrupt character of
                        WEGA) is a signal, the output gets CR NL and blanks for tabs; stdout and stderr are one screen
                      pace SLEEP [ALARM]: the waits go by faster: a sleep (a pause that waits for an alarm, the wait lines of the peer of a
                        line) SLEEP times, an alarm over a read or an open ALARM times (default 1); the clock does not
                      pids: the process numbers of a step are the same in every run (100, then by the tree of forks; a
                        directory per step)
                      mount DEV DIR: a file system mounted when the machine starts (default md2 /, md0 /usr, md3 /tmp)
                      space DIR BLOCKS [INODES]: the file system of the files below DIR (. the case directory, else a directory of the tree) has
                        that many free blocks of 512 bytes (and i-nodes) at the start: a write or a new file beyond fails (ENOSPC)
                      bad FILE BLOCK [write]: the block BLOCK (from 0) of FILE (of the case directory, or /PATH; the image of a device
                        too) cannot be read (EIO); write: not written either (z8k-emu fault.c)
                      kernel, segment, ram, set, raw, proc, inode, file, text, tty, regs, dump: the memory of the machine
                        (/dev/mem, /dev/kmem, the swap partition; a crash dump of it in the case directory): the kernel's
                        tables, made by host/tools/mkmachine.py (its text: the words of each kind). Every machine has
                        its memory (without such a line the kernel's data of /wega) and in it the live process table:
                        the guest processes of the run (z8k-emu ktab.c)
                      device NAME BACKEND [excl] [console]: a device of /dev with a backend of z8k-emu (image:FILE of
                        the case directory, host:PATH, proc:CMD, console)
                      line NAME SCRIPT [modem]: the serial line NAME (tty0, tty2 .. tty7) with a peer at its other end, as SCRIPT (a file of
                        the case) says: expect, send, hangup, a second WEGA ... (z8k-emu models/line.py); SCRIPT.log
                        has what the programs sent; modem: the peer is the carrier (z8k-emu line.c); SCRIPT none: nobody there
                      drive N FILE [ro], ud, eprom FILE TYPE ...: the floppy drives and the 8-bit part (machine_text)
  variant: N=V ...    the case runs once per variant line with that environment (default: once, none)
  system: NAME ...    the systems the case runs on (wega, zeus; default: every system of SYSTEMS in corpus.py); a name
                      that corpus.py does not declare is an error
  expect-wega: ..., expect-zeus: ...    an expect: that holds on this system only
  expect: exit N | output contains TEXT | output is TEXT (the whole output of the last step, \n a newline) | file PATH contains TEXT (escapes as there) | file PATH same-as in/FILE|PATH | missing PATH
                      checked on every run of the native program
Recorded: per step its output (stdout, then stderr apart) and exit status, afterwards every entry of the directory: type, mode, size, checksum, link count (not
owner and times), and every file of the layer over the root (what the steps wrote into it: the root itself never changes, z8k-emu copies on write; a removed
name as a whiteout).
"""
import re
import fcntl
import functools
import glob
import hashlib
import importlib.util
import os
import shlex
import shutil
import signal
import stat
import subprocess
import sys
import threading
import time
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'host', 'tools'))
import mkmachine  # noqa: E402
import paths  # noqa: E402
ROOT = paths.WEGA_ROOT
EMU = os.environ.get('EMU') or os.path.join(REPO, 'host', 'z8k-emu', 'z8k-emu')
WORK = os.path.join(os.environ.get('CORPUS_TMP', '/tmp/wega_corpus'), 'corpusrun')
# the systems: the root and the TZ of its /etc/profile, in every step (without TZ the tzset of ZEUS indexes its table by the zone of ftime, -60 in the emulator
# as in the WEGA kernel: /bin/date ends with a memory fault, issue #586); ENV of corpus.py ({'TZ': 'EST5EDT'}; None: not set) and env: of a case win
SYSTEMS = {'wega': (paths.WEGA_ROOT, {'TZ': 'EST5EDT'}), 'zeus': (paths.ZEUS_ROOT, {'TZ': 'PST8PDT'})}
SYSENV = {}
SYSNAME = 'wega'		# the system of the run


# ---- the case -----------------------------------------------------------------------------------------------------------

class CaseError(Exception):
    pass


# the lines of the machine of a case (machine: KIND ARGS): the words of each kind, and its key: a later line of the same
# kind and key replaces the earlier one (a template's line, a line of the prefix of the corpus); () one per machine
MACHINE = {
    'user': (r'\d+ \d+$', ()),			# user UID GID
    'time': (r'\d+$', ()),				# time SECONDS
    'console': (r'(keep|tty)?$', ()),			# console [keep|tty]
    'pids': (r'$', ()),				# pids
    'segment0': (r'$', ()),			# segment0
    'pace': (r'[1-9]\d*( [1-9]\d*)?$', ()),	# pace SLEEP [ALARM]
    'mount': (r'\S+ /\S*$', (1,)),			# mount DEV DIR
    'space': (r'\S+ \d+( \d+)?$', (0,)),		# space DIR BLOCKS [INODES]
    'board': (r'\w+( \w+( \w+)?)?$', ()),	# board SWITCH [FLAGS [DRIVE]]
    'fail': (r'\S+ (fork|pipe|break|\d+) \d+( \d+)?$', (0, 1, 2)),	# fail PROG CALL N [ERRNO]
    'bad': (r'\S+ \d+( write)?$', (0, 1)),		# bad FILE BLOCK [write]
    'device': (r'\S+ \S+:?.*$', (0,)),		# device NAME BACKEND [excl] [console]
    'line': (r'tty[02-7] \S+( modem)?$', (0,)),	# line NAME SCRIPT [modem]
    'tape': (r'(ct[0-3]|mt[0-7]) \S+( size=\d+)?$', (0,)),	# tape DRIVE FILE [size=BYTES]
    'drive': (r'[0-3] \S+( ro)?$', (0,)),		# drive N FILE [ro]
    'ud': (r'$', ()),				# ud
    'eprom': (r'\S+ \S+( \S+)*$', ()),		# eprom FILE TYPE [board=N] [short] [busy=S]
    # the memory of the machine (host/tools/mkmachine.py: the kernel's tables); file, text: no key, always added
    'kernel': (r'\S+$', ()),			# kernel FILE
    'segment': (r'\d+( \w+=\S+)*$', (0,)),	# segment N [base=] [limit=] [attr=]
    'ram': (r'\S+$', ()),				# ram BYTES
    'set': (r'\w+ \S+( [124])?$', (0,)),		# set SYMBOL VALUE [SIZE]
    'raw': (r'\S+ ([0-9a-fA-F]{2})+$', (0,)),	# raw ADDR HEX
    'proc': (r'\d+( \S+)*$', (0,)),		# proc PID [KEY=VALUE ...]
    'inode': (r'\S+ \d+( \S+)*$', (0, 1)),	# inode DEV NUMBER [KEY=VALUE ...]
    'file': (r'.*$', None),			# file inode=DEV:NUMBER [KEY=VALUE ...]
    'text': (r'.*$', None),			# text inode=DEV:NUMBER [KEY=VALUE ...]
    'tty': (r'\d+( \S+)*$', (0,)),			# tty N [KEY=VALUE ...]
    'regs': (r'(\w+=\S+ ?)+$', ()),		# regs NAME=VALUE ... (the registers of the dump)
    'dump': (r'\S+$', (0,)),			# dump FILE
}
BUILDER = ('kernel', 'segment', 'ram', 'set', 'raw', 'proc', 'inode', 'file', 'text', 'tty', 'regs', 'dump')


def redirect(v, where):
    """step: PROG ARGS < FILE: the words before it and FILE (the same as a line stdin: FILE); a quoted < is an argument. Another
    operator of the shell is refused: there is no shell"""
    lex = shlex.shlex(v, posix=False)
    lex.whitespace_split = True
    lex.commenters = ''
    ws = []
    for w in lex:	# an operator starts a word; inside of one (cw -l< -r>) it is a character of the argument
        m = re.match(r'\d?([<>|]+)(.*)$', w)
        ws += [w] if not m else [m[1] if w[0] in '<>|' else w] + ([m[2]] if m[2] else [])
    at = [i for i, w in enumerate(ws) if re.match(r'\d?[<>|]', w)]
    if not at:
        return v, None
    if at != [len(ws) - 2] or ws[at[0]] != '<':
        raise CaseError("%s: step: only one '< FILE' at the end (no shell: quote the word, or sh -c)" % where)
    return ' '.join(ws[:-2]), shlex.split(ws[-1])[0]


def machine_key(ws):
    if MACHINE[ws[0]][1] is None:	# never replaced
        return (ws[0], id(ws))
    return (ws[0],) + tuple(ws[1 + i] for i in MACHINE[ws[0]][1])


def machine_check(ws):
    """None, or what is wrong with the machine line ws"""
    if ws[:1] == ['drop']:
        return None if len(ws) >= 2 and ws[1] in MACHINE and MACHINE[ws[1]][1] is not None and \
            len(ws) == 2 + len(MACHINE[ws[1]][1]) else \
            'drop KIND KEY (a line of the template or the prefix)'
    if ws[:1] == ['use']:
        return 'use NAME: only in tests.txt (host/recon/casefile.py: the templates)'
    if not ws or ws[0] not in MACHINE:
        return 'unknown kind %s (%s)' % (ws[0] if ws else '', ' '.join(sorted(MACHINE)))
    if not re.match(MACHINE[ws[0]][0], ' '.join(ws[1:])):
        return 'the words of %s: %s' % (ws[0], MACHINE[ws[0]][0])
    return None


def machine_add(lines, ws):
    """the line ws to the machine lines: it replaces one of the same kind and key; drop KIND KEY removes it"""
    k = tuple(ws[1:]) if ws[0] == 'drop' else machine_key(ws)
    lines[:] = [l for l in lines if machine_key(l) != k]
    if ws[0] != 'drop':
        lines.append(ws)


def mline(case, kind):
    """the words after the kind of the machine line of kind (the first), or None"""
    for ws in case['machine']:
        if ws[0] == kind:
            return ws[1:]
    return None

# the signals of WEGA (System III) by name, and the host's number of each (z8k-emu sig.c sig_host)
WSIG = ['HUP', 'INT', 'QUIT', 'ILL', 'TRAP', 'IOT', 'EMT', 'FPE', 'KILL', 'BUS', 'SEGV', 'SYS', 'PIPE', 'ALRM', 'TERM',
        'USR1', 'USR2', 'CLD', 'PWR']


def host_signal(w):
    if w == 7:
        return signal.SIGRTMIN + 7 if hasattr(signal, 'SIGRTMIN') else signal.SIGEMT
    if w == 19 and not hasattr(signal, 'SIGPWR'):
        return signal.SIGINFO	# as the emulator on macOS
    return getattr(signal, 'SIG' + {'IOT': 'ABRT', 'CLD': 'CHLD', 'SEGV': 'SEGV'}.get(WSIG[w - 1], WSIG[w - 1]))


def wega_signal(h):
    for w in range(1, 20):
        if host_signal(w) == h:
            return w
    return h


def parse_case(text, where):
    """{'env': {..}, 'steps': [{'kind': 'step'|'host', 'argv'|'line', 'stdin', 'env'}], 'variants': [{..}], 'expect': [..]}"""
    c = {'env': {}, 'steps': [], 'variants': [], 'expect': [], 'machine': [], 'system': [], 'expect_on': {}}
    for n, line in enumerate(text.split('\n'), 1):
        line = line.rstrip()
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        if ':' not in line:
            raise CaseError('%s:%d: no field' % (where, n))
        k, v = line.split(':', 1)
        k, v = k.strip(), v.strip()
        if k == 'step':
            v, fin = redirect(v, '%s:%d' % (where, n))
            argv = shlex.split(v)
            if not argv:
                raise CaseError('%s:%d: empty step' % (where, n))
            c['steps'].append({'kind': 'step', 'argv': argv, 'stdin': fin, 'env': {}, 'signal': None, 'ops': []})
        elif k == 'host':
            c['steps'].append({'kind': 'host', 'line': v})
        elif k == 'operator':
            ws = shlex.split(v)
            op = {'at': None, 'insert': None, 'type': None}
            ok = len(ws) >= 2
            i = 2 if ws and ws[0] == 'at' else 0
            while ok and i < len(ws):
                if ws[i] == 'insert' and i + 2 < len(ws) + 0 and re.match(r'(drive|ct)[0-3]$|mt[0-7]$', ws[i + 1]):
                    op['insert'] = (ws[i + 1], ws[i + 2])
                    i += 3
                elif ws[i] == 'type' and i + 1 < len(ws):
                    op['type'] = ws[i + 1].encode('latin-1').decode('unicode_escape').encode('latin-1')
                    i += 2
                else:
                    ok = False
            if not ok or not c['steps'] or c['steps'][-1]['kind'] != 'step':
                raise CaseError("%s:%d: operator: [at 'TEXT'] [insert driveN|ctN|mtN FILE] [type 'TEXT'] (after a step)" % (where, n))
            op['at'] = ws[1] if ws[0] == 'at' else None
            if c['steps'][-1]['signal']:	# a signal in front of an action: in the order of the lines
                c['steps'][-1]['ops'].append({'signal': c['steps'][-1]['signal']})
                c['steps'][-1]['signal'] = None
            c['steps'][-1]['ops'].append(op)
        elif k == 'signal':
            m = re.match(r"([A-Z0-9]+)\s+(after\s+(\d+(?:\.\d+)?)|at\s+'([^']*)'|at\s+file\s+([^\s']+)\s+'([^']*)')$", v)
            if not c['steps'] or c['steps'][-1]['kind'] != 'step':
                raise CaseError('%s:%d: signal without a step' % (where, n))
            w = m and (int(m.group(1)) if m.group(1).isdigit() else (WSIG.index(m.group(1)) + 1 if m.group(1) in WSIG
                                                                     else 0))
            if not m or not 1 <= w <= 19:
                raise CaseError("%s:%d: signal: NAME|NUMBER after SECONDS, or NAME|NUMBER at 'TEXT' | at file NAME 'TEXT' (NAME: %s)"
                                % (where, n, ' '.join(WSIG)))
            c['steps'][-1]['signal'] = (w, float(m.group(3)) if m.group(3) else None, m.group(4) or m.group(6), m.group(5))
        elif k == 'stdin':
            if not c['steps'] or c['steps'][-1]['kind'] != 'step':
                raise CaseError('%s:%d: stdin without a step' % (where, n))
            c['steps'][-1]['stdin'] = v
        elif k == 'env':
            name, _, val = v.partition('=')
            if c['steps']:
                if c['steps'][-1]['kind'] != 'step':
                    raise CaseError('%s:%d: env after a host line' % (where, n))
                c['steps'][-1]['env'][name] = val
            else:
                c['env'][name] = val
        elif k == 'variant':
            ws = shlex.split(v)
            env = [w for w in ws if re.match(r'[A-Za-z_][A-Za-z0-9_]*=', w)]
            c['variants'].append({'env': dict(w.split('=', 1) for w in env), 'words': [w for w in ws if w not in env]})
        elif k == 'system':
            ws = v.split()
            bad = [w for w in ws if w not in ('wega', 'zeus')]
            if not ws or bad:
                raise CaseError('%s:%d: system: wega | zeus (%s)' % (where, n, v))
            c['system'] += ws
        elif k in ('expect', 'expect-wega', 'expect-zeus'):	# expect-SYSTEM: holds on that system only
            c['expect'].append(shlex.split(v))
            if k != 'expect':
                c['expect_on'][len(c['expect']) - 1] = k[7:]
        elif k == 'machine':
            ws = shlex.split(v)
            err = machine_check(ws)
            if err:
                raise CaseError('%s:%d: machine: %s' % (where, n, err))
            machine_add(c['machine'], ws)
        else:
            raise CaseError('%s:%d: unknown field %s' % (where, n, k))
    if not c['steps']:
        raise CaseError('%s: no step' % where)
    for e in c['expect']:
        ok = (e[:1] == ['exit'] and len(e) == 2) or (e[:1] == ['output'] and e[1:2] in (['contains'], ['is']) and len(e) == 3) or \
             (e[:1] == ['file'] and len(e) == 4 and e[2] in ('contains', 'same-as')) or (e[:1] == ['missing'] and len(e) == 2)
        if not ok:
            raise CaseError('%s: unknown expect %s' % (where, ' '.join(e)))
    return c


# ---- running ------------------------------------------------------------------------------------------------------------

# copying a file and starting a process exclude each other (ETXTBSY: a fork of another thread holds the write descriptor
# of a copy until its exec, and the exec of that copy fails). Every process start of this python process (subprocess.Popen,
# also through subprocess.run and in the modules of the corpora: corpusc.py) and every file copy (shutil.copyfile, also
# through shutil.copy, copy2, copytree) takes the lock: no place can forget it. Popen returns after the exec of the child.
SPAWN = threading.RLock()


class _SpawnPopen(subprocess.Popen):
    def __init__(self, *a, **k):
        with SPAWN:
            super().__init__(*a, **k)
            if k.get('start_new_session'):
                STEPS[:] = [p for p in STEPS if p.returncode is None] + [self]


STEPS = []	# the running steps, each in a process group of its own
MACHINES = set()	# the machine directories of the running cases: the file alive names the processes, also those in a group of their own


def stopped(sig, frame):
    """the runner is stopped from outside (timeout, a background task that is ended): its emulators do not live on"""
    SPAWN.acquire()	# no thread starts another step
    end = time.time() + 5
    left = list(MACHINES)
    while True:
        for p in list(STEPS):
            if p.returncode is None:
                try:
                    os.killpg(p.pid, signal.SIGKILL)
                except OSError:
                    pass
        for md in list(left):	# until nobody holds the lock on alive: a child just forked is not in the file yet
            try:
                with open(os.path.join(md, 'alive')) as fp:
                    try:
                        fcntl.flock(fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
                        left.remove(md)
                        continue
                    except OSError:
                        pass
                    pids = {int(w) for w in fp.read().split() if w.isdigit()}
            except OSError:
                left.remove(md)
                continue
            for pid in pids:
                if is_emulator(pid):
                    try:
                        os.kill(pid, signal.SIGKILL)
                    except OSError:
                        pass
        if not left or time.time() > end:
            os._exit(128 + sig)
        time.sleep(0.02)


def is_emulator(pid):
    """the number may have been given to another process since"""
    try:
        c = open('/proc/%d/comm' % pid).read()
    except OSError:
        if os.path.isdir('/proc'):
            return False
        c = subprocess.run(['ps', '-o', 'comm=', '-p', str(pid)], stdout=subprocess.PIPE, text=True).stdout
    return os.path.basename(c.strip()) == 'z8k-emu'


subprocess.Popen = _SpawnPopen
_copyfile = shutil.copyfile


def _spawn_copyfile(*a, **k):
    with SPAWN:
        return _copyfile(*a, **k)


shutil.copyfile = _spawn_copyfile


def wait_run(md, secs=20):
    """until every emulator process of the run has ended (z8k-emu run.c: each holds a shared lock on MD/alive, a fork
    inherits it): a program that left a process in the background (uucp's uucico) is part of the result. After secs the
    processes still there are killed and named: a case that leaves a process running is wrong, not flaky."""
    f = os.path.join(md, 'alive')
    if not os.path.exists(f):
        return None
    end = time.time() + secs
    with open(f, 'rb') as fp:
        while True:
            try:
                fcntl.flock(fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
                return None
            except OSError:
                if time.time() >= end:
                    break
                time.sleep(0.05)
        left = []
        for w in open(f).read().split():
            try:
                os.kill(int(w), 0)
            except (OSError, ValueError):
                continue
            left.append(int(w))
        for pid in left:
            try:
                os.kill(pid, signal.SIGKILL)
            except OSError:
                pass
        end = time.time() + 5
        while time.time() < end:
            try:
                fcntl.flock(fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
                break
            except OSError:
                time.sleep(0.05)
    return 'processes left running after the last step: %d (killed after %d s)' % (len(left), secs)


def settle(md, secs=10):
    """between two steps: the processes an earlier step has left running (a daemon: dqueuer) have done what they were told and
    sleep (for 0.4 s, no process more or less and none that ran), so that the next step meets them in the same state in every run; secs at most"""
    f = os.path.join(md, 'alive')
    if not os.path.exists(f):
        return
    with open(f, 'a') as fp:
        try:
            fcntl.flock(fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
            return	# nobody is left
        except OSError:
            pass
    end = time.time() + secs
    calm = 0
    before = None	# the processes and the time each has used: under load a chain of them may stand still without being done
    while calm < 4 and time.time() < end:
        now = []
        pids = {w for w in open(f).read().split() if w.isdigit()}
        st = []
        if os.path.isdir('/proc'):
            todo = list(pids)
            while todo:	# and their children: one that has just been forked is not in the file yet
                d = todo.pop()
                try:
                    t = open('/proc/%s/stat' % d).read()
                    new = [x for x in open('/proc/%s/task/%s/children' % (d, d)).read().split() if x not in pids]
                except OSError:
                    continue
                w = t[t.rindex(')') + 2:].split()
                st.append(w[0])
                if w[0] != 'Z':
                    now.append((d, w[11], w[12]))
                pids |= set(new)
                todo += new
        elif pids:
            out = subprocess.run(['ps', '-o', 'stat=', '-p', ','.join(pids)], stdout=subprocess.PIPE, text=True).stdout
            st = [x.strip()[0] for x in out.splitlines() if x.strip()]
        st = [x for x in st if x != 'Z']
        if not st:
            with open(f, 'a') as fp:	# nobody is known: done only when nobody holds the lock either. A process just forked whose
                try:	# parent has ended (uucico started by uuxqt) has the lock already but not yet its line in the file
                    fcntl.flock(fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
                    return
                except OSError:
                    pass
        now.sort()
        calm = calm + 1 if st and all(x in 'SIT' for x in st) and now == before else 0
        before = now
        time.sleep(0.1)


def group_waiting(pgid):
    """every process of the process group sleeps (blocked in a system call: an open of a FIFO, a read, a wait)"""
    states = []
    if not os.path.isdir('/proc'):
        # no /proc (macOS): ps; I idle, S sleeping, T stopped; not U (uninterruptible: a program that starts waits for its pages)
        out = subprocess.run(['ps', '-A', '-o', 'pgid=,stat='], stdout=subprocess.PIPE, text=True).stdout
        for ln in out.splitlines():
            w = ln.split()
            if len(w) == 2 and w[0] == str(pgid):
                if w[1][0] != 'Z':	# ended, its parent has not waited for it yet
                    states.append(w[1][0])
        return bool(states) and all(x in 'IST' for x in states)
    for d in os.listdir('/proc'):
        if d.isdigit():
            try:
                f = open('/proc/%s/stat' % d).read()
            except OSError:
                continue
            w = f[f.rindex(')') + 2:].split()
            if int(w[2]) == pgid:
                if w[0] != 'Z':
                    states.append(w[0])
    return bool(states) and all(x in 'SDtT' for x in states)


def wait_blocked(p, end):
    """until the step's process group has been asleep twice 0.2 s apart (a signal then meets the program where it
    waits, not while it starts under load)"""
    calm = 0
    while time.time() < end and p.poll() is None and calm < 2:
        calm = calm + 1 if group_waiting(p.pid) else 0
        time.sleep(0.2)


def spawn_signal(args, cwd, env, stdin, timeout, sig, ops=()):
    """spawn with the operator's actions (ops: in order, each when its text has appeared in stdout or stderr after the
    one before: a disk inserted into a drive, text typed) and then a signal to the step's process group (as ^C of a terminal reaches the job): sig = (WEGA number,
    seconds or None, text or None, file or None): after the seconds, or when the text has appeared in stdout or stderr (or in the file of the case directory: a
    program that writes its readiness to a device image). Stdin (the
    file's bytes) stays open until the signal is sent: a program that reads on waits for it."""
    w, secs, text, sfile = sig or (None, None, None, None)
    ops = list(ops)
    pre = b''
    while ops and 'signal' not in ops[0] and not ops[0]['at']:	# the actions when the step starts: before it starts (a disk in the drive before
        op = ops.pop(0)		# the program opens it)
        if op['insert']:
            n, f = op['insert']
            link = '%s.%s' % (cwd, n)
            os.symlink(os.path.join(cwd, f), link + '.new')
            os.replace(link + '.new', link)
        pre += op['type'] or b''
    with SPAWN:
        p = subprocess.Popen(args, cwd=cwd, env=env, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, start_new_session=True)
    data = (stdin.read() if stdin else b'') + pre
    bufs = {p.stdout: bytearray(), p.stderr: bytearray()}
    cond = threading.Condition()

    def reader(f):
        while True:
            d = os.read(f.fileno(), 65536)
            with cond:
                if not d:
                    bufs[f] = bytes(bufs[f])
                    cond.notify_all()
                    return
                bufs[f] += d
                cond.notify_all()
    ts = [threading.Thread(target=reader, args=(f,), daemon=True) for f in bufs]
    for t in ts:
        t.start()
    try:
        p.stdin.write(data)
        p.stdin.flush()
    except BrokenPipeError:
        pass
    start = time.time()
    end = start + timeout
    pos = {f: 0 for f in bufs}
    for op in ops:
        osig = op.get('signal')
        if osig:
            op = {'at': osig[2] if not osig[3] else None, 'insert': None, 'type': None}
        t = (op['at'] or '').encode('latin-1')
        with cond:
            def seen():
                for f in bufs:
                    i = bytes(bufs[f]).find(t, pos[f])
                    if i >= 0:
                        pos[f] = i + len(t)
                        return True
                return p.poll() is not None
            while op['at'] and not cond.wait_for(seen, max(end - time.time(), 0)):
                add = more_time(p.pid, start, timeout)
                if not add:
                    break
                end = time.time() + add
            if osig and osig[1] is not None:
                cond.wait_for(lambda: p.poll() is not None, osig[1])
        if osig and p.poll() is None and time.time() < end:
            while osig[3] and time.time() < end and p.poll() is None:
                try:
                    if osig[2].encode('latin-1') in open(os.path.join(cwd, osig[3]), 'rb').read():
                        break
                except OSError:
                    pass
                time.sleep(0.05)
            wait_blocked(p, min(end, time.time() + 3))
            try:
                os.killpg(p.pid, host_signal(osig[0]))
            except ProcessLookupError:
                pass
        if p.poll() is not None or time.time() >= end:
            break
        if op['insert']:	# the disk changed: the drive's link points to the new one
            n, f = op['insert']
            link = '%s.%s' % (cwd, n)
            os.symlink(os.path.join(cwd, f), link + '.new')
            os.replace(link + '.new', link)
        if op['type']:
            try:
                p.stdin.write(op['type'])
                p.stdin.flush()
            except BrokenPipeError:
                pass
    with cond:
        if w is None:
            pass
        elif secs is not None:
            cond.wait_for(lambda: p.poll() is not None, secs)
    if w is not None and secs is not None:
        wait_blocked(p, end)
    with cond:
        if w is None or secs is not None:
            pass
        else:
            def ready():
                if sfile:
                    try:
                        return text.encode('latin-1') in open(os.path.join(cwd, sfile), 'rb').read()
                    except OSError:
                        return False
                return any(text.encode('latin-1') in bytes(b) for b in bufs.values())
            while not cond.wait_for(lambda: p.poll() is not None or ready(), 0.05 if sfile else max(end - time.time(), 0)) \
                    and sfile and time.time() < end:
                pass
    if w is not None and secs is None and p.poll() is None and time.time() < end:	# the text is out: the program goes on (halt: who, then sleep), a signal meets it where it waits
        wait_blocked(p, min(end, time.time() + 3))
    if w is not None and p.poll() is None:
        try:
            os.killpg(p.pid, host_signal(w))
        except ProcessLookupError:
            pass
    try:
        p.stdin.close()
    except BrokenPipeError:
        pass
    while True:
        try:
            p.wait(max(end - time.time(), 1))
            break
        except subprocess.TimeoutExpired:
            add = more_time(p.pid, start, timeout)
            if add:
                end = time.time() + add
                continue
            group_state(p.pid, args, timeout)
            os.killpg(p.pid, signal.SIGKILL)
            p.wait()
            return -999, b'timeout\n', b''
    for t in ts:
        t.join(10)
    return p.returncode, bytes(bufs[p.stdout]), bytes(bufs[p.stderr])


def starved(pgid):
    """the processes of the step want to compute and do not get the processor (the machine is loaded): one of them is runnable in most of 20 looks
    within 2 s. One that sleeps, or wakes only to look (a poll), is not"""
    if not os.path.isdir('/proc'):
        return False
    n = 0
    for _ in range(20):
        for d in os.listdir('/proc'):
            if d.isdigit():
                try:
                    f = open('/proc/%s/stat' % d).read()
                except OSError:
                    continue
                w = f[f.rindex(')') + 2:].split()
                if int(w[2]) == pgid and w[0] in 'RD':
                    n += 1
                    break
        time.sleep(0.1)
    return n > 10


def cpu_used(pgid):
    """the processor time of the step in seconds: its processes and their children that have ended"""
    t = 0
    for d in glob.glob('/proc/[0-9]*/stat'):
        try:
            w = open(d).read().rsplit(')', 1)[1].split()
        except (OSError, IndexError):
            continue
        if int(w[2]) == pgid:
            t += sum(int(x) for x in w[11:15])
    return t / os.sysconf('SC_CLK_TCK')


def more_time(pgid, start, timeout):
    """the time limit of a step is meant for an idle machine: a step that is starved and has not computed that long goes on, up to five times the
    limit. Seconds to add, 0: its time is over"""
    if IDLE.__dict__.get('expected') or time.time() - start >= 5 * timeout or cpu_used(pgid) >= timeout or not starved(pgid):
        return 0
    return max(timeout / 2, 5)


IDLE = threading.local()	# .expected: the case expects the end by the time limit; .hung: a step of this thread's case ended by its time limit while its processes slept


def group_state(pgid, args, timeout):
    """on stderr (the log of the corpus): what the processes of a step did when its time was over: the state and the processor time (one
    that computed was slow or loops, one that slept hangs: IDLE.hung, run_case runs the case once more)"""
    hz = os.sysconf('SC_CLK_TCK')
    out, used, runs = [], 0.0, False
    for d in glob.glob('/proc/[0-9]*/stat'):
        try:
            w = open(d).read().rsplit(')', 1)[1].split()
        except (OSError, IndexError):
            continue
        if int(w[2]) == pgid:
            out.append('%s %s %.1f s' % (d.split('/')[2], w[0], (int(w[11]) + int(w[12])) / hz))
            used += (int(w[11]) + int(w[12])) / hz
            runs |= w[0] == 'R'
    IDLE.hung = bool(out) and not runs and used < 1
    print('TIMEOUT %d s: %s: %s; load %s' % (timeout, ' '.join(args[-6:]), ', '.join(out) or 'no process left', ' '.join('%.1f' % x for x in os.getloadavg())),
          file=sys.stderr, flush=True)


def spawn(args, cwd, env, stdin=None, timeout=600, sig=None, ops=()):
    if sig or ops:
        return spawn_signal(args, cwd, env, stdin, timeout, sig, ops)
    with SPAWN:
        p = subprocess.Popen(args, cwd=cwd, env=env, stdin=stdin or subprocess.DEVNULL, stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, start_new_session=True)
    start, left = time.time(), timeout
    while True:
        try:
            out, err = p.communicate(timeout=left)
            break
        except subprocess.TimeoutExpired:	# the step with its children: one of them may hold the pipes (a pass of cc that loops)
            left = more_time(p.pid, start, timeout)
            if left:
                continue
            group_state(p.pid, args, timeout)
            try:
                os.killpg(p.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            p.communicate()
            return -999, b'timeout\n', b''
    return p.returncode, out, err


def joined(out, err):
    """stdout, then stderr apart (the order of the two in one pipe depends on the buffering of the C library)"""
    return out + ('-- stderr\n' + err if err else '')


def dir_links(md):
    """the further names of directories that the guest has made (z8k-emu dirlink.c): {host path: the directory}"""
    f = os.path.join(md, 'dirlinks')
    if not os.path.exists(f):
        return {}
    return {b: a for a, b in (ln.rstrip('\n').split('\t') for ln in open(f))}


def listing(d, norm=None, links={}):
    """every entry below d: type, mode, size, checksum (of the file as norm(name, data) gives it), link count"""
    out = []
    for dp, dn, fn in os.walk(d):
        dn.sort()
        for name in sorted(dn) + sorted(fn):
            p = os.path.join(dp, name)
            st = os.lstat(p)
            rel = os.path.relpath(p, d)
            real = os.path.join(os.path.realpath(dp), name)
            if real in links:	# a further name of a directory
                out.append('d %o %s = %s' % (os.stat(p).st_mode & 0o7777, rel, os.path.relpath(links[real], os.path.realpath(d))))
            elif os.path.islink(p):
                out.append('l %s -> %s' % (rel, os.readlink(p)))
            elif os.path.isdir(p):
                out.append('d %o %s' % (st.st_mode & 0o7777, rel))
            elif not stat.S_ISREG(st.st_mode):	# a FIFO (a program waits at it in a case of signals): not read
                out.append('%s %o %s' % ('p' if stat.S_ISFIFO(st.st_mode) else '?', st.st_mode & 0o7777, rel))
            else:
                data = open(p, 'rb').read()
                if norm:
                    data = norm(rel, data)
                out.append('f %o %d %08x %d %s' % (st.st_mode & 0o7777, len(data), zlib.crc32(data), st.st_nlink, rel))
    return '\n'.join(out)


def own_mode(rd, mode, res):
    """the mode of the case directory: a step that changes it (chmod of "", nroffv7 at its end) is part of the result, and the directory
    gets its mode back for what comes after it"""
    now = os.stat(rd).st_mode & 0o7777
    if now != mode:
        res['steps'].append('the case directory has the mode %o' % now)
        os.chmod(rd, mode)


def layer_listing(ov, skip, norm=None):
    """the files of the layer over the tree after a case (z8k-emu Z8K_OVERLAY: what the program wrote into the tree, the
    tree itself stays as it is): type, mode, size, checksum as listing(), the names as guest paths (/etc/mnttab); a
    whiteout (.wh.NAME, a name of the tree removed) as "w PATH"; not the directories (the layer makes the ones above a
    file) and not the paths in skip (the host program at its place in the tree: INSTALLED)"""
    out = []
    for dp, dn, fn in os.walk(ov):
        dn.sort()
        for name in sorted(fn):
            p = os.path.join(dp, name)
            rel = '/' + os.path.relpath(p, ov)
            if rel in skip or rel == '/tmp' or rel.startswith('/tmp/'):
                continue
            if name.startswith('.wh.'):
                out.append('w %s' % os.path.join(os.path.dirname(rel), name[4:]))
                continue
            st = os.lstat(p)
            if os.path.islink(p):
                out.append('l %s -> %s' % (rel, os.readlink(p)))
            elif not stat.S_ISREG(st.st_mode):
                out.append('%s %o %s' % ('p' if stat.S_ISFIFO(st.st_mode) else '?', st.st_mode & 0o7777, rel))
            else:
                data = readall(p)
                if norm:
                    data = norm(rel, data)
                out.append('f %o %d %08x %d %s' % (st.st_mode & 0o7777, len(data), zlib.crc32(data), st.st_nlink, rel))
    return '\n'.join(out)


def layer_names(ov):
    """the guest paths in the layer (files and directories, whiteouts as their names)"""
    out = set()
    for dp, dn, fn in os.walk(ov):
        for name in dn + fn:
            rel = '/' + os.path.relpath(os.path.join(dp, name), ov)
            out.add(os.path.join(os.path.dirname(rel), name[4:]) if name.startswith('.wh.') else rel)
    return out


def undeclared_writes(cfg, aliases, logf, pos, pre):
    """the guest paths the steps wrote in the tree (z8k-emu Z8K_WRITELOG, read from pos on; run_case keeps those that are
    changed at the end: tree_changed) that the case did not put into
    the layer itself before the step (ROOT_COPY, INSTALLED, a host: line) and that ROOT_WRITES of the corpus does not name
    (a path, or a directory with a trailing /); (the paths, the new position)"""
    if not os.path.exists(logf):
        return set(), pos
    with open(logf, encoding='latin-1') as f:
        f.seek(pos)
        lines = f.read().split('\n')
        pos = f.tell()
    decl = ['/' + x for x in list(getattr(cfg, 'ROOT_COPY', [])) + list(getattr(cfg, 'ROOT_WRITES', []))]
    if getattr(cfg, 'INSTALLED', False):
        decl += ['/' + a for a in aliases.values()]
    bad = set()
    for g in lines:
        g = os.path.normpath(g) if g else ''
        if not g or g in pre or any(g == d.rstrip('/') or (d.endswith('/') and g.startswith(d)) for d in decl):
            continue
        bad.add(g)
    return bad, pos


def tree_changed(ov, g, root):
    """whether the guest path g is changed in the tree after the run, by the layer ov over the tree root: a new file or directory, a
    file whose contents or mode differ from the tree's, a name of the tree removed (whiteout). A temporary file that a program
    makes and removes again, or a copy the layer took for a call that then failed, is no change"""
    if g == '/':
        return False		# the root of the layer is a directory of the runner, not a copy
    lp, tp = ov + g, root + g
    wh = os.path.join(os.path.dirname(lp), '.wh.' + os.path.basename(lp))
    if os.path.lexists(wh):
        return os.path.lexists(tp)
    if not os.path.lexists(lp):
        return False
    if not os.path.lexists(tp):
        return True
    a, b = os.lstat(lp), os.lstat(tp)
    if stat.S_IFMT(a.st_mode) != stat.S_IFMT(b.st_mode) or (a.st_mode & 0o7777) != (b.st_mode & 0o7777):
        return True
    if stat.S_ISREG(a.st_mode):
        return a.st_size != b.st_size or readall(lp) != readall(tp)
    return False


def readall(p):
    """the bytes of a file of the layer or the tree; one without a read bit for its owner (a copy keeps the mode of the
    guest: /usr/adm/wtmp) is read after giving it one for the moment"""
    try:
        with open(p, 'rb') as f:
            return f.read()
    except PermissionError:
        m = os.stat(p).st_mode
        os.chmod(p, m | 0o400)
        try:
            with open(p, 'rb') as f:
                return f.read()
        finally:
            os.chmod(p, m & 0o7777)


DEVTAB = os.path.join(REPO, 'host', 'z8k-emu', 'devtab.wega')
UD8 = os.path.join(REPO, 'host', 'z8k-emu', 'models', 'ud8.py')
LINE = os.path.join(REPO, 'host', 'z8k-emu', 'models', 'line.py')


def script_shell(prog, rd, overlay, root):
    """None when the program of a step (a guest path, or a path relative to the case) is a binary; else the shell that runs
    the text: as execvp() of the libc does when exec gives ENOEXEC (whichshell: the first byte # is /bin/csh, else /bin/sh)"""
    if prog.startswith('/'):
        p = overlay + prog if os.path.exists(overlay + prog) else root + prog
    else:
        p = os.path.join(rd, prog)
    try:
        with open(p, 'rb') as f:
            m = f.read(2)
            if m == b'#!':	# the kernel runs the program named on the first line (z8k-emu do_exec): no path: /bin, then /usr/bin
                w = f.readline().decode('latin-1').split()
                if w:
                    if '/' in w[0]:
                        return w[0]
                    return '/bin/' + w[0] if os.path.exists(os.path.join(root, 'bin', w[0])) else '/usr/bin/' + w[0]
    except OSError:
        return None
    if len(m) == 2 and m[0] not in (0xE6, 0xE7) and m != b'\x01\x07' and m != b'\x01\x08':
        return '/bin/csh' if m[:1] == b'#' else '/bin/sh'
    return None


def not_executable(case, prog, overlay, root):
    """a script of the tree (root's there) without the x bit for the user of the case (user UID GID)"""
    u = mline(case, 'user')
    if u is None or u[0] == '0' or not prog.startswith('/'):
        return False
    p = overlay + prog if os.path.exists(overlay + prog) else root + prog
    return not os.stat(p).st_mode & (0o10 if u[1:2] == ['0'] else 1)


def machine_text(cfg, case, rd, md, root):
    """the file machine of the run (z8k-emu Z8K_MACHINE, run.c) of the machine lines of the case: those of the emulator
    as they are (a file of the case directory by its path), and those the runner makes into device lines:
    drive N FILE [ro]   every floppy device of drive N (fd(4): minor & 3) reads and writes the image FILE (a symbolic
                        link beside the case directory: operator insert changes it); ro: the disk is write protected for
                        the 8-bit part (FORMAT, COPYDISK, W: error C3); for the kernel's fd driver an image without write
                        permission (host: chmod a-w) is write protected (z8k-emu drv_fd.c)
    tape ctN|mtN FILE [size=BYTES]   ZEUS: the tape FILE (a SIMH .tap, an empty file is a blank tape; host/tapes/zeustape.py) in the drive N of the
                        cartridge (ct) or the streaming tape (mt; its devices: /etc/mkmt), size: the bytes of a track; operator insert changes the tape
    ud                  /dev/ud is the 8-bit part (models/ud8.py) with the drives of the case; what the 8-bit part prints
                        on its console is recorded as part of the result
    eprom FILE TYPE [board=N] [short] [busy=S]   the EPROM programmer of the 8-bit part: the EPROM of TYPE (e2708 ..
                        e27512) in its socket is FILE (made erased when missing), the card board 1 (old) or 2 (new,
                        default), short: the card reports a short circuit, busy=S: the card works S seconds on every
                        request (WEGA waits in its read: a time for a signal)
    and those of the memory of the machine (BUILDER: host/tools/mkmachine.py makes its image in md, the dumps in rd)"""
    out = []
    build = [ws for ws in case['machine'] if ws[0] in BUILDER]
    clock = mline(case, 'time')
    try:	# every machine has its memory: the kernel's data, the live process table (z8k-emu ktab.c)
        out += mkmachine.build(build, md, root, rd, int(clock[0]) if clock else 0)
    except mkmachine.Error as e:
        raise CaseError('machine: %s' % e)
    drives = {}
    ro = []
    eprom = []
    for ws in case['machine']:
        k = ws[0]
        if k == 'device':
            kind, _, arg = ws[2].partition(':')
            back = '%s:%s' % (kind, os.path.join(rd, arg)) if kind == 'image' else ws[2]
            out.append(' '.join(['device', ws[1], back] + ws[3:]))
        elif k == 'line':
            peer = ws[2] if ws[2] == 'none' else '%s %s %s %s' % (sys.executable, LINE, shlex.quote(os.path.join(rd, ws[2])), shlex.quote(md))
            out.append(' '.join(['device', ws[1], 'line:' + peer] + ws[3:]))
        elif k == 'drive':
            n = int(ws[1])
            img = rd + '.drive%d' % n
            if os.path.lexists(img):
                os.remove(img)
            os.symlink(os.path.join(rd, ws[2]), img)
            drives[n] = img
            if ws[3:] == ['ro']:
                ro.append(n)
            out += ['device %s image:%s' % (name, img) for name in _fd_names()[n]]
        elif k == 'tape':
            img = '%s.%s' % (rd, ws[1])
            if os.path.lexists(img):
                os.remove(img)
            os.symlink(os.path.join(rd, ws[2]), img)
            out.append(' '.join(['tape', ws[1], img] + ws[3:]))
        elif k == 'eprom':
            eprom = ['--eprom', os.path.join(rd, ws[1]), '--eprom-type', ws[2]]
            for w in ws[3:]:
                eprom += (['--board', w[6:]] if w.startswith('board=') else ['--short'] if w == 'short' else
                          ['--busy', w[5:]] if w.startswith('busy=') else [])
        elif k != 'ud' and k not in BUILDER:
            out.append(' '.join(ws))
    if mline(case, 'ud') is not None:
        args = ''.join(' --drive%d %s' % (n, shlex.quote(p)) for n, p in sorted(drives.items()))
        args += ''.join(' ' + shlex.quote(w) for w in eprom)
        args += ''.join(' --ro %d' % n for n in ro)
        out.append('device ud proc:%s %s%s --console %s excl console' % (sys.executable, UD8, args,
                                                                       shlex.quote(rd + '.udcon')))
    return ''.join(l + '\n' for l in out)


@functools.lru_cache(maxsize=None)
def _fd_names():
    """per drive: the names of WEGA's /dev of the floppy devices of that drive (major 1, minor & 3)"""
    names = {0: [], 1: [], 2: [], 3: []}
    last = None
    for l in open(DEVTAB).read().split('\n'):
        w = l.split()
        if len(w) == 6 and w[0][0] in 'bc':
            last = (int(w[3]), int(w[4]))
            if last[0] == 1:
                names[last[1] & 3].append(w[5])
        elif len(w) == 2 and w[0] == 'l' and last and last[0] == 1:
            names[last[1] & 3].append(w[1])
    return names


_LOCK = threading.Lock()


STAGE = threading.Lock()


def staged(cfg_name, binary, mode):
    """a host program as a file of its own with this mode, one per binary and mode: a hardlink to it is the program of every run.
    macOS examines the code of every new file at its first exec (some 120 ms against 6), a copy per run paid that every time.
    The links stay until the work directory goes: a program that is started while another link of its file is removed is
    killed now and then (SIGKILL, seen 1 in 5000 on macOS)"""
    st = os.stat(binary)
    name = hashlib.sha1(('%s %d %d %o' % (os.path.abspath(binary), st.st_mtime_ns, st.st_size, mode)).encode()).hexdigest()
    d = os.path.join(WORK, cfg_name, 'stage')
    path = os.path.join(d, name)
    with STAGE:
        if not os.path.exists(path):
            os.makedirs(d, exist_ok=True)
            shutil.copyfile(binary, path + '.new')
            os.chmod(path + '.new', mode)
            os.replace(path + '.new', path)
    return path


def origmode(cfg):
    """the mode of the native program for the host program in its place; always readable for its owner: the host user owns it and the emulator
    must open it (ZEUS's uucp has 4115)"""
    return os.stat(os.path.join(ROOT, cfg.ORIG)).st_mode & 0o7777 | 0o400


_NORC = set()


def rc_undefined(cfg, cname, argv):
    """the exit status of a step says nothing: RC_UNDEFINED of the corpus (True, or the names of cases or programs), or the program of the step
    is one whose own corpus has it (od in a case of xstr), with sh -c the last command of the line"""
    u = getattr(cfg, 'RC_UNDEFINED', False)
    if u is True or u and cname in u:
        return True
    with _LOCK:
        if not _NORC:
            _NORC.add('')
            for d in os.listdir(os.path.join(REPO, 'compare')):
                p = os.path.join(REPO, 'compare', d, 'corpus.py')
                if os.path.exists(p) and re.search(r'^RC_UNDEFINED = True', open(p, encoding='utf-8').read(), re.M):
                    _NORC.add(d)
    prog = argv[0]
    if u and os.path.basename(prog) in u:
        return True
    if os.path.basename(prog) == 'sh' and argv[1:2] == ['-c'] and len(argv) > 2:
        prog = (re.split(r'[|;&\n]', argv[2].strip())[-1].split() or [''])[0]
    return os.path.basename(prog) in _NORC


def run_case(cfg, indir, case, variant, side, binary, rd):
    """run_once; once more when a step ended by its time limit although its processes slept without having computed (a start lost under
    load, increment 255), unless the case expects that end. The log says so; the second result counts, whatever it is"""
    IDLE.hung = False
    IDLE.expected = any('-999' in str(x) for x in case.get('expect', ()))
    res = run_once(cfg, indir, case, variant, side, binary, rd)
    if IDLE.hung and not IDLE.expected:
        print('RUN AGAIN: %s %s: its processes slept until the time limit' % (cfg.NAME, os.path.basename(rd)), file=sys.stderr, flush=True)
        IDLE.hung = False
        res = run_once(cfg, indir, case, variant, side, binary, rd)
    return res


def host_root(root, overlay, to):
    """the tree a host program looks its libraries up in (WEGA_ROOT): it knows no layer, so what the case has laid over the tree lies in a
    directory of links beside it; the root itself when there is nothing"""
    def merge(r, o, t):
        os.makedirs(t)
        over = {n for n in os.listdir(o) if not n.startswith('.wh.')}
        gone = {n[4:] for n in os.listdir(o) if n.startswith('.wh.')}
        for n in over:
            a, b = os.path.join(o, n), os.path.join(r, n)
            if os.path.isdir(a) and not os.path.islink(a) and os.path.isdir(b):
                merge(b, a, os.path.join(t, n))
            else:
                os.symlink(a, os.path.join(t, n))
        for n in os.listdir(r) if os.path.isdir(r) else ():
            if n not in over and n not in gone:
                os.symlink(os.path.join(r, n), os.path.join(t, n))
    shutil.rmtree(to, ignore_errors=True)
    if not os.listdir(overlay):
        return root
    merge(root, overlay, to)
    return to


def run_once(cfg, indir, case, variant, side, binary, rd):
    """one run of the case (its starting files in indir): side 'native' (the program of the root) or 'host' with its binary; the result as a
    dict of strings"""
    shutil.rmtree(rd, ignore_errors=True)
    if os.path.isdir(indir):
        shutil.copytree(indir, rd, symlinks=True)
    else:
        os.makedirs(rd)
    native = side == 'host'
    root = ROOT
    # the host program lies beside the case directory, not in it (a program that reads its directory must not see it), under
    # every name of ALIASES (one binary, several names: mv, cp, ln)
    aliases = dict(getattr(cfg, 'ALIASES', {}))
    aliases.setdefault(cfg.PROG, cfg.ORIG)
    progdir = rd + '.prog'
    shutil.rmtree(progdir, ignore_errors=True)
    if native:
        os.makedirs(progdir)
        os.link(staged(cfg.NAME, binary, origmode(cfg) if getattr(cfg, 'INSTALLED', False) else stat.S_IMODE(os.stat(binary).st_mode)), os.path.join(progdir, cfg.PROG))
        for a in aliases:
            if a != cfg.PROG:
                os.link(os.path.join(progdir, cfg.PROG), os.path.join(progdir, a))
        if hasattr(cfg, 'host_setup'):
            cfg.host_setup(progdir)
    # the layer over the tree (z8k-emu Z8K_OVERLAY): what a case writes below a directory of it stays there; a program of
    # INSTALLED lies there at its place in the tree (the host program, under every name of ALIASES)
    overlay = rd + '.overlay'
    shutil.rmtree(overlay, ignore_errors=True)
    os.makedirs(overlay)
    if getattr(cfg, 'INSTALLED', False) and native:
        for a, path in aliases.items():
            dest = os.path.join(overlay, path)
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            os.link(os.path.join(progdir, a), dest)
    for f in getattr(cfg, 'ROOT_COPY', []):	# files of the tree a case changes: a copy of its own in the layer
        dest = os.path.join(overlay, f)
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        shutil.copy2(os.path.join(root, f), dest)
    # the machine of the run (z8k-emu Z8K_MACHINE, host/z8k-emu/run.c): a directory of its own per run, the description in
    # its file machine, the state the processes of the run share (dev, mounts, owners, console, kill.log, pids)
    md = rd + '.machine'
    MACHINES.add(md)
    if os.path.isdir(md):
        subprocess.run(['chmod', '-R', 'u+rwx', md], stderr=subprocess.DEVNULL)	# the trees a mount unpacked
        shutil.rmtree(md, ignore_errors=True)
    os.makedirs(md)
    env = dict(os.environ)
    env['WEGA_ROOT'] = root	# a host program looks its libraries up in the root of the system
    env['Z8K_MACHINE'] = md
    env['Z8K_OVERLAY'] = overlay
    env['Z8K_WEGAFS'] = os.path.join(REPO, 'host', 'tools', 'wegafs.py')
    env['Z8K_KILLLOG'] = os.path.join(md, 'kill.log')	# for the host: lines: the signals to the numbers of a process table model
    env['Z8K_MOUNTS'] = os.path.join(md, 'mounts')	# for the host: lines: the table of the mounts, the trees beside it (mounts.N)
    env['Z8K_WRITELOG'] = rd + '.writelog'	# what the steps change in the tree (in the layer): held against ROOT_WRITES
    if os.path.exists(rd + '.writelog'):
        os.remove(rd + '.writelog')
    # CORPUS_SC_TRACE=NAME,...: the system calls of every process of the cases of these corpora (z8k-emu Z8K_SC_TRACE,
    # lines with the host pid) beside the case directory, rd.sctrace; for a case that fails only under load (checkall)
    if getattr(cfg, 'NAME', None) in os.environ.get('CORPUS_SC_TRACE', '').split(','):
        env['Z8K_SC_TRACE'] = rd + '.sctrace'
        if os.path.exists(rd + '.sctrace'):
            os.remove(rd + '.sctrace')
    wpos, undecl = 0, set()
    pre = layer_names(overlay)	# what the case has put into the layer before a step
    with open(os.path.join(md, 'machine'), 'w') as f:	# every case on a machine: WEGA's /dev, never the host's
        f.write(machine_text(cfg, case, rd, md, root))
    if getattr(cfg, 'IN_TMP', False):	# the case directory is /tmp/NAME of the guest (pwd works: z8k-emu, Z8K_TMPDIR)
        env['Z8K_TMPDIR'] = os.path.dirname(rd)
    else:	# the guest /tmp of this run only: the process numbers are the same in every run (pids), so the temporary names
        td = rd + '.gtmp'	# of the programs (cc.100.s) would be the same in parallel runs that share a /tmp
        shutil.rmtree(td, ignore_errors=True)
        os.makedirs(td)
        env['Z8K_TMPDIR'] = td
    env.pop('TZ', None)
    env['LC_ALL'] = 'C'
    genv = dict(case['env'])
    genv.update(variant['env'])
    res = {'steps': []}
    mode = os.stat(rd).st_mode & 0o7777
    for i, st in enumerate(case['steps']):
        if st['kind'] == 'host':
            e = dict(env)
            e['WEGA_ROOT'] = root
            e['WEGA_HOST'] = os.path.join(REPO, 'host')	# the tools of the repository (e.g. $WEGA_HOST/tools/udosfs.py)
            e['TZ'] = 'Europe/Berlin'	# the zone the dates of the cases (touch -d without UTC, ls output) are written for
            if sys.platform == 'darwin':	# GNU touch -d and stat -c for the host steps
                e['PATH'] = os.path.join(REPO, 'host', 'tools', 'shim') + os.pathsep + e.get('PATH', os.defpath)
            rc, out, err = spawn(['sh', '-c', 'umask 022; ' + st['line']], rd, e)
            res['steps'].append('host %d: exit=%d\n%s' % (i, rc, joined(out.decode('latin-1'), err.decode('latin-1'))))
            continue
        argv = []
        for w in st['argv']:
            if w == '$V':
                argv += variant['words']
            elif any(c in w for c in '*?['):	# a pattern is expanded in the case directory as the shell does it
                m = sorted(os.path.relpath(x, rd) for x in glob.glob(os.path.join(rd, w)))
                argv += m or [w]
            else:
                argv.append(w)
        senv = dict(genv)
        senv.update(st['env'])
        if argv[0] in aliases and native:
            e = dict(env)
            he = getattr(cfg, 'HOST_ENV', {})
            hroot = host_root(root, overlay, rd + '.hroot')
            e['WEGA_ROOT'] = hroot
            e.update(he(hroot) if callable(he) else he)	# the root of the system
            e.update(SYSENV)		# the environment of the system (SYSTEM)
            e.update(senv)		# the env: of the case over HOST_ENV
            args = [os.path.join(progdir, argv[0])] + argv[1:]
        else:
            if argv[0] in aliases:
                prog = '/' + aliases[argv[0]]
            elif argv[0].startswith('/'):
                prog = argv[0]		# a program of the tree by its path (e.g. /usr/bin/dosls)
            else:
                prog = '/bin/' + argv[0]
            args = [EMU]
            for k, v in dict(SYSENV, **senv).items():
                args += ['-e', '%s=%s' % (k, v)]
            shell = script_shell(prog, rd, overlay, root)
            if shell and not_executable(case, prog, overlay, root):	# the exec fails and no shell gets it: the message of a shell that tried
                args += ['-r', root, '-0', 'sh', '/bin/sh', '-c', 'exec "$0" ${1+"$@"}', prog] + argv[1:]
            elif shell:	# a shell script: the shell runs it as execvp() does when exec fails (# first: csh), $0 the name
                args += ['-r', root, '-0', os.path.basename(shell), shell, prog] + argv[1:]
            else:
                args += ['-r', root, '-0', argv[0], prog] + argv[1:]	# argv[0] the word, as the shell gives it
            e = dict(env)
            if mline(case, 'pids') is not None:	# pids: the guest's process numbers of a step are the same in every run (the
                pd = os.path.join(md, 'pids.%d' % i)	# machine's pids: 100, then by the tree of forks), a directory per step: the link pids
                os.makedirs(pd)	# points to it (a process of an earlier step still running keeps the directory it began with: run.c). Only for the
                ln = os.path.join(md, 'pids.link')	# corpora that need it (passwd's salt, the model of the process table): the names of
                os.symlink(os.path.basename(pd), ln)	# temporary files (/tmp/cc.100.s) are then the same in every run, and runs that share
                os.replace(ln, os.path.join(md, 'pids'))	# a /tmp (IN_TMP) clash
        args = ['sh', '-c', 'umask 022; exec "$@"', 'sh'] + args	# every step with umask 022 (the modes of new files)
        pre = layer_names(overlay)	# what the case has put into the layer up to here
        fin = open(os.path.join(rd, st['stdin']), 'rb') if st['stdin'] else None
        try:
            rc, out, err = spawn(args, rd, e, fin, getattr(cfg, 'TIMEOUT', 600), st.get('signal'),
                                 st.get('ops', ()))
            if rc < 0 and rc != -999:	# killed by a signal: its WEGA number (the host's numbers differ)
                rc = -wega_signal(-rc)
        finally:
            if fin:
                fin.close()
        settle(md)
        out, err = out.decode('latin-1'), err.decode('latin-1')
        if native:	# a host program names the files of the tree by their path on the host
            for r in (rd + '.hroot', root):
                out, err = out.replace(r + '/', '/'), err.replace(r + '/', '/')
        if hasattr(cfg, 'after_step'):
            out, err = cfg.after_step(argv, rc, out, err, rd)
        text = joined(out, err)
        norm = getattr(cfg, 'normalize', None)
        if norm:
            text = norm('output', text)
        bad, wpos = undeclared_writes(cfg, aliases, rd + '.writelog', wpos, pre)
        undecl |= bad
        if rc >= 0 and rc_undefined(cfg, os.path.basename(rd).rsplit('.', 1)[0], argv):	# main ends without exit: its status is a register left over
            res['steps'].append('step %d %s: exit=undefined\n%s' % (i, argv[0], text))
        else:
            res['steps'].append('step %d %s: exit=%d\n%s' % (i, argv[0], rc, text))
        own_mode(rd, mode, res)
    left = wait_run(md)
    MACHINES.discard(md)
    if left:
        res['steps'].append(left)
    bad, wpos = undeclared_writes(cfg, aliases, rd + '.writelog', wpos, pre)
    undecl |= bad
    if os.path.exists(rd + '.udcon'):	# what the 8-bit part printed on its console
        res['steps'].append('8-bit console:\n' + open(rd + '.udcon', encoding='latin-1').read())
        os.remove(rd + '.udcon')
    res['tree'] = listing(rd, getattr(cfg, 'normalize', None), dir_links(md))
    lay = layer_listing(overlay, {'/' + a for a in aliases.values()} if getattr(cfg, 'INSTALLED', False) and native else set(), getattr(cfg, 'normalize', None))
    if lay:	# what the steps wrote into the tree: compared as the files of the case directory
        res['tree'] += ('\n' if res['tree'] else '') + '--- the tree (layer) ---\n' + lay
    undecl = {g for g in undecl if tree_changed(overlay, g, root)}	# what the tree holds changed at the end, not every call
    if undecl:
        res['undeclared'] = sorted(undecl)
    if not native:
        shutil.rmtree(progdir, ignore_errors=True)
    return res


def check_expect(case, res, rd):
    bad = []
    if res.get('undeclared'):	# a write into the tree the case does not name: a side effect nobody described
        bad.append('writes into the tree not declared (ROOT_WRITES of corpus.py, or a file the case puts there): %s'
                   % ' '.join(res['undeclared']))
    last = [s for s in res['steps'] if s.startswith('step ')]
    for i, e in enumerate(case['expect']):
        if case['expect_on'].get(i, SYSNAME) != SYSNAME:
            continue
        if e[0] == 'exit':
            if not last or not last[-1].split('\n', 1)[0].endswith('exit=%s' % e[1]):
                bad.append('exit %s' % e[1])
        elif e[0] == 'output' and e[1] == 'is':	# the whole output of the last step; \n is a newline
            want = e[2].encode('latin-1').decode('unicode_escape')
            if not last or last[-1].split('\n', 1)[1] != want:
                bad.append('output is %s (got %s)' % (e[2], repr(last[-1].split('\n', 1)[1][:300]) if last else 'no step'))
        elif e[0] == 'output':
            if not any(e[2] in s for s in res['steps']):
                bad.append('output contains %s (got %s)' % (e[2], repr('\n'.join(res['steps'])[-300:])))
        elif e[0] == 'file':
            p = os.path.join(rd, e[1])
            if not os.path.isfile(p):
                bad.append('file %s (missing)' % e[1])
            elif e[2] == 'contains':	# \n, \t, \ooo, \xNN as in output is
                if e[3].encode('latin-1').decode('unicode_escape').encode('latin-1') not in open(p, 'rb').read():
                    bad.append('file %s contains %s' % (e[1], e[3]))
            else:
                if case.get('_dir') and e[3].startswith('in/'):	# a starting file of a hand-written case
                    ref = os.path.join(case['_dir'], e[3])
                else:	# another file of the directory after the run
                    ref = os.path.join(rd, e[3])
                if not os.path.isfile(ref) or open(ref, 'rb').read() != open(p, 'rb').read():
                    bad.append('file %s same-as %s' % (e[1], e[3]))
        elif e[0] == 'missing':
            if os.path.lexists(os.path.join(rd, e[1])):
                bad.append('missing %s' % e[1])
    return bad




def explain(r1, r2, n=12):
    import difflib
    out = []
    a = '\n'.join(r1['steps']) + '\n--tree--\n' + r1['tree']
    b = '\n'.join(r2['steps']) + '\n--tree--\n' + r2['tree']
    dl = [l for l in difflib.unified_diff(a.split('\n'), b.split('\n'), lineterm='', n=0) if l[:1] in '-+' and l[:3] not in ('---', '+++')]
    if len(dl) > n:	# the start of both sides: a run that was cut off (timeout) shows by what the other one has
        dl = [l for l in dl if l[0] == '-'][:n // 2] + [l for l in dl if l[0] == '+'][:n // 2] + ['...']
    out.append(' | '.join(dl))
    for k in sorted(set(r1) | set(r2)):	# another field (the undeclared writes)
        if k not in ('steps', 'tree') and r1.get(k) != r2.get(k):
            out[0] += ' | %s: %r | %r' % (k, r1.get(k), r2.get(k))
    return out


# ---- the corpus ---------------------------------------------------------------------------------------------------------


def systems(cfg):
    """the systems a corpus runs on (SYSTEMS of corpus.py, default the WEGA of now)"""
    return tuple(getattr(cfg, 'SYSTEMS', ('wega',)))


def case_systems(case, cfg, where):
    """the systems a case runs on: its system: lines, else every one of the corpus; one the corpus does not declare is an
    error, never a skip"""
    decl = systems(cfg)
    out = case['system'] or list(decl)
    bad = [x for x in out if x not in decl]
    if bad:
        raise CaseError('%s: system %s is not one of the corpus (SYSTEMS %s)' % (where, ' '.join(bad), ' '.join(decl)))
    return out


def load(name):
    d = name if os.path.isdir(name) and os.path.exists(os.path.join(name, 'corpus.py')) else os.path.join(REPO, 'compare', name)
    spec = importlib.util.spec_from_file_location('corpus_' + os.path.basename(d), os.path.join(d, 'corpus.py'))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    m.DIR = d
    return m


def cases(cfg):
    out = []
    cd = os.path.join(cfg.DIR, 'cases')
    if os.path.isdir(cd):
        for n in sorted(os.listdir(cd)):
            if os.path.isfile(os.path.join(cd, n, 'case')):
                out.append((n, os.path.join(cd, n)))
    return out




class Generated:
    """a case made by generate() of corpus.py: its name, the function prep(src, directory) that makes its starting files (None: the directory is empty), the text of the case"""

    def __init__(self, name, src, prep, text):
        self.name, self.src, self.prep, self.text = name, src, prep, text

    def indir(self, d):
        """the starting files in the directory d, None when they cannot be made"""
        os.makedirs(d)
        return None if self.prep and self.prep(self.src, d) is None else d


class Gen:
    """what generate() of corpus.py gets"""

    def case(self, src, prep, text, name=None, sources=None):
        return Generated(name, src, prep, text)
