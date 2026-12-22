# 176 The devices the emulator still lacks

## Status

done 2026-12-21: no device is built (owner 2026-12-21: the programs have no code of their own for mt, rd, cpu2); the floppy
model got the write protected disk and the change of a disk in an open drive, the cases that waited for "the tape" run on
floppies.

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
| mt (b 3, c 3): the tape | none with code of its own: tar, dump, restor, dumpdir change the volume by the size the floppy driver gives (ioctl SHOWFD, `src/wega/cmd/tar.c` inBL), cpio's chgreel follows any error of a character device, labelit tests only the name (rmt...), dd `files=` only calls ioctl 0x6300 (that code runs already). A driver would test `src/wega/uts/dev/mt.c`, not the programs | records, a file mark, the end of the medium, the rewind | not to build (owner 2026-12-21) |
| rd (b 5, c 5): the RAM disk | none: no program of `src/common/cmd` opens /dev/rd; mkfs, fsck, mount have no code of their own for it | a block device over memory | not to build (owner 2026-12-21) |
| cpu2 (b 4, c 4): the second processor (MP 600) | none: no program of `src/common/cmd` opens /dev/cpu2 | unknown; documents of the board needed | not to build (owner 2026-12-21) |
| u1 .. u6 (majors 10 to 15): the user drivers | none: conf.c of WEGA has no driver there (nodev) | nothing | not to build (no driver in WEGA) |
| a second user at another terminal | none: write, wall, talk, mesg, getty, login already have the terminals of A5 (`machine: device ttyN image:FILE`, `line`; 88 to 96 % covered); write `no-permission` reaches the same line (perm:) with ENXIO as with a refused open; tty0 runs the code of the console | nothing | nothing to build |

## Done (2026-12-21)

- The floppy model (`host/z8k-emu/drv_fd.c`): an image without write permission is a write protected disk (it opens, a
  write ends with EIO: the 8-bit part answers C3, fdint sets B_ERROR); a disk put into the drive while the device is open
  (operator insert) is read and written from then on (before, the device kept the image of the old disk).
- Cases on floppies for what the findings had put on "the tape": tar `disks-write-protected` (archiv write error, format
  and change of the disk), cpio `reel-write` and `reel-end` (chgreel: the end of a disk, "That didn't work", the second
  disk; an empty name), restor `r-two-disks` (readarchiv: the next disk, "Not a dump-archiv", "Wrong archiv"). Coverage:
  tar 79.6 -> 80.6 %, cpio 76.3 -> 79.5 %, restor 73.4 -> 78.3 %; the reasons in their findings.json name what is left.
- Not done, recorded in the findings: tar's "insert previous disk" (backarchiv over the start of a disk) and its format of
  a disk (the format program of the 8-bit part); talk with an answering peer (`machine: line tty2 SCRIPT` could play it).

## Done when

- Every device of the list is built (with its cases) or recorded as not to be built, with the reason.
