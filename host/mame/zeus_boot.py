#!/usr/bin/env python3
"""zeus_boot.py [-d DISK.chd] [-w DIR] [-q SECONDS] [COMMAND ...]: boot ZEUS on the System 8000 of MAME (machine s8000) without picture, log in,
type the commands, halt the system. The disk (default: the one of MAME_S8000, host/tools/paths.sh) is copied: MAME writes into it.
The output of the commands goes to stdout, the whole console into DIR/console.log. Exit status 1: a step was not seen."""
import argparse
import os
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import paths  # noqa: E402

DISK = os.path.join(paths.MAME_S8000, 'build', 'zeus-3.21-serial-128-plzasm-upgrade.chd')
QUIET = 90		# so many seconds without any output: the step has failed
LUA = '''
-- the control: polls the file ctl for "start" (the START button of the front panel) and "exit"
local start = manager.machine.ioport.ports[":FRONTPANEL"].fields["Start"]
local down, last = nil, 0
emu.register_periodic(function()
  local t = manager.machine.time:as_double()
  if down and t >= down then start:set_value(0); start:clear_value(); down = nil end
  if t - last < 0.2 then return end
  last = t
  local f = io.open("ctl", "r")
  if not f then return end
  local l = f:read("*l"); f:close()
  os.remove("ctl")
  if l == "start" then start:set_value(1); down = t + 0.3
  elseif l == "exit" then manager.machine:exit() end
end)
'''


class Zeus:
    def __init__(self, work, disk, mame=paths.MAME_BIN, roms=os.path.join(paths.MAME_S8000, 'roms'), options=(), seconds=3000, switch=0x40):
        """options: more of the command line of MAME (zeus_install.py: the tape); switch: the boot device on the CPU board (0x40 smd, 0x80 md, 0xC0 zd)"""
        self.work, self.quiet = work, QUIET
        os.makedirs(os.path.join(work, 'cfg'), exist_ok=True)
        shutil.rmtree(os.path.join(work, 'diff'), ignore_errors=True)	# of a run before: MAME would lay it over the new disk
        shutil.copyfile(disk, os.path.join(work, 'disk.chd'))
        shutil.copyfile(os.path.join(paths.MAME_S8000, 's8000.cfg'), os.path.join(work, 'cfg', 's8000.cfg'))
        if switch != 0x40:
            cfg = os.path.join(work, 'cfg', 's8000.cfg')
            with open(cfg, encoding='utf-8-sig') as f:
                s = f.read()
            port = '<port tag=":slot_cpu:cpu_a:DIPSW" type="DIPSWITCH" mask="192" defvalue="64" value="%d" />' % switch
            with open(cfg, 'w') as f:
                f.write(s.replace('<input>', '<input>' + port))
        with open(os.path.join(work, 'ctl.lua'), 'w') as f:
            f.write(LUA)
        srv = socket.socket()
        srv.bind(('127.0.0.1', 0))
        srv.listen(1)
        srv.settimeout(60)
        args = [mame, 's8000', '-rompath', roms, '-hard1', 'disk.chd', '-cfg_directory', 'cfg',
                '-nvram_directory', 'nvram', '-diff_directory', 'diff', '-video', 'none', '-sound', 'none', '-nothrottle', '-seconds_to_run', str(seconds),
                '-slot_cpu:cpu_a:sio0:chb:console', 'null_modem', '-bitb1' if '-bitb2' in options else '-bitb', 'socket.127.0.0.1:%d' % srv.getsockname()[1], '-autoboot_script', 'ctl.lua', *options]
        with open(os.path.join(work, 'mame.out'), 'wb') as out:
            self.proc = subprocess.Popen(args, cwd=work, stdout=out, stderr=subprocess.STDOUT,
                                         env=dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy'))
        try:
            self.conn = srv.accept()[0]
        except socket.timeout:
            self.proc.kill()
            raise
        srv.close()
        self.conn.settimeout(0.3)
        self.buf, self.last = '', time.time()
        self.log = open(os.path.join(work, 'console.log'), 'w')

    def pump(self):
        try:
            d = self.conn.recv(65536)
        except socket.timeout:
            return
        if d:
            t = ''.join(chr(c & 0x7f) for c in d if c & 0x7f != 13)	# 7 bits, even parity
            self.buf += t
            self.last = time.time()
            self.log.write(t)
            self.log.flush()

    def expect(self, text):
        """wait until text has come since the last send; returns what came with it"""
        self.last = time.time()
        while text not in self.buf:
            if self.proc.poll() is not None or time.time() - self.last > self.quiet:
                raise TimeoutError('not seen: %r; the last output: %r' % (text, self.buf[-300:]))
            self.pump()
        end = time.time() + 0.7
        while time.time() < end:
            self.pump()
        return self.buf

    def send(self, text, parity=True):
        """parity: 7 bits, even (getty and after it); the monitor, the boot program and the single-user shell: 8 bits"""
        self.buf = ''
        for ch in text.encode('ascii'):
            self.conn.send(bytes([ch | 0x80 if parity and bin(ch).count('1') % 2 else ch]))
            time.sleep(0.03)
            self.pump()

    def control(self, cmd):
        tmp = os.path.join(self.work, 'ctl.new')
        with open(tmp, 'w') as f:
            f.write(cmd + '\n')
        os.rename(tmp, os.path.join(self.work, 'ctl'))

    def boot(self):
        self.expect('Press START to Load System')
        self.control('start')
        self.expect('<cr>):')
        self.send('\r')
        self.expect('HH:MM):')
        self.send('12:00\r')
        self.expect('login:')
        self.send('zeus\r')
        self.expect('assword:')
        self.send('jupiter\r')
        self.expect('\n#1 ')
        self.n = 1

    def command(self, cmd):
        """type a command to the csh; returns its output"""
        self.n += 1
        self.send(cmd + '\r')
        out = self.expect('\n#%d ' % self.n)
        return out[out.index('\n') + 1:out.rindex('\n') + 1]

    def halt(self):
        self.send('/etc/halt\r')
        self.expect('HALT PROCEDURE COMPLETED')

    def close(self):
        if self.proc.poll() is None:
            self.control('exit')
            try:
                self.proc.wait(20)
            except subprocess.TimeoutExpired:
                self.proc.kill()
        self.conn.close()
        self.log.close()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('-d', dest='disk', default=DISK)
    ap.add_argument('-w', dest='work')
    ap.add_argument('-q', dest='quiet', type=int, default=QUIET, help='a command (and, when it is more than the default, a step of the boot) may be silent for so many seconds')
    ap.add_argument('commands', nargs='*')
    a = ap.parse_args()
    work = os.path.abspath(a.work or tempfile.mkdtemp(prefix='zeus_boot.', dir=paths.WORK))
    signal.signal(signal.SIGTERM, lambda *x: sys.exit('zeus_boot: stopped'))	# close() then ends MAME too
    z = Zeus(work, a.disk)
    z.quiet = max(QUIET, a.quiet)	# fsck of an empty file system is silent for long when the host is busy
    try:
        z.boot()
        print('zeus_boot: booted, logged in (%s)' % work, flush=True)
        z.quiet = a.quiet
        for c in a.commands:
            print('# %s\n%s' % (c, z.command(c)), end='', flush=True)
        z.halt()
        print('zeus_boot: halted')
    except TimeoutError as e:
        sys.exit('zeus_boot: %s' % e)
    finally:
        z.close()


if __name__ == '__main__':
    main()
