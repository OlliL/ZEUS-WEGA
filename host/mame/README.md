# host/mame: Lua scripts for MAME

The P8000 in the MAME of the owner (machine `p8000_16`, the console is the terminal of the P8000 in the slot `rs232`).

| Script | What it does |
|---|---|
| `wega_boot.lua` | boots WEGA from the hard disk to multi-user and logs in as `wega`; with `WEGA_CMD` set it also types that command. For the native build of increment 180 (disk 2 of `make -C host release`, `src` on `/z`). |

    WEGA_CMD='cd /z/src ; make PREFIX=/z/install all install' \
        mame p8000_16 -window -nothrottle -hard build/wega/images/disk2/wega-4.0-src.chd -autoboot_script host/mame/wega_boot.lua

MAME writes into the disk: start it on a copy. Drive 0 must be empty (a floppy there is booted by the 8-bit monitor). The
script types through the natural keyboard of MAME and reads the screen of the terminal from its refresh memory (data memory
1000-177F of its Z8); each step waits for a new row with its text: RETURN, X, NMI (the hardware test, the boot of
`md(0,16000)wega`), `login:`, `Password:`, the first prompt of the csh.

The tests of the release drive MAME from Python instead (`host/tools/mamerun.py`, `host/release/boottest.py`,
`host/release/installtest.py`: the console on a socket, without picture).

## ZEUS on the System 8000

The cartridge tape (and the controllers of the other disks) are in no release of MAME, only in the branch `s8000-development` of Mattis Lind (github.com/OlliL/mame, commit d9cf926ff0b). `MAME_ZEUS` of
`host/tools/paths.sh`, default `~/git/mame/s8000`:

    git clone -b s8000-development https://github.com/OlliL/mame.git ~/git/mame && cd ~/git/mame
    make -j5 SUBTARGET=s8000 SOURCES=src/mame/zilog/s8k.cpp REGENIE=1          # the S8000 only

ROMs in `~/git/mame/roms`: `s8000/` as `$MAME_S8000/roms`; `s8k_tcc/`: `tcc_34-0607-01a.u97` (CRC 106a23a2), `tcc_34-0608-01a.u96` (ebc69875), the EPROMs u97 and u96 of the tape controller.


The machine `s8000` of MAME (CPU-A, monitor 3.0, SMD controller; its other disk controllers and the cartridge tape are only in the branch `s8000-development`). ROMs, the setting of the
jumper "Support Segmented OS" (`s8000.cfg`; without it the segmented kernel does not run) and disks with ZEUS: `MAME_S8000` of `host/tools/paths.sh`, the repository github.com/tpaxia/Zilog_S8000.

| Script | What it does |
|---|---|
| `zeus_boot.py` | boots ZEUS on a copy of the disk without picture, the console on a socket; logs in, types the commands given, halts the system. |
| `zeus_install.py` | installs ZEUS from its tape onto an empty disk (needs `MAME_ZEUS`); `-d zd`: the 8-inch disk; `-d md`: the 5.25-inch disk, not tried, MAME needs the ROMs of its controller (`mwdc_34-*`). |

    python3 host/mame/zeus_boot.py 'uname -a' 'sum /zeus'          # -d DISK.chd: another disk; -w DIR: the work directory

By hand, in a window (MAME writes into the disk: take a copy):

    mame s8000 -window -rompath $MAME_S8000/roms -cfg_directory $MAME_S8000 -hard1 COPY.chd

The CHD must be uncompressed (`chdman info`: Compression: none; else `chdman copy -i OLD.chd -o COPY.chd -c none`): for a compressed one MAME writes into a `.dif` and loses blocks of zeros there, files are damaged without a message.

The way: "Press START to Load System": the button START (`+` of the number pad); the monitor tests the hardware and loads `stand/boot`, that `smd(0,15200)zeus`; fsck; the date (RETURN takes the last one, that of the release on a new disk), the
time (HH:MM, must be given), `login:` zeus, password jupiter.

## The network of 4.0 (increment 400)

| Script | |
|---|---|
| `netdisk.py` | makes a disk with the network: a kernel, the tree of `make install` and settings of `/etc/netstart` put on a disk of the release (ZEUS or WEGA). |
| `slipnet.py` | the other end of a serial line: SLIP or CSLIP (written from RFC 1144) to the TCP/IP of Linux in a namespace of its own, without root; `-e`, `-d` disturb the line. |
| `linejoin.py` | joins the serial lines of two machines. |

    python3 host/mame/netdisk.py zeus BASE.chd zeus.net INSTALL out.chd -s LINE=tty2 -s PROTOCOL=CSLIP -e /lib/slibc.a -e /bin/as -e /lib/as2 -e /lib/asz2
    python3 host/mame/slipnet.py 5701 /tmp/ctl -c &	# then MAME with a second line:
    # S8000: -slot_cpu:cpu_a:sio1:cha:tty2 null_modem -bitb2 socket.127.0.0.1:5701      P8000: -tty2 null_modem -bitb2 socket.127.0.0.1:5701
    # a command in the namespace: one line to the UNIX socket /tmp/ctl, such as "ping -c 3 192.168.8.2"; "=stat": the counters

ZEUS on SMD disks needs a kernel for them (sysgen, SMD: y).
