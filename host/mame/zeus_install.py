#!/usr/bin/env python3
"""zeus_install.py [-w DIR] TAPE.tap: install ZEUS 3.21 from its tape onto an empty disk on the System 8000 of MAME, as the manual
says: the monitor loads the boot program from the tape (Z T), sawbz writes block 0, samkfs makes the root and /usr, sarestor
reads the four dumps; the kernel of the disk is booted, /etc/makenewfs makes /tmp and /z. No picture; the console into
DIR/console.log. Leaves DIR/disk.chd (an SMD disk of 128 MB, 1024/8/32, model 31 Plus). Exit status 1: a step was not seen.
Needs MAME_ZEUS (host/tools/paths.sh): the MAME with the cartridge tape controller."""
import argparse
import os
import shutil
import signal
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import paths  # noqa: E402
import zeus_boot  # noqa: E402

BOOT = 'Boot\n: '
FS = (('8000', 'smd(0,15200)'), ('12000', 'smd(0,0)'))		# the root, /usr: blocks and place, as sawbz and the kernel have them
BAD = ('disk write error', 'ape read error', "Can't open disk", 'I/O error', "Can't stat", 'cannot mount', 'Checksum error', 'Resynced',
       'Cannot determine model')


class Install(zeus_boot.Zeus):
    def step(self, text, answer):
        out = self.expect(text)
        for b in BAD:
            if b in out:
                raise TimeoutError('%r in the output: %r' % (b, out[-300:]))
        self.send(answer + '\r', parity=False)

    def install(self):
        self.quiet = 1800	# sarestor says nothing while it reads a dump: minutes on a busy host
        for text, answer in (
                [('Press START to Load System', 'Z T'), (BOOT, 'ct(0,2)'), ('standard configuration', 'y')]
                + [x for size, place in FS for x in ((BOOT, 'ct(0,3)'), ('file sys size: ', size), ('file system: ', place), ('(m n): ', '16 256'))]
                + [(BOOT, 'ct(0,4)'), ('factory-supplied', 'y'), ('want instructions', 'n'), ('configuration information in block 0', 'y'),
                   ('restor the root', 'y'), ('restor the /usr', 'y')]
                + [('type disk: ', ''), ('disk unit', ''), ('offset', '')] * 2
                + [('Tape unit number? ', '0'), ('OK to restor', 'y')]):
            self.step(text, answer)
            print('zeus_install: %s' % (answer or 'RETURN'), flush=True)
        self.step(BOOT, 'smd(0,15200)zeus')
        self.step('Single-User Mode', 'chmod 700 /etc/makenewfs; /etc/makenewfs')
        for text, answer in (('<cr>):', '11/20/84'), ('HH:MM):', '12:00'), ('MD disk drives', 'n'), ('ZD disk drives', 'n'), ('want to proceed', 'y'),
                             ('made non-executable', 'sync; sleep 5; sync; sleep 5; echo ALL-DONE')):
            self.quiet = 1500 if text == 'made non-executable' else 300	# lost+found: 5 minutes of the machine without a line, on a busy host more
            self.step(text, answer)
        self.expect('\nALL-DONE\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('-w', dest='work')
    ap.add_argument('tape')
    a = ap.parse_args()
    work = os.path.abspath(a.work or tempfile.mkdtemp(prefix='zeus_install.', dir=paths.WORK))
    os.makedirs(work, exist_ok=True)
    empty = os.path.join(work, 'empty.chd')
    subprocess.run([paths.CHDMAN, 'createhd', '-o', empty, '-chs', '1024,8,32', '-ss', '512', '-c', 'none', '-f'], check=True, stdout=subprocess.DEVNULL)
    shutil.copyfile(a.tape, os.path.join(work, 'tape.tap'))
    signal.signal(signal.SIGTERM, lambda *x: sys.exit('zeus_install: stopped'))	# close() then ends MAME too
    z = Install(work, empty, paths.MAME_ZEUS, os.path.join(os.path.dirname(paths.MAME_ZEUS), 'roms'),
                ('-slot_tape', 'tcc', '-tape1', 'tape.tap'), 30000)
    os.remove(empty)
    try:
        z.install()
        print('zeus_install: installed: %s/disk.chd' % work)
    except TimeoutError as e:
        sys.exit('zeus_install: %s' % e)
    finally:
        z.close()


if __name__ == '__main__':
    main()
