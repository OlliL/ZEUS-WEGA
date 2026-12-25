# host/mame: Lua scripts for MAME

The P8000 in the MAME of the owner (machine `p8000_16`, the console is the terminal of the P8000 in the slot `rs232`).

| Script | What it does |
|---|---|
| `wega_boot.lua` | boots WEGA from the hard disk to multi-user and logs in as `wega`; with `WEGA_CMD` set it also types that command. For the native build of increment 180 (disk 2 of `make -C host release`, `src` and `old` on `/z`). |

    WEGA_CMD='cd /z/src ; make OLDROOT=/z/oldroot PREFIX=/z/install all install >& /z/make.log' \
        mame p8000_16 -window -nothrottle -hard build/wega/images/disk2/disk2.chd -autoboot_script host/mame/wega_boot.lua

MAME writes into the disk: start it on a copy. Drive 0 must be empty (a floppy there is booted by the 8-bit monitor). The
script types through the natural keyboard of MAME and reads the screen of the terminal from its refresh memory (data memory
1000-177F of its Z8); each step waits for a new row with its text: RETURN, X, NMI (the hardware test, the boot of
`md(0,16000)wega`), `login:`, `Password:`, the first prompt of the csh.

The tests of the release drive MAME from Python instead (`host/tools/mamerun.py`, `host/release/boottest.py`,
`host/release/installtest.py`: the console on a socket, without picture).

## ZEUS 3.21 on the System 8000

The machine `s8000` of MAME (CPU-A, monitor 3.0, SMD controller; its other disk controllers and the cartridge tape are only in the branch `s8000-development`). ROMs, the setting of the
jumper "Support Segmented OS" (`s8000.cfg`; without it the segmented kernel does not run) and disks with ZEUS: `MAME_S8000` of `host/tools/paths.sh`, the repository github.com/tpaxia/Zilog_S8000.

| Script | What it does |
|---|---|
| `zeus_boot.py` | boots ZEUS on a copy of the disk without picture, the console on a socket; logs in, types the commands given, halts the system. |

    python3 host/mame/zeus_boot.py 'uname -a' 'sum /zeus'          # -d DISK.chd: another disk; -w DIR: the work directory

By hand, in a window (MAME writes into the disk: take a copy):

    mame s8000 -window -rompath $MAME_S8000/roms -cfg_directory $MAME_S8000 -hard1 COPY.chd

The way: "Press START to Load System": the button START (`+` of the number pad); the monitor tests the hardware and loads `stand/boot`, that `smd(0,15200)zeus`; fsck; the date (RETURN takes the last one), the
time (HH:MM, must be given), `login:` zeus, password jupiter. The boot program of the disk has the sum of ours; its kernel was made with sysgen for the model 31 Plus and is not `/zeus` of the release.
