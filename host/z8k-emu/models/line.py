#!/usr/bin/env python3
"""line.py SCRIPT [WORKDIR]: what is at the other end of a serial line of z8k-emu (line.c: the backend line:CMD of a device; stdin: what
the guest sends, stdout: what it receives). Started by every first open of the line, again after every last close.

SCRIPT, a line each (# at the start: a comment; TEXT to the end of the line, a blank at its end as \\s, with \\r \\n \\b \\e \\\\ \\NNN (octal)):
  expect TEXT        wait until TEXT has come (behind what the expect before it found); after 30 seconds, or when the line has
                     gone, the rest of the script is left out
                     (compared without bit 7: getty sends a parity)
  send TEXT          to the guest, without a newline of its own
  file FILE          the bytes of FILE to the guest
  wait SECONDS       (with "pace N" in the machine of the guest: N times as fast, as a sleep of the guest)
  timeout SECONDS    of the expects that follow
  hangup             the end: the line goes dead (with "modem": the carrier is lost)
  system DIR PROGRAM [ARG...]
                     the line is now the terminal (console tty) of a second WEGA, which runs PROGRAM to its end; DIR/machine: more lines of
                     its machine (z8k-emu run.c), DIR/root: its layer over the tree (Z8K_OVERLAY), it works in DIR
  call N             what follows is for the N-th call of the line (without it: for every one, or those that have no part of their own)
Behind the script: until the guest has closed the line. When it closes, everything it has sent before still counts: the rest of the script runs on
it, what is sent then goes nowhere (so the log does not depend on how fast this program is).

SCRIPT.log: what came from the guest (with hangup: up to the end of the last expect, what comes behind it depends on the time), an entry per call ("call N", then the text in lines, escaped; an expect that did not come is named).
A call that is hung up (speed 0) before a character has gone either way leaves no entry.
WORKDIR: where the run directory of a second WEGA is made (default beside Z8K_MACHINE)."""
import os
import re
import select
import signal
import subprocess
import sys
import time

ESC = {'n': b'\n', 'r': b'\r', 'b': b'\b', 'e': b'\x1b', 's': b' ', 't': b'\t', '\\': b'\\'}


def text(s):
    return re.sub(rb'\\([0-7]{1,3}|.)', lambda m: ESC[m[1].decode()] if m[1].decode() in ESC else
                  bytes([int(m[1], 8) & 255]) if m[1].isdigit() else m[1], s.encode('utf-8'))


def show(b):
    out = ''
    for c in b:
        out += {10: '\\n\n', 13: '\\r', 92: '\\\\'}.get(c) or (chr(c) if 32 <= c < 127 else '\\%03o' % c)
    return out + ('' if not out or out.endswith('\n') else '\n')


class Gone(Exception):
    pass


class Line:
    def __init__(self):
        self.got = b''
        self.low = b''		# without bit 7
        self.pos = 0
        self.eof = False
        self.hung = self.sent = False
        self.gone, self.wake = os.pipe()	# readable: the guest has closed the line (SIGHUP)
        os.set_blocking(self.wake, False)
        self.sending = False

    def hup(self, *_):
        self.hung = True
        try:
            os.write(self.wake, b'x')
        except BlockingIOError:
            pass
        if self.sending:
            raise Gone

    def closed(self, secs=0):
        return bool(select.select([self.gone], [], [], secs)[0])

    def read(self, secs):
        """False: nothing came in secs"""
        if self.eof:
            raise Gone
        r = select.select([0, self.gone], [], [], secs)[0]
        if not r:
            return False
        if 0 not in r and not select.select([0], [], [], 0)[0]:	# closed, and all that was sent is read
            self.eof = True
            raise Gone
        b = os.read(0, 4096)
        if not b:
            self.eof = True
            raise Gone
        self.got += b
        self.low += bytes(c & 127 for c in b)
        return True

    def expect(self, t, secs):
        end = time.monotonic() + secs
        while True:
            i = self.low.find(t, self.pos)
            if i >= 0:
                self.pos = i + len(t)
                return True
            if not self.read(max(0, end - time.monotonic())) and time.monotonic() >= end:
                return False

    def send(self, b):
        try:
            self.sending = True
            while b and not self.closed():
                b = b[os.write(1, b):]
                self.sent = True
        except (Gone, BrokenPipeError):
            pass
        finally:
            self.sending = False


