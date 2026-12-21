# 176 The devices the emulator still lacks

## Status

open (created 2026-12-20, owner): filled while 175 is worked on; after 175 the owner decides for each device whether it is built.

## Goal

One list of the devices of WEGA that z8k-emu does not model, each with the programs and corpus cases that wait for it and
what a driver would need (in the architecture of `162-kernel-memory-model.md`, layers 1 to 6). For each device the decision:
built (a step of this increment) or not built (the reason; the cases stay recorded in the program's `findings.json`).

## The devices

From 175 ("New devices", entered 2026-11-28, owner): The serial line and /dev/lp belong to 175 (A5, A6; owner 2026-12-19). The other devices that the emulator does not support today
are built after 175, as drivers of the architecture of
`162-kernel-memory-model.md` (layers 1 to 6): further terminals (sio tty0, tty2..tty7 with their own backends, sy
/dev/tty), lp, mt, rd, cpu2 and usr1..6. Witnesses: write and wall to another user's terminal (write `no-permission`:
ENXIO without a model), remote on /dev/tty0, login and getty beyond the console, rm with a terminal on stdin (its
corpus says "the emulator has no terminal", written before the console model: to check here first), tar, cpio,
dump, restor on a tape (mt is not in the installation's /dev: by mknod).

Built since (in 175): the terminals tty0, tty2 .. tty7 (`machine: device ttyN line:CMD`, A5), the printer lp (A6), the
line discipline (A2). What z8k-emu still lacks (`host/z8k-emu/devsw.c`: a major without a driver answers ENXIO):

| Device | Programs and cases waiting | What a driver needs | Decision |
|---|---|---|---|
| mt (b 3, c 3): the tape | tar, cpio, dump, restor, dumpdir, labelit, dd: their corpora write and read the archive as a file (labelit: a file named rmt0); not shown: the end of a tape (a second volume asked for), the records of a tape (a read returns one block), rewind on close, the no-rewind device | records, a file mark, the end of the medium, the rewind; a backend file per tape as the fd driver has | open |
| rd (b 5, c 5): the RAM disk | none known in the corpora (to look: mkfs, mount, fsck on /dev/rd) | a block device over memory | open |
| cpu2 (b 4, c 4): the second processor (MP 600) | none known (to look: a program that opens /dev/cpu2) | unknown; documents of the board needed | open |
| u1 .. u6 (majors 10 to 15): the user drivers | none: conf.c of WEGA has no driver there (nodev) | nothing | not to build (no driver in WEGA) |
| a second user at another terminal | write `no-permission` (the case still says "no model: ENXIO"; with `device ttyN line` to check), wall to more than one terminal, login and getty on tty0 beyond ct | the terminals exist (A5): perhaps only cases | to check first |

## Done when

- Every device of the list is built (with its cases) or recorded as not to be built, with the reason.
