# z8k-emu

A user-mode Z8001/Z8002 emulator that runs the **original WEGA executables** (cc, scc, cas, ld, ar, ps, ...)
unmodified on Linux and macOS. The WEGA system calls are carried out on the host. It is the reference ("oracle") of
the reconstruction: run the original, run the rebuilt program, compare the output byte for byte.

Only user mode is emulated: no interrupts, no privileged or I/O instructions. Around the program the emulator keeps a
**machine**: WEGA's /dev with its devices, the mounted file systems, the users, the console and the memory of the
kernel with its process table, so that programs that look at the system (ps, pstat, df, adb -k, devnm, ...) see a
WEGA system. How it is built: `ARCHITECTURE.md`.

## Build

    make                 # ./z8k-emu: C99 and POSIX, needs only cc and make
    make CC=clang        # the same with clang (the macOS compiler): no warning with gcc and clang (-Wall)
    make clean
    make devtab          # devtab_gen.c anew from devtab.wega (checked in)
    make fpe             # fpe_gen.c anew from src/wega/uts/conf/fpe.s (checked in; needs python3)

What differs between the hosts is in `host.c` (`host.h`): the path of an open file (`fdpath`: F_GETPATH on macOS), the program of a
process (`host_exe`: /proc on Linux, proc_pidpath and _NSGetExecutablePath on macOS), mknod of a fifo or a plain file (`host_mknod`:
mkfifo; macOS gives mknod to the super-user only), the end of a stream to a model, the warning for a case-insensitive volume.

`make all` in `host` builds it as well.

## Prerequisites (not in git)

The original WEGA file tree (bin/, lib/, usr/include/, /wega, ...), e.g. the extracted disk images. The originals are
copyrighted and not part of this repository; see `../KNOWLEDGE.md`, section "Inputs".

## Usage

    z8k-emu [-r ROOT] [-t|-T] [-v] [-e NAME=VALUE] [-0 ARGV0] PROGRAM [ARG...]

| Option | Meaning |
|---|---|
| `-r ROOT` | the WEGA tree: absolute guest paths (`/bin/ar`, `/lib/cpp`, `/usr/include/...`) are looked up below ROOT; `ROOT/tmp` is made and is the guest's /tmp (see `Z8K_TMPDIR`) |
| `-e NAME=VALUE` | a variable of the guest's environment (default `PATH=/bin:/usr/bin`, `HOME=/`; the same name replaces the default) |
| `-0 ARGV0` | the guest's `argv[0]` instead of the path (as a shell gives the name typed: mv, cp, ln choose their work by it) |
| `-t` | trace every instruction (address, opcode word, r0-r7, SP, flags) on stderr |
| `-T` | as `-t`, and every instruction of the floating point emulator (the line of `fpe.s`, r0-r15, flags) |
| `-v` | report the memory segments as they are allocated |

`PROGRAM` is a guest path (below ROOT) or, without `-r`, a host path. Relative guest paths are those of the current
host directory. A file outside ROOT and the working directory is invisible to the guest.

The exit status is the guest's; a guest killed by a signal kills the emulator by the same signal. 126: the program
cannot be loaded; 255: an emulation error (an illegal or unimplemented instruction, with a register dump).

Formats: non-segmented `E707` (combined I and D) and `E711` (separate I and D), segmented `E607` and `E611`; overlays
(`E705`). A child of the guest (fork, exec: cc runs its passes) runs in the emulator as well; a text file that starts
with `#!NAME` is run by NAME with the file as its first argument (NAME without a path: /bin, then /usr/bin), as WEGA's
kernel does.

### Environment of the host

