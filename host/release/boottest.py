#!/usr/bin/env python3
"""boottest.py - boot a WEGA disk image in MAME and run commands on it (increment 180, step 2).

  boottest.py IMAGE.chd WORK [--single]

The image is copied into WORK (MAME writes into its disk); MAME runs there without picture (host/tools/mamerun.py: its own
process, the console on a free port, its files in WORK; it ends by the exit of its Lua control, nothing else is stopped).
Default, multi-user: RETURN and X at the 8-bit monitor (no floppy: DISK ERROR, then its prompt), NMI at the 16-bit one: the hardware test, then the monitor boots the kernel
md(0,16000)wega by itself (mame/LOG.md of the repository P8000, section 7, step 9); login wega, password root; then the
commands of COMMANDS, each must print what it expects. --single: the same, then O D (the primary boot loader from
block 0 of the disk), RETURN twice (the boot loader, the default kernel): the single-user shell, the same commands.
The console goes to WORK/console.log. Exit status 0: every command as expected."""
import os
import shutil
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
from mamerun import Session  # noqa: E402

# a command and a text its output must hold (fsck: the scratch file of a large file system, as rc_csh)
COMMANDS = [
    ('uname -a', 'P8000 WEGA 3.21 SYS III'),
    ('/etc/fsck -n -t /tmp/scratch /dev/rmd0', '** Phase 5 - Check Free List'),
    ('/etc/fsck -n -t /tmp/scratch /dev/rmd2', '** Phase 5 - Check Free List'),
    ('/etc/fsck -n -t /tmp/scratch /dev/rmd3', '** Phase 5 - Check Free List'),
    ('/etc/fsck -n -t /tmp/scratch /dev/rmd4', '** Phase 5 - Check Free List'),
    ('ls /usr/bin | wc -l', '\n'),
    ('df', '/usr'),
    ("echo 'main(){printf(\"hello %d%c\", 6*7, 10);}' > /tmp/t.c", ''),	# no backslash: the echo of csh reads \n
    ('cc -o /tmp/t /tmp/t.c ; /tmp/t', 'hello 42'),
    ('scc -o /tmp/s /tmp/t.c ; /tmp/s', 'hello 42'),
    ('rm -f /tmp/t /tmp/s /tmp/t.c ; sync', ''),
]


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if len(a) != 2:
        sys.exit(__doc__.split('\n\n')[1])
    single = '--single' in sys.argv
    img, work = os.path.abspath(a[0]), os.path.abspath(a[1])	# MAME runs in WORK
    os.makedirs(work, exist_ok=True)
    hard = os.path.join(work, 'disk.chd')
    shutil.copy(img, hard)
    bad = 0
    with Session('p8000_16', work=work, hard=hard, seconds=3000) as m:
        m.expect('Press RETURN', 120)
        m.send('\r')
        m.expect('>', 30)		# no floppy: DISK ERROR, the prompt of the 8-bit monitor
        m.send('X\r')			# the 16-bit board
        m.expect('Press NMI', 120)
        if single:
            m.send('O D\r')
            m.expect('> ', 60)
            m.send('\r')
            m.expect(': ', 60)
            m.send('\r')
            prompt = '#'
            m.expect('Single-User Mode', 900)
            m.expect(prompt, 60)
        else:
            m.control('nmi')
            m.expect('login:', 1800)
            m.send('wega\r', parity=True)
            m.expect('assword:', 60)
            m.send('root\r', parity=True)
            prompt = '#'
            m.expect(prompt, 120)
        time.sleep(2)
        m.send('\r', parity=True)
        m.expect(prompt, 60)
        for cmd, want in COMMANDS:
            # the end of a command: a mark that its echo does not hold (the typed line has END split by '')
            time.sleep(1)		# the prompt first: a character typed before it can get lost
            m.send(cmd + " ; echo '=EN''D='\r", parity=True)
            out = m.expect('\n=END=', 900)
            ok = want in out
            bad += not ok
            print('%-4s %s' % ('ok' if ok else 'FAIL', cmd))
            if not ok:
                print(out[-600:])
        m.send('sync\r', parity=True)
        m.expect(prompt, 60)
    print('boottest: %d of %d commands as expected (%s)' % (len(COMMANDS) - bad, len(COMMANDS), os.path.join(work, 'console.log')))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