def pace():
    """the line "pace SLEEP [ALARM]" of the guest's machine, None"""
    try:
        with open(os.path.join(os.environ.get('Z8K_MACHINE', ''), 'machine')) as f:
            return next((ln for ln in f if ln.startswith('pace ')), None)
    except OSError:
        return None


def system(d, argv, work):
    """a second WEGA with the line as its terminal"""
    n = 0
    while True:
        md = '%s.peer%d' % (work, n)
        try:
            os.makedirs(os.path.join(md, 'pids'))
            break
        except FileExistsError:
            n += 1
    more = os.path.join(d, 'machine')
    with open(os.path.join(md, 'machine'), 'w') as f:
        f.write('console tty\npids\n' + (pace() or '') + (open(more).read() if os.path.exists(more) else ''))
    env = dict(os.environ)
    for k in ('Z8K_COVER', 'Z8K_SC_TRACE', 'Z8K_WRITELOG', 'Z8K_KILLLOG', 'Z8K_MOUNTS', 'Z8K_TMPDIR'):
        env.pop(k, None)
    root = os.path.abspath(os.path.join(d, 'root'))
    os.makedirs(os.path.join(root, 'tmp'), exist_ok=True)
    env.update(Z8K_MACHINE=md, Z8K_OVERLAY=root)
    p = subprocess.Popen([env['Z8K_EMU'], '-r', env['Z8K_ROOT'], '-e', 'PATH=/bin:/usr/bin', '-e', 'HOME=/'] + argv, cwd=d, env=env, stderr=1)
    return p.wait()


def parts(lines):
    """{call: its lines}, 0 those for every call"""
    out, n = {0: []}, 0
    for ln in lines:
        ln = ln.rstrip('\n')
        if not ln.strip() or ln.startswith('#'):
            continue
        k, _, a = ln.partition(' ')
        if k == 'call':
            n = int(a)
            out[n] = []
        else:
            out[n].append((k, a))
    return out


def main():
    os.umask(0o022)	# not the umask of the guest program that opened the line (uucico of ZEUS 3.21 sets 0133): the peer is a machine of its own
    script = sys.argv[1]
    work = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else os.environ.get('Z8K_MACHINE', 'line'))
    logf = script + '.log'
    call = 1 + (sum(1 for ln in open(logf) if re.match(r'== call \d+$', ln)) if os.path.exists(logf) else 0)
    with open(script) as f:
        p = parts(f)
    line, note, secs, k, a = Line(), '', 30.0, '', ''
    signal.signal(signal.SIGHUP, line.hup)
    signal.signal(signal.SIGPIPE, signal.SIG_IGN)
    ended = False
    try:
        for k, a in p.get(call, p[0]):
            if k == 'expect':
                if not line.expect(text(a), secs):
                    note = 'not seen: %s\n' % a
                    break
            elif k == 'send':
                line.send(text(a))
            elif k == 'file':
                with open(a, 'rb') as f:
                    line.send(f.read())
            elif k == 'wait':
                line.closed(float(a) / int((pace() or 'pace 1').split()[1]))
            elif k == 'timeout':
                secs = float(a)
            elif k == 'system':
                w = a.split()
                line.sending = True	# a hangup ends it at once
                note = 'system: exit %d\n' % system(w[0], w[1:], work)
                ended = True
                break
            elif k == 'hangup':
                line.got = line.got[:line.pos]
                ended = True
                break
            else:
                note = 'unknown line: %s %s\n' % (k, a)
                break
        while not ended:
            line.read(None)
    except (Gone, BrokenPipeError):
        if k == 'expect' and not note and text(a) not in line.low:
            note = 'not seen: %s\n' % a
    if line.hung and not line.got and not line.sent:	# opened and hung up at once (the getty of ct for utmp): mostly the signal comes before this
        return						# program can take it, then there is no log either
    with open(logf, 'a') as f:
        f.write('== call %d\n%s%s' % (call, show(line.got), note))


if __name__ == '__main__':
    main()
