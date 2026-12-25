# 400 ZEUS/WEGA 4.0: the network of 2.11BSD (sockets, TCP/IP, SLIP, pseudo terminals, telnet, ftp)

## Status

active on the branch `zeus40` (worktree of its own, GIT-2), concept phase. Planned 2026-12-25 (owner). On `zeus321` the plan goes on by itself (262, 275, 280, 300, 310); it is not worked on here.

## Goal

ZEUS/WEGA 4.0 is 3.3 plus network support: the TCP/IP stack of 2.11BSD in the kernel, pseudo terminals, `select`, and the programs for it (telnet, ftp and their servers first).
The only interface at first is SLIP on a serial line.

This increment is the concept only. The work itself gets increments of its own (410, 420, ...), cut at its end.

## Done when

- Every step below is answered in this file, each fact measured or with its source (GEN-4), and the owner has decided the open questions.
- The increments of the implementation are planned in `README.md`, each with a test that shows it works.

## Read first

- `250-zeus-kernel.md` (the kernel of ZEUS); `262-one-kernel.md`, "The differences" (ZEUS and WEGA).
- `src/zeus/uts/sys`, `dev`, `conf`; for the MMU and segmented addressing `tmp/cpu_docs`.
- 2.11BSD: `$UNIX_ARCHIVE/2.11BSD/sys` (`sys/uipc_*.c`, `sys/sys_net.c`, `sys/sys_generic.c`, `sys/tty_pty.c`, `net`, `netinet`, `h`); the programs in `$UNIX_ARCHIVE/2.11BSD/src`
  (`ucb/telnet.c`, `ucb/ftp`, `ucb/netstat`, `libexec/telnetd`, `libexec/ftpd`, `usr.sbin/inetd`, `sbin/ifconfig`, `sbin/route`, `sbin/slattach`, `bin/ping`).

## Known

Measured 2026-12-25:

- `/zeus` of 3.21: text 103934, data 16640, bss 129536 bytes (250110). `/wega` of 3.1: 75776, 8998, 84184 (168958). Both are linked segmented; the text of ZEUS is larger than one segment (64 KiB).
- Lines of 2.11BSD (with comments): `netinet` 8756, `net` 2480 (`if_sl.c` 561), `sys/uipc_*.c` 3615, `tty_pty.c` 570. Not all of it is needed.
- `struct file` of ZEUS knows only an inode (`f_inode`), no type.
- No `select` was found in `src/zeus/uts/sys` and `dev` (grep).
- Free entries (`nosys`) in the system call table of ZEUS: 63 and 68 to 79, 13 in all.
- An external name counts with 7 characters (KNOWLEDGE.md). A rough search over the functions of the network code finds 10 groups that clash: ifa_ifw, in_pcbd, sbappen, soconne, soiscon, soisdis, tcp_ctl, tcp_usr, unp_con, unp_dis.
  The full list, with variables and the names of our kernel, is still to be made.
- The shipped `scc` of ZEUS compiles two structures with a member of the same name at different offsets (a compile without an error, the code not looked at).

Read from the source, not tried:

- `dtom()` of `h/mbuf.h` rounds an address down to 128 bytes through an `int`. With segmented addresses that loses the segment: it must be written anew, which is easy when all mbufs lie in one segment.
- `struct ipovly` lays two pointers over the head of a packet, with a pad for the 16 bit pointers of the PDP-11. Our pointers have 32 bits, as on the VAX, where the pad is not used.
- `int` has 16 bits as on the PDP-11; the Z8000 is big-endian, which is the byte order of the network.

Expected, to be proved in the concept:

- The network of 2.11BSD runs in supervisor mode of the PDP-11, apart from the kernel, as the kernel has no address space left. Our kernel is segmented: the code can be called directly, that layer should mostly go.
- The network needs segments of its own (owner 2026-12-25): guessed one or two for the text, one for the mbufs.

## Steps

1. [ ] **Segments and memory.** Which segment numbers the kernel uses and which are free (link options, `mkseg.c`, `mch.s`, the MMU), on ZEUS and on the P8000; the physical memory of both machines, and what is left for processes with
   the network in. From it a plan: segments for text, data and mbufs, their sizes. It comes first: it decides how much of the stack fits.
2. [ ] **The size of the code.** Compile a few large files of 2.11BSD (`tcp_input.c`, `ip_input.c`, `uipc_socket.c`) with the shipped `scc` as a trial, not committed: the real size, and what the compiler does not take.
3. [ ] **What is taken.** File by file: taken, changed, left out. Proposal: without UNIX domain sockets, `netns`, `netimp`, ARP and Ethernet; raw sockets stay for ping.
4. [ ] **The system calls.** An entry of the table per call, or one entry for all with a number (the free entries are few); the numbers must not clash with 280 and 310. The library: in libc or a `libnet` of its own.
5. [ ] **Files that are no inodes.** How read, write, close, ioctl, fstat, dup and fork reach a socket through `struct file`; every place that uses `f_inode`. What programs that read the table (crash, pstat, fuser) see.
6. [ ] **select.** For terminals, ptys, pipes and sockets; the time limit; the collision of two waiting processes. It touches the most existing code.
7. [ ] **Pseudo terminals.** `tty_pty.c` on the tty driver of ZEUS (`dev/tty.c`, `clist.s`); the names in `/dev`, the major number, login, utmp.
8. [ ] **Interrupts and time.** What replaces `splnet`, `splimp` and the software interrupt of the PDP-11; the slow and fast timers of the protocols on `timeout`.
9. [ ] **SLIP.** Where it hooks into the tty driver (ZEUS has no line disciplines as BSD does: to be checked); which serial line; the speed it reaches.
10. [ ] **How it is tested.** The loopback first; then SLIP in MAME (`-rs232 null_modem -bitb`) against the Linux host. What the emulator `z8k-emu` needs for sockets, so that telnet and ftp get a corpus.
11. [ ] **Where it stands in the tree.** Proposal: new files in a directory of their own beside `sys`; the hooks in existing files small and under `#ifdef INET`.
12. [ ] **The increments of the implementation.** Proposal for the order: pty and select; mbufs and sockets with the loopback; IP, ICMP, UDP, TCP; SLIP; the programs.

## Decisions

- 2026-12-25 (owner): the port is prepared on a branch and in a worktree of its own, beside the work on 3.21; the branch is `zeus40`. Only SLIP at first. A detailed concept comes before any code.

Proposed by Claude, for the owner to confirm:

- First ZEUS only (`src/zeus/uts`), WEGA after 262 has come in by a merge: 262 joins the `sys` of both kernels, large changes there would clash.
- Without `INET` the kernel stays byte-identical with ZEUS 3.21 as long as 3.21 is the base: the proof that the hooks break nothing.

## Not part of it

- Ethernet, NFS, the r-commands, mail over TCP, a name server.
- Everything of 3.21 and 3.3 (`zeus321`): the bugs, the shipped compilers, one `sys`.

## Log

- 2026-12-25: planned; the branch and the worktree made (8dcc31e68).