| Variable | Meaning |
|---|---|
| `Z8K_MACHINE=DIR` | the machine of the run, a directory shared by all processes of the run (below). Without it: the host's /dev and clock, no user model, no console, no kernel memory |
| `Z8K_OVERLAY=DIR` | a layer over ROOT: a guest path that exists in DIR is taken from there, a new name whose directory exists in DIR is made there; a directory in both lists the names of both (the layer's first); an empty `.wh.NAME` hides NAME of the tree; a `/tmp` in the layer is the whole guest /tmp. ROOT never changes under a layer (copy on write): a call that changes a name of the tree (open for writing, creat, link, mknod, chmod, chown, utime) makes the directories above it in DIR (those the tree has: a name below a directory missing in both fails with ENOENT as without a layer) and copies the file there first; unlink and rmdir leave a whiteout; the rename of a directory of the tree (link of a directory) is refused (EPERM) |
| `Z8K_WRITELOG=FILE` | every guest path a call changes in the tree or in the layer (not /tmp, not /dev), one line each, appended, also when the call then fails: the corpus runner keeps the paths that are changed at the end and holds them against what a case declares (ROOT_WRITES) |
| `Z8K_TMPDIR=DIR` | the guest's /tmp is DIR instead of `ROOT/tmp` (a mount: `..` of it is ROOT, so that pwd finds /tmp/NAME) |
| `Z8K_NOCASEWARN=1` | macOS: no warning when the guest /tmp or the working directory is on a case-insensitive volume (the default one: `cc.N.s` and `cc.N.S` of the cc driver are one file there, codgen then stops with "local ascii table overflow"; use `Z8K_TMPDIR` on a case-sensitive volume, `host/tools/macvol.sh`) |
| `Z8K_ROOTLOG=FILE` | every guest path looked up below ROOT (not /tmp, /dev) is appended to FILE: the files of the tree a run depends on |
| `Z8K_WEGAFS=PATH` | the path of `host/tools/wegafs.py` (mount unpacks a file system image with it) |
| `Z8K_SC_TRACE=FILE` | every system call (host pid, number, r0-r3, result) and the host path of each open appended to FILE (the processes of a run share it; corpora: `CORPUS_SC_TRACE=NAME,...`, the file `CASE.sctrace` beside the case directory) |
| `Z8K_EXEC_TRACE=1` | every exec (path and arguments) on stderr |
| `Z8K_SYSMODE=1` | for objects of the kernel linked into a program (`compare/uts/netstack`): `ldctl` of fcw reads as system mode with interrupts on, writing it does nothing |
| `Z8K_COVER=FILE` | the addresses of the instructions each program image executed, a line per image (at the exec of the next one and at the end of the process) appended to FILE: the guest path, then the addresses in hex (segment << 16 \| offset); `host/tools/execcov.py` merges them per procedure (the coverage of a corpus). Of a process ended by SIGKILL the file FILE.live.PID.N stays (its path in 1024 bytes, then a bit per address); `host/tools/corpuscov.py` reads it |
| `Z8K_SEGV_TRACE=FILE` | a line for every access outside the memory of a program, appended to FILE: the program, the instruction and its address, the address of the access, the size of the segment, where the stack begins ("Limits of the segments") |
| `Z8K_TMPLOG=FILE` | the process numbers, programs and what they do below /tmp, one line each (clashes of temporary names) |

## The machine

`Z8K_MACHINE=DIR`: the file `DIR/machine` describes the machine, one line each (`#` starts a comment). The corpus
runner writes it from the `machine:` lines of a case (`compare/README.md`).

| Line | Meaning |
|---|---|
| `user UID GID` | the guest runs as that WEGA user (0 is root): the kernel's permission rules (see Users) |
| `time SECONDS` | the clock stands at SECONDS since 1970 (the guest's zone is EST) |
| `console` | the minimal terminal: fds 0, 1, 2 are /dev/console, and /dev/console and /dev/tty are it (see Console) |
| `console tty` | the terminal with its line discipline, the settings kept for the run (see Console) |
| `console keep` | the same, its settings kept for the run in `DIR/console` (every process and later step sees them) |
| `pids` | the process numbers are the same in every run, kept in the directory `DIR/pids` (made by the caller; see Processes) |
| `segment0` | a segmented program without a segment 0 gets one of 64 KiB, filled with zeros: null pointers are followed, where the machine gives SIGSEGV (for `/lib/gopt`, which would end at a block that nothing reaches) |
| `mount DEV DIR` | a file system mounted at the start: DEV a name of /dev, DIR a guest directory; without one WEGA's md2 /, md0 /usr, md3 /tmp |
| `pace SLEEP [ALARM]` | the waits go by faster: a pause that waits for an alarm (sleep of the library) SLEEP times, an alarm over another call (a read, an open) ALARM times (default 1); the clock does not. Two waits that a program or a case measures against each other need the same factor. Test: `tests/pgrp.c` |
| `space DIR BLOCKS [INODES]` | the file system of the files below DIR (a guest directory, `.` the one the steps start in) has that many free blocks of 512 bytes (and i-nodes) when the run begins: beyond them ENOSPC, as the kernel allocates (`fault.c`) |
| `bad FILE BLOCK [write]` | block BLOCK (from 0) of FILE (a guest path, a file of the starting directory, the image of a device) gives EIO when read; `write`: when written too |
| `board SWITCH [FLAGS [DRIVE [SPARE]]]` | the CPU board of a System 8000: c_switch and the low byte of c_flags of syscon (0), and the type of the disk drives (ioctl 'd'<<8; without it, or 0, ENOTTY); model and wbz of ZEUS. SPARE: c_spare1, on WEGA the clock module and the card of the second CPU (0); datem |
| `fail PROG CALL N [ERRNO]` | the Nth system call CALL (`fork`, `pipe`, `break` or a number) of the program PROG (the last component of its path) does nothing and gives ERRNO (default: EAGAIN, ENFILE, ENOMEM; for a number it must stand there); counted from the exec, a child counts on from its parent's number. Test: `tests/fail.c` |
| `memory FILE` | the memory of the machine: FILE in the format of a WEGA crash dump (see Memory) |
| `tape ctN\|mtN FILE [size=BYTES]` | ZEUS: the tape FILE (a SIMH `.tap`, relative to DIR) is in drive N of the cartridge (ct) or of the streaming tape (mt); an empty file: a blank tape, no write permission: write protected, no file: no tape. size: the bytes per track (ct has four), for a short tape (`drv_tape.c`) |
| `device NAME BACKEND [excl] [console]` | the device of NAME gets the backend: `image:FILE` (relative to DIR), `host:PATH`, `proc:CMD` (a model program: a byte stream on its stdin and stdout), `console`, `line:CMD` [modem] (a serial line with a peer, see Lines; `line:none`: nobody there); `excl`: one open at a time, `console`: only with the console |

The other files of DIR are the state of the run, made by the emulator: `devfs/` the guest's /dev, `mounts` (and
`mounts.N`) what the guest mounted, `owners` the owners of the files, `console` the console's settings, `kill.log` the
signals to processes of the description, `pids/` the process numbers, `disk.mdN` the partitions without a backend,
`kernel` and `ktab` the live process table, `alive` the processes of the run (each holds a shared lock on it and has
written its host pid there: the runner waits for the exclusive lock before it reads the result).

The memory image, the swap partition and the file `kernel` are made by `host/tools/mkmachine.py` from a description
of the kernel's tables (processes, inodes, files, texts, terminals, registers: its text).

## What the guest sees

### Files and directories

- Directory reads give WEGA's `struct direct` records (16 bytes); a directory's lseek positions count in them. Each read sees the
  directory as it is then, as the kernel does: a name that has gone has the i-node 0 at its place, a new one takes the first free place or
  one at the end (`fs.c` dirof; test `tests/dirs.c`). The i-node numbers are 16 bits (a hash of the host's); the root of a file
  system (`/`, the mount lines of the machine, what the guest has mounted) has 2, as on the disk.
- The super-user may link and unlink a directory (`dirlink.c`): the second name is a symbolic link of the host, the pairs are in
  `dirlinks` of the run directory; unlink of either name leaves the other, unlink of the last name of a directory with entries takes it out of
  reach (it goes to `orphan.N` of the run directory). The unlink of DIR/. and DIR/.. is taken as done. Without a run directory a link renames
  the directory, and the unlink of the old name that follows (mv) is taken as done.
- st_dev is the device of the file system the file lies on (the mounts of the machine, then the guest's; the longest
  mounted directory wins); /dev and the files outside ROOT are on the root device.
- mount and umount follow the kernel (ENOTBLK, ENXIO, EBUSY, EINVAL); the block device needs an `image:` backend with
  a WEGA file system, which is unpacked; read only: what is written there is lost at umount.

### System calls

The numbers of WEGA's `sysent.c`; the arguments in r0, r1, ... (a long or a segmented pointer in two registers), the
results in r4 (r5), on an error the carry set and the error number in r4. Carried out: exit, fork, read, write, open
(with the kernel's FCREAT, FTRUNC, FEXCL and the mode as third argument), close, wait, creat, link, unlink, exec,
exece, chdir, time, ftime, mknod, chmod, chown, break, ssgbrk, stat, fstat, fcntl, lseek, getpid (r5 the parent's number),
getuid, getgid, setuid, setgid, alarm, pause, utime, access, nice, sync, kill, dup, dup2, pipe, times, signal,
ioctl (the terminal's and the floppy's), umask, utssys (uname: P8000 WEGA 3.2 " 3.1 4/5"; ustat: a mounted device has 10000 free blocks and 4000 free i-nodes), mount, umount, lkdata,
unlk (`reclock.c`), ptrace, sptrace (Tracing), stime, setpgrp, profil, sprofil, sgstat, acct, chroot, mdmctl (`kcall.c`), lock (root only, no effect), ulimit (a value only, no write is checked: as both kernels, issue #637), getsw (syscon: the values of a P8000 with 1 MB). On ZEUS also 65 and 66 (sread, swrite: a read or write that tells another process by a pipe; volcopy). exec and exece take at most 5119 characters of arguments and environment, each string with its null byte (NCARGS, `sys1.c`; more: E2BIG); the first program of the run, started by the host, has no such limit. Another call prints `unimplemented system call N` and fails with EINVAL.

### Users

With `user UID GID` the guest is that user whatever the host user is; without it the guest has the host's ids and the
host decides. The model follows the kernel (`fio.c` access, owner, suser; `sys4.c`): a new name needs write permission
on its directory; mknod and the unlink or link of a directory only for the super-user; a set-user-id program makes its
owner the effective user. The owners: a file made by the guest belongs to its effective ids, chown changes them; a
file without an entry belongs to root below ROOT (outside the guest /tmp), to the user of the machine elsewhere. Not
modelled: the search permission of the directories along a path; exec permission (the host decides; a file
below ROOT that belongs to another user of the host, as the tree of ZEUS, by its mode: as the user of the model, else as its owner). The first program of the run is checked like one that is exec'd: "Permission denied", exit status 126.

### Signals

The kernel's model (`sig.c`, `sys4.c`, `machdep.c`): a handler runs on the guest's stack between two instructions and
returns by sc 0 (sysiret); it goes back to the default first (not for ILL, TRAP); a system call interrupted by a caught
signal ends with EINTR; WEGA's numbers are mapped to the host's (EMT: a real-time signal). fork: nothing pending in
the child; exec: caught signals back to the default, ignored ones stay. No core file (the kernel's `core()` is not
modelled); the host core limit is 1.

### Tracing

ptrace and sptrace (`trace.c`, test `tests/trace.c`): adb runs a program (:r), with breakpoints, single steps, signals, the registers and the memory
read and written. A traced process stops at every signal, at an exec, at a privileged instruction (halt, adb's breakpoint) and after a step. Of the
user block the registers, the floating point state, the ids, sizes and handlers are there, the rest is 0; its layout is that of the kernel of the root (WEGA, ZEUS 3.21; test `tests/ublock.c`). Not modelled: the core file, the
text that another process uses. halt outside of adb goes to the program's SIGILL handler; without one it ends the emulator as before.

### Processes

- The process numbers: without `pids` the host's pid cut to WEGA's range (1 .. 29999); with `pids` the first process
  of a step is 100 and a child's number is made of its parent's number and the count of its forks (the same in every
  run, whatever the host's timing). `pids/log` lists the forks and execs. With `pids` a process group made by setpgrp is known
  too (`pids/rGROUP.NUMBER`): kill of -GROUP, and of 0 in such a group, reaches its processes only. Test: `tests/pgrp.c`.
- A process of the host that is no guest (the parent of an orphan is the `systemd --user` of the session, the leader of the group
  the caller of the run) gets a number, but its `pids/gNUMBER` is empty: neither a kill of the guest nor a case that kills every
  `pids/g*` reaches it. Until 2026-12-23 the file held the host's pid: the case no-shell of init ended the session of the user. Test: `tests/hostpid.c`.
- kill of a number that no guest process has (a process of the description) is written to `kill.log` as "PID SIGNAL"
  and granted.
- The process table: the kernel's `_proc` in the memory of the machine holds the processes of the description and
  every guest process of the run (SRUN; SSLEEP while it waits; its command, arguments, ids, the console as its
  terminal, the clock as its start; its time the instructions done, 500000 a second). A process sees in the table the
  description, itself and its ancestors: the processes that run beside it (the other stages of a pipe) read as empty
  entries, since whether they are there when it looks depends on the host's timing.

### Order of a directory

The entries of a directory come in an order of their own, by a hash of the name (`dirscan`, fs.c): that of the host depends on its file system (ext4, tmpfs, APFS), and
the recorded results of the corpora hold what `find`, `tar` or `du` print in it. Not the alphabet: a program that has to sort is seen when it does not. What is
made while a program has the directory open takes a free place or one at the end, as in the kernel. /dev: the order of the table.

### Counters of the kernel

`_sysinfo` in the memory of the machine (timex): system calls, bytes read and written, logical reads and writes (the blocks of files; all in the
cache, no block I/O), names searched with an i-node and a directory block for each part (no more exact than that), user time (the instructions,
500000 a second). A process adds its own when it waits, ends or looks itself; the other counters stand still.

### Devices

- /dev is that of the system of the root: `devtab.wega`, on ZEUS `devtab.zeus` with the numbers and the switch of its kernel (md is 10, raw 4; the names root, usr, tmp, z, swap
  and their raw ones are links to md). WEGA's (`devtab.wega`: the names, modes, owners and numbers of the installation): the directory `devfs` of
  the run, listed in the order of the table. A special file is a host file of 32 bytes (`#z8k-emu special file c 006
  001`); mknod makes one anywhere, and every open of one goes through the kernel's switch by (type, major, minor).
- md (0): the partitions of WEGA's table (md0 13000, md1 3000 (swap), md2 7000, md3 4000, md4 60732 blocks; md5 ..
  md9 none); block and raw name are one partition; without a backend a sparse file of the run; zeros behind the end
  of an image; EIO for a block behind the end of the partition.
- fd (1): the image of the drive; ioctl SHOWFD gives the blocks of the format in the minor. An image without write permission
  is a write protected disk (it opens, a write ends with EIO: C3 of the 8-bit part); a disk put into the drive while the device
  is open (operator insert) is read and written from then on, at the same offset.
- ct (block 1, raw 1) and mt (block 9, raw 3) of ZEUS: the tapes (`drv_tape.c`, test `tests/tape.c`): the drivers `ct.c` and `mt.c` of the kernel on an image, with the four
  tracks, the devices that do not rewind, the file marks, the ioctls CTIO*, MTIO*; what the controller of the cartridge answers is taken from its firmware. The
  position is the state of the run (`tape.ct0`): the next process goes on where the last one stopped. The code of the driver (u_deverr) is in r5 of a call that
  failed (dump, restor and volcopy know the end of the tape by it). Not modelled: times, gaps, the buffer cache. What the streaming tape answers has no document: a guess.
- smd, zd of ZEUS: only with a backend, else ENXIO.
- ud (2): the 8-bit part of the P8000, a model program (`models/ud8.py`).
- mm (6): mem (physical addresses) and kmem (kernel addresses, segment << 24 | offset, through the kernel's MMU table
  by the rules of the U8010) read and write the memory of the machine byte by byte, ENXIO at the first byte that
  cannot be reached; null is always there.
- sy (7), sio (8): /dev/tty, the console and the lines with a peer (below); the other terminals give ENXIO.
- lp (9): the printer (`drv_lp.c`, test `tests/lp.c`): what is written goes to the end of its backend, as the driver sends it: pages, columns,
  indent (SHOWLPR, SETLPR: kept for the run), CR before NL, blanks for tabs, a form feed at the last close; rlp (minor 67) as it is. WEGA has no
  driver for a typesetter (/dev/cat of troffv7): a case makes one by `mknod /dev/cat c 9 67`. The majors without a driver (mt, cpu2, rd, usr1..6) give ENXIO.

### Network (ZEUS/WEGA 4.0)

`net.c`: the system calls 128 to 153 of the kernel with the network (`src/common/uts/net/netsys.c`) on the sockets of the host: socket, bind,
connect, accept, send, recv, select, the ioctl of 32 bits, wait3, and sigaction, sigprocmask, sigsuspend (`sig.c`: signals up to 26, a handler that
stays, the old mask on the stack). The programs of `src/common/cmd/net` run with it on the machine at hand (inetd, telnetd, ftpd, telnet, ftp); a raw
socket (ping) needs the rights for it on the host, the interfaces and routes (ifconfig, route, netstat) are not there: EADDRNOTAVAIL. It tests the
programs and the library, not the stack of the kernel.

`Z8K_NET=1` turns on what else belongs to it from the start (else the first of these calls does): /dev/ptyp0 to ptypf and /dev/ttyp0 to ttypf are a
pseudo terminal of the host, the terminal calls (TIOCGETP ..., TCGETA ...) act on a terminal of the host, setpgrp makes a session, and /dev is
the directory `dev` of Z8K_OVERLAY when it is there (with an empty file for each terminal, for ttyname).

### Console

With `console` fds 0, 1, 2 are /dev/console: `isatty`, `ttyname` and the terminal ioctls (TIOCGETP, SETP, SETN,
TIOCGETC, SETC, TCGETA, TCSETA, TCSETAW, ...) work and keep their settings (default B9600, erase #, kill @, ECHO,
CRMOD); the bytes are the step's stdin and output: the settings do not act on them. A descriptor
0, 1, 2 that the guest closes or replaces is no console any more; a dup of it is.

With `console tty` the console is the terminal of the kernel's driver (`tty.c`, from `src/wega/uts/dev/tty.c` and `tt0.c`): lines with
erase (^H), kill (^X), `\` and ^D, echo, RAW and CBREAK with VMIN and VTIME, the interrupt (DEL) and quit characters as signals to the
process group, the output modes (CR NL, blanks for tabs); the V7 and the termio calls set the same modes. stdout and stderr are one
screen. The state is the file `tty` of the run directory. It differs from the kernel where a case would otherwise depend on the time:
a character is taken when a program reads (its echo stands there), one at a time without ICANON; an interrupt or quit character
typed is a signal when a program reads, or while one sleeps or waits for a child (`tty_watch`; not while all of them compute, and not
from an input that is a file); the end of the typed text is the end of the file. Test: `tests/tty.c`.

In every mode the terminal is kept when the program closes its fd 0, and a copy of fd 0 can be written (csh, getty).

### Lines

`device ttyN line:CMD [modem]` (tty0, tty2 .. tty7): a serial line with the line discipline of the console (`tty.c`), its modes in the file
`tty.N` of the run directory, and a host program at its other end (`line.c`; test `tests/line.c`).

- CMD is started by the first open and reads what the guest sends; the last close is the end of its input, the speed 0 a SIGHUP. The next
  open starts it again, when the one before has ended. The runner waits for it as for a process of the guest.
- Without `modem` the line is CLOCAL, as on WEGA: nobody looks at the carrier; when the peer has ended a read waits for ever (an alarm ends it).
  With it (or after mdmctl, ttyconfig -m) the peer is the carrier: an open without FNDELAY waits for it, its end is SIGHUP to the process
  group of the line, reads give 0 and writes write nothing.
- The leader of a process group without a controlling terminal gets the line it opens: /dev/tty is it, the interrupt character typed there goes
  to the group, and so does SIGHUP when the leader exits.
- A break (TCSBRK) is the character 0 for the peer. A program that flushes its input does not lose what the peer has sent (it could have come
  later), and every last close hangs up, also without HUPCL: both so that a case gives the same in every run.

`models/line.py` is the peer of the corpora (`machine: line` of a case, its text has the commands): a script of expect and send, or `system`:
the line is the terminal of a second WEGA, e.g. of the uucico that uucico calls.

### Memory

The memory of the machine (`memory FILE`) is a WEGA crash dump: the kernel's MMU table in the first 1024 bytes (the
segment descriptors at 256; the first 40 bytes the registers of a dump), the physical memory from byte 1024. /dev/mem
and /dev/kmem read and write it; a copy of it is the crash dump that `ps -k`, `pstat` and `adb -k` read.

### Floating point

The P8000 has no EPU (Z8070): an EPU instruction traps, and the kernel's floating point emulator `src/wega/uts/conf/fpe.s`
runs, here as a C port (`fpe_gen.c`, made by `fpe2c.py`). Results are those of `fpe.s`, not of IEEE hardware: add,
sub, div and sqrt are correctly rounded to 64 bits; fmul's last bit can be off (when the product of the mantissas is
below 2, about 1 in 5 products; after rounding to double about 1 in 20000). Defaults: round to nearest, projective
infinity, no traps. A trap enabled exception goes to the program's SIGFPE handler, else it stops the emulator.

## Limits of the segments

As the MMU and the kernel have them (`limit.c`, test `tests/limits.c`), in steps of 256 bytes: the data up to the break, the stack from the top down (5
steps besides the arguments, it grows when the stack pointer comes to its lowest step), the text of separate I and D; segmented every segment of the
program, of mkseg and ssgbrk with its size, other segments none, the text of separate I and D read only. An access outside: a write changes nothing, a
read gives ones, the instruction is taken back and the process gets SIGSEGV (without a handler it ends, no core file); with a handler the instruction
runs again behind it, which is how `/bin/sh` gets its memory. A system call with such an address ends with EFAULT. SIGSEGV ignored: the instruction runs
again and again, as on the machine. Not modelled: the limit of all the memory of a process (umemory), the traps of the MMU for other reasons.

A floppy drive with a format in its minor number has the blocks of the format, a request behind them ends with EIO (`drv_fd.c`).

## Examples

    R=/path/to/wega-root
    EMU=./z8k-emu
    $EMU -r $R /bin/ar t /lib/libc.a           # list an archive
    $EMU -r $R /bin/cc -O -c foo.c             # compile (Z8002, non-segmented); the output lands here
    $EMU -r $R /bin/scc -O -c foo.c            # Z8001, segmented
    $EMU -r $R /bin/cc -O -o foo foo.c         # compile and link
    $EMU -r $R ./foo                           # run the result
    $EMU -t -r $R ./foo 2>trace.txt            # trace it

A machine of one's own:

    mkdir -p m/pids                                 # pids: the directory of the numbers
    printf 'user 0 0\ntime 600000000\nconsole\npids\n' > m/machine
    python3 ../tools/mkmachine.py /dev/null m $R    # its memory: the kernel's data of /wega
    echo "memory $PWD/m/mem.img" >> m/machine
    Z8K_MACHINE=$PWD/m $EMU -r $R /bin/ps -ef      # ps sees itself

## Tests

    tests/run.sh EMU ROOT [ZEUS_ROOT]   # (TESTS="NAME ...": only these) the emulator's own tests (tests/*.c with cc and scc, against tests/*.out); in checkall
    selftest.sh WEGA_ROOT UTS_DIR KERNEL_OBJ_DIR   # kernel objects rebuilt with the original compilers, compared

## Calls of the kernel kept in kcall.c

stime (the clock of the machine moves: `time SECONDS` stays fixed at the new value, the host's clock gets an offset), setpgrp
and getpgrp (the number of the model; `signal:` of the runner reaches the process as before), profil and sprofil (a tick every
8333 instructions: 60 a second at 500000 instructions, a guess), sgstat, acct (a record of 32 bytes for each process that ends
with exit; the times and the memory are 0, as they differ between a program and its rebuild; none for a process ended by a
signal), chroot (a directory of the guest's tree or one of the case), mdmctl (the board of major 8). The clock, the accounting file and the
modem mask are kept in the run directory (`clock`, `acct`, `modem`): the later steps of a case see them. Test: `tests/kcall.c`.

## Record locks

lkdata and unlk lock regions of a file between the processes of a run (`reclock.c`, kept by the host on the files themselves); as in the
kernel a read waits for a region another process holds exclusively, a write and creat for any lock, and the locks go with the process, with
unlk and with its last close of the file. Not modelled: EDEADLOCK (two processes that wait for each other do so for ever) and the size of
the lock table. Test: `tests/lock.c`. With `pids` a number of a process that an earlier step has left running (a daemon) is known to
the later steps: kill reaches it, no new process gets it.

## z8k-emu-native

`make z8k-emu-native`: the same emulator with `-DTXTBSY` (`txtbsy.c`): a program with shared text cannot be opened for writing, created anew or removed
while it runs (ETXTBSY), as in the kernel. For `host/tools/nativebuild.sh`. A binary of its own, so that `z8k-emu` keeps its bytes: they are in the keys of
the corpora.
And a name in a path is cut to 14 characters, without an error, as the kernel does (DIRSIZ): two longer names can be one file.

## Limitations

- `console` and `console keep` do not act on their settings (`console tty` does).
- No core file; zombies of guest processes are not in the process table; the entry
  of a process killed by a signal stays (hidden from the others).
- Mounted file systems are read only; ".." above a mounted directory is not modelled.
- Some flags that nothing evaluates are approximate (V after shifts and rotates, C and V after div, DA and H except
  after a byte add or subtract).
- Whether `fpe.s` of the tree is the code of the shipped kernel is not checked.
