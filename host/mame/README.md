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
