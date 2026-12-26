# 400 ZEUS/WEGA 4.0: the network of 2.11BSD (sockets, TCP/IP, SLIP, pseudo terminals, telnet, ftp)

## Status

active on the branch `zeus40` (worktree of its own, GIT-2), concept phase, steps 1 to 9 done; step 10, the concept document, is being written part by part (parts 1 to 5, 8 and 6.1 to 6.7 accepted; paused 2026-12-26). Beside the concept everything is written: the kernels of ZEUS and WEGA with the network, `sysgen`, library, programs, start-up ("The first kernel", "The first system"). TCP/IP and the programs have run under the emulator, each for itself; no kernel has booted. Planned 2026-12-25 (owner). On `zeus321` the plan goes on by itself (262, 275, 280, 300, 310); it is not worked on here.

## Goal

ZEUS/WEGA 4.0 is 3.3 plus network support: the TCP/IP stack of 2.11BSD in the kernel, pseudo terminals, `select`, and the programs for it (telnet, ftp and their servers first). The machine is a server too: `inetd` runs on it and starts `telnetd` and `ftpd`.
The sources stay as near to 2.11BSD as possible, so that later changes there can be taken over.
The first interface is SLIP on a serial line. Later comes Ethernet, on an NE2000 compatible card of the owner's own: ARP and the Ethernet layer are in the concept and in the stack from the beginning.

This increment is the concept only. The work itself gets increments of its own (410, 420, ...), cut at its end.

## Done when

- Every step below is answered in this file, each fact measured or with its source (GEN-4), and the owner has decided the open questions.
- The increments of the implementation are planned in `README.md`, each with a test that shows it works.

## Read first

- `250-zeus-kernel.md` (the kernel of ZEUS); `262-one-kernel.md`, "The differences" (ZEUS and WEGA).
- `src/zeus/uts/sys`, `dev`, `conf`; for the MMU and segmented addressing `tmp/cpu_docs`.
- 2.11BSD at patch level 500 ("The state of 2.11BSD" below): `~/git/2.11BSD-PL500/root/usr/src/sys` (`sys/uipc_*.c`, `sys/sys_net.c`, `sys/sys_generic.c`, `sys/tty_pty.c`, `net`, `netinet`, `h`); the programs in `~/git/2.11BSD-PL500/root/usr/src`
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

1. [x] **Segments and memory.** Done 2026-12-25: "Segments and memory" below. 1 MB is enough.
2. [x] **The size of the code.** Done 2026-12-26: "The size of the code" below. About 65000 bytes of text with ARP and Ethernet; it compiles with the shipped `scc`.
3. [x] **What is taken.** Done 2026-12-26: "What is taken" and "Near to 2.11BSD" below.
4. [x] **The system calls.** Done 2026-12-26: "The system calls" below.
5. [x] **Files that are no inodes.** Done 2026-12-26: "Files that are no inodes" below.
6. [x] **select.** Done 2026-12-26: "select" below.
7. [x] **Pseudo terminals.** Done 2026-12-26: "Pseudo terminals" below.
8. [x] **Interrupts and time.** Done 2026-12-26: "Interrupts, time and the kernel stack" below.
9. [x] **The interfaces.** Done 2026-12-26: "SLIP" and "Ethernet" below.
10. [ ] **The concept document** (owner 2026-12-26). `concepts/network.md`, in a new directory at the top of the repository: for people and AI, in full, how the network part of the BSD kernel is joined to ours and why. In English, with
   pictures as SVG, drawn by `concepts/network/figures.py` (owner: no free boxes, no Mermaid). Overview and building blocks: block diagrams in the style of SysML, as in the WDC description of the S8000; sequences, structures and the states of
   TCP: sequence, class and state diagrams of UML. Structure (owner): 1 introduction, 2 black box, 3 BSD and ours side by side, 4 grey box, 5 sequences, 6 white box, 7 decisions, 8 performance, 9 test, tree and implementation (from steps 11 to 13).
   Written part by part, part 3 first; the owner reviews each part before the next one. Part 3 accepted 2026-12-26. The state of each part stands in the table at its head. Each increment of the implementation then keeps it true.
   This file stays the record of measurements and decisions.
11. [ ] **How it is tested.** Written: `concepts/network.md` 9.4 (review open). The loopback first; then SLIP in MAME (`-rs232 null_modem -bitb`) against the Linux host. What the emulator `z8k-emu` needs for sockets, so that telnet and ftp get a corpus.
12. [ ] **Where it stands in the tree.** Written: `concepts/network.md` 9.1 to 9.3 (review open). Proposal: the files of 2.11BSD in one directory with the paths they have there (`net`, `netinet`, `sys`, `h`), what we write for the machine beside it; the hooks in existing files small and under `#ifdef INET`.
13. [ ] **The increments of the implementation.** Nearly all is built already; what is left stands in `concepts/network.md` 9.5, to be cut into increments with the owner. Proposal for the order: pty and select; mbufs and sockets with the loopback; IP, ICMP, UDP, TCP; SLIP; the programs; Ethernet with the card.

## Segments and memory

Step 1, 2026-12-25. A click is 256 bytes.

**Segments of the kernel of ZEUS.** In system mode the code MMU serves everything (segmented operating system: `s8k_cpu.cpp` of MAME, `select_data_mmu`), so the kernel has 64 segments, 0 to 3F, and
those of the user (data and stack MMU) take none away.

| Segment | Use | Source |
|---|---|---|
| 0, 2 | text: 65534 and 38400 bytes | segment table of `/zeus` 3.21 |
| 1 | data: 16640 | the same |
| 3, 4 | bss: 65024 (`buffer1`) and 64512 | the same |
| 20 to 2F | memory of the ICPs, two each, at physical 700000 and up; loaded when an ICP is opened | `icp.c` |
| 3B | window to the memory of the user | `mch.s`, `mapustk`, `fubyte` ... |
| 3C, 3D | windows to physical memory (`copyseg`, `clearseg`, `fpbyte`) | `mch.s`, `main.c` |
| 3E | `_u` at F400 and the kernel stack (`-Ms62`) | `mch.s`, `sysgen.c` |
| 3F | code of a nonsegmented process | `ureg.c` |

Free: 5 to 1F and 30 to 3A. The kernel of WEGA 3.1 has 0 to 3 and 3E in its segment table, its drivers 35 to 39 (`cpu2.c`, `rd.c`, `mt.c`, `fd.c`) and 3A (`DISKSEG`): there 5 to 1F are free too.
The boot program loads every segment of the table one after the other (`boot.c`, `loadit`), text into the code MMU, data and bss into the code and the data MMU; it uses 3E and 3F itself. It needs no change (read, not
tried); its only limit is the last 64 KB of the memory, where it stands itself.

**The linker.** Tried with the original `/bin/sld` and the modules of `usr/sys`: a kernel with a module `net.o` linked by
`-Mt16 + net.o + -Md18 + net.o + -Mb19 + net.o +` before the other modules has its text in 10, its data in 12, its bss in 13; the rest stays as it was; calls and data go both ways by name.
One limit: `-Mb` places only `static` arrays; a global one without a value (a common) goes behind the bss of the kernel with all the others. So the mbufs must be `static` (or have a value), reached by a pointer.
`sysgen` has to give these options.

**Memory.** ZEUS counts it at the start, click by click, from the end of the kernel (`main.c`).

| 1 MB = 1048576 bytes | bytes |
|---|---|
| kernel 3.21 in full clicks (977) and `_u` with the stack of process 0 (12) | 253184 |
| left for processes today | 795392 |
| the network at most: text 2 x 64 KB, data and bss 32 KB, mbufs 64 KB | 229376 |
| left for processes then | 566016 |
| the network as step 2 expects it: text 68 KB, data and bss 6 KB, mbufs 36 KB | 112640 |
| left for processes then | 682752 |

One process may have 512 clicks = 131072 bytes (`MAXMEM`), so four of the largest still fit without swapping. The upper limit is assumed. With 4 MB nothing is tight; with 512 KB only
about 41 KB would be left: a kernel with the network needs 1 MB.
WEGA on the P8000 with 1 MB: about 877000 bytes left today (from the 4022784 with 4 MB, `mame/LOG.md` of P8000), more than ZEUS.

**The plan.**

| Segment | Content | Size |
|---|---|---|
| 10, 11 | text of the network | 64302 bytes measured with ARP and Ethernet, a few KB to come: 10 is full, a small rest in 11, where the Ethernet driver has room too |
| 12 | data and bss of the network | about 4 KB (step 2), without tables still to come |
| 13 | mbufs and clusters, nothing else, so `dtom()` keeps the segment and rounds the offset | 2.11BSD: 170 mbufs of 128 bytes and 12 clusters of 1 KB, about 34 KB; a constant of `sysparm.h`, at most 64 KB |

5 to F stay for the growth of the kernel, 14 to 1F for the network.

**Found on the way: the kernel stack is small.** `struct user` has 1500 bytes (compiled with the `scc` of ZEUS), `USIZE` 12 clicks: about 1570 bytes are left for the stack of a process, and an interrupt runs on
the same one (`event.s`, 32 bytes for the registers alone). A way from `write` through the socket, TCP and IP down to SLIP with an interrupt on top may not fit. Step 2 measured the frames (below): it fits, but only just. Step 8 decided:
`USIZE` 14 and the input in a process of its own.

## The size of the code

Step 2, 2026-12-26. 27 files of 2.11BSD (`net`, `netinet`, `sys/uipc_*.c`, `sys_socket.c`; without `uipc_usrreq.c`, `tcp_debug.c`) compiled with the `scc -O` of ZEUS 3.21, on a copy with changed
headers, nothing committed. Compiled only, not linked and not run. The sizes are those of patch level 500; at 431, measured first, it was 64914 and 2582 bytes.

| Part | text | data |
|---|---|---|
| sockets (`sys/uipc_*`, `sys_socket.c`) | 19448 | 442 |
| TCP | 14392 | 360 |
| IP, ICMP, `in*.c`, raw IP | 16370 | 866 |
| UDP | 2268 | 126 |
| `net` without SLIP | 5900 | 210 |
| SLIP | 3178 | 60 |
| ARP and Ethernet (`if_ether.c`, and what `NETHER` adds to `if.c`) | 2746 | 140 |
| all | 64302 | 2204 |

Beside it (at 431, about the same now) 1715 bytes of global variables without a value (without those of ARP) and 186 of bss, and 35772 bytes for the mbufs and clusters of 2.11BSD. Still missing: `in_cksum` (assembler on the PDP-11, to be written for the Z8000), the calls
between network and kernel (`sys_net.c`), `select`.

**What the tools do not take as it is:**

- `/lib/cpp` stops ("too much defining", "no space"): its table of names and values has 16000 bytes (`SBSIZE`), the macros of a file need 8.8 to 21 KB. For the trial the cpp of Linux was used. Remedy: headers of our
  own without what belongs to the PDP-11 (`net_mac.h`, `machparam.h`, `errno.h` and `signal.h` alone have 4.8 KB); that this is enough is expected, not tried. The other way, a larger `cpp`, was tried and
  works: "Near to 2.11BSD".
- `uipc_syscalls.c`: "dimension table overflow" in the compiler (`DIMTABSZ` 950); cut into two files it compiles.
- `splx` as a store to a fixed address: "mapn: tag 2 not found" (issue #705). We need a function `splx` anyway.

**What must be changed for segmented addresses:**

- `mbuf.h`: `dtom`, `mtod`, `mtocl`, `cltom`, `MTOCL`, `MCLGET` go through an `int`. Rewritten over `long` and `caddr_t` they compile.
- `struct mbuf` would have 132 bytes instead of 128, as its pointers are longer, and `dtom` would fail. With `MMINOFF` 10 and `MTAIL` 4 it has 128 again and 114 bytes of data (118 there). All control blocks still
  fit into one: `tcpcb` 106 (the largest), `socket` 86, `rawcb` 78, `in_ifaddr` 66, `inpcb` 56, `rtentry` 46.
- More casts of pointers to `int`: `uipc_mbuf.c` (3 places), `tcp_subr.c`, `if_sl.c`, and pointers handed over as `int` in `tcp_usrreq.c`, `udp_usrreq.c`, `raw_usrreq.c` (there also values handed over as
  pointers).
- `ih_pad` and its uses go: `struct ipovly` has 20 bytes as `struct ip`, as expected.
- `ENDIAN BIG` gives the right order of the bit fields (`ip_v` is the high half of the byte, looked at in the code) and makes `ntohs` and the others empty.
- `SB_MAX` must be 8192, as for the PDP-11: 64 KB do not fit into an `int`.

**Names.** The kernel is linked with `-Ns`, 8 characters with the underscore. 12 groups clash, more than the rough search found: in_pcbd, sbappen, getsock, ifa_ifw, soisdis, soiscon, soconne, tcp_ctl, tcp_usr, tcp_ini,
tcp_out, ipforwa. With `mfree` (a list of the mbufs there, a function here) one clashes with our kernel, and `time` is a `struct timeval` there, a `long` here. Remedy: `#define` with short names in one header.

**The kernel stack** has about 1570 bytes. The frames of the network are small: `slstart` 158, `tcp_input` 80, `ip_output` 76, `sosend` 62. Added up along the calls (by script over the code of network and kernel;
calls through tables only where entered by hand, so the drivers of the disks are missing):

| Way | bytes |
|---|---|
| deepest system call today (`open`, with the entry) | about 400 |
| the network's input as an interrupt on top (`ipintr` down to `slstart`) | about 630 |
| an interrupt of the terminals on top | about 200 |
| one more device | about 150 |
| together | about 1390 |

It fits by estimate, with less than 200 bytes to spare. (Too low: the input on top of a sending call was not counted. Step 8 has the right sum.) 2.11BSD gave the network a stack of its own of 1024 bytes and the kernel 2048 (`machparam.h`).

## The state of 2.11BSD

2026-12-26. The base is **patch level 500** (November 2026, "35th Anniversary Edition"), not the state in the unix-history-archive: that one is 431 (its last changes are of April 21, 2000, the date of the VERSION file of 431).
Source: the installation tape `PL500.tap.bz2` of http://ftp.2bsd.com/2.11BSD/ (sha256 `198e8ca3d1e76ee17ea28b63040488ce9bec3c9157233ffc6272eae7fd19eaf9`), kept in `~/git/2.11BSD-PL500`: the tape, `root/` (its three
tar files unpacked), `patches/` (430 to 500, each with its description).

**ANSI C.** Since patch 460 (2020) `cpp` and `cc` of 2.11BSD know ANSI C, and general headers (`stdio.h`, `unistd.h`, `signal.h`) have prototypes. The network code and its programs stay K&R. In the 29 units compiled here two places
need a change under `#ifdef Z8000`: `arptab_look()` in `if_ether.c` has an ANSI head, and the macro in `uipc_domain.c` joins names with `##` instead of `/**/`. The headers with prototypes belong to the library of BSD and are not taken.

**Tried:** all 29 units compile with the `scc -O` of ZEUS and the larger `cpp`. Our changes made for 431 fit without exception.

**What it brings:**

- TCP drops a connection that hangs in `FIN_WAIT_2` after 30 seconds (`tcp_fw2timeout`); before, such sockets could use up the network memory (patch 500, item 71). Important for a server with 1 MB.
- `if_ether.c` without the trailers (patch 498): 492 bytes of text less.
- `ftpd`: the year in `MDTM` is right from 2000 on, no more format strings from outside in `setproctitle`. `ftp`: `PASV`. `telnetd`, `telnet`: the size of the window, many repairs.
- Later patches of 2.11BSD fit directly.

**What it changes for us:**

- `telnetd` is linked with `gettytab.c`, `subr.c` and `init.c` of `libexec/getty` (790 lines): they are taken as they are, for `telnetd` only; our `getty` stays. ZEUS has no `/etc/gettytab` and needs none: without it the values built in apply.
- `telnetd` sets the size of the window (`TIOCSWINSZ`): for step 7.
- `signal.h` is no longer in `sys/h` but in `include`.
- Handlers of signals are `void`, not `int`: for the header of step 4.

## What is taken

Step 3, 2026-12-26. Sizes: text with `scc -O`.

| Files of `2.11BSD/sys` | What becomes of them |
|---|---|
| `net/`: `if.c`, `route.c`, `raw_cb.c`, `raw_usrreq.c`, `af.c`, `if_loop.c`, `if_sl.c` | taken; `if_sl.c` changed where it meets the tty driver (step 9) |
| `netinet/`: `in.c`, `in_pcb.c`, `in_proto.c`, `ip_input.c`, `ip_output.c`, `ip_icmp.c`, `raw_ip.c`, `tcp_input.c`, `tcp_output.c`, `tcp_subr.c`, `tcp_timer.c`, `tcp_usrreq.c`, `udp_usrreq.c`, `if_ether.c` | taken |
| `netinet/tcp_debug.c` | taken, empty without `TCPDEBUG` |
| `sys/`: `uipc_socket.c`, `uipc_socket2.c`, `uipc_domain.c`, `uipc_syscalls.c`, `sys_socket.c` | taken |
| `sys/uipc_mbuf.c`, `h/mbuf.h` | taken, changed for segmented addresses |
| `sys/sys_net.c`, `pdp/net_mac.h` | written anew: on the PDP-11 the way between two address spaces, here direct calls. The names of the macros (`WAKEUP`, `SLEEP`, `FPFETCH` ...) stay, so the files that use them do not change |
| `pdp/machparam.h`, `pdp/in_cksum.c`, `pdp/net_*.s` | written anew for the Z8000, as far as needed (`in_cksum`, `splnet`, `splimp`) |
| `sys/sys_generic.c` (`select`), `sys/tty_pty.c`, `sys/kern_sig2.c` | the pattern; they meet our kernel, steps 4, 6, 7 |
| `sys/uipc_usrreq.c`, `uipc_proto.c` | not now (UNIX domain; owner) |
| `netns`, `netimp`, `pdpif` | not taken |

Programs: `inetd`, `telnetd`, `ftpd`, `telnet`, `ftp`, `ping`, `ifconfig`, `route`, `netstat`, `slattach`, `arp`; of the library `lib/libc/net` (without the name server) and `inet`; for `telnetd` three files of `libexec/getty` ("The state of 2.11BSD").

**What the servers change.** Nothing in the stack: `listen`, `accept` and the server side of TCP are in the files above. But:

- `select` is needed from the start (`inetd`, `telnetd`), and `FD_SETSIZE` must be larger than the 32 of BSD: a process has 40 files here (`NOFILE`).
- `inetd` lives on the signals of BSD: they come into the kernel (step 4).
- No `syslogd` and no log files: the disks are small, and slow on the P8000. The programs call `syslog()` all the same (`inetd` 24 times, nearly all errors; `ftpd` 18, `telnetd` 5), so the library gets a small one of our own:
  errors (`LOG_ERR` and worse) go to the console, everything else is dropped; nothing is written to a file. The sources of the programs do not change. `wtmp`, as for every login, is only written when the file is there.
- Every waiting service costs three mbufs (socket, `inpcb`, `tcpcb`; UDP two), each connection the same and its data. The 170 mbufs of BSD may be too few for several users: the number becomes a constant of `sysparm.h`,
  measured with servers running.
- `inetd` keeps this small: one waiting process for all services.

## Near to 2.11BSD

Measured 2026-12-26 on the 27 files compiled (12077 lines of C, without `uipc_usrreq.c`): they need about 20 changed lines (at patch level 500 a few more, for the two ANSI places): 5 for `ih_pad`, about 12 casts between pointer and `int`, 4 to
compile `uipc_syscalls.c` in two halves. That is what the compiler shows and what was read; the run will ask for more. All else sits in headers, in `mbuf.h` 16 lines.

So the rules, as a proposal:

1. First commit: the files of 2.11BSD as they are, without any change, with their paths; the commit names the patch level (500). Then our changes, in commits of their own. `git diff` against the first commit shows at any time what is ours; a
   later change of BSD goes in as a patch or by a merge of three versions.
2. A BSD file is changed only where it does not work otherwise, under `#ifdef Z8000`; no reformatting, no other names.
3. What fits our kernel to the network stands in files of our own: the macros of `net_mac.h`, and one header of `#define`s for the names that clash in 7 characters.
4. A later patch of 2.11BSD goes in as a commit of its own that names its number.
5. The programs the same way; what they miss goes into the library rather than into the program.

**A larger `cpp`, for now of our own.** With the headers of BSD as they are, only 4 of 29 files pass the `cpp` of ZEUS (`SBSIZE` 16000). With `SBSIZE` 28000 all 29 pass and give the same objects as with the cpp of Linux
(tried; the first 24000 were too few). It then has 53958 bytes in all, below its limit of 64 KB. Headers cut down by us would be a change to every BSD header and to every later version of it.
The tools themselves are not touched now, as `zeus321` works on them at the same time (owner). So the Makefile of the network builds a `cpp` for itself out of `src/common/cmd/cc/cpp`, with the size changed by `sed`, and runs it
before `scc` (tried in this way by hand); `uipc_syscalls.c` is compiled in two halves. When 3.3 is merged, both go into the tools (`SBSIZE`; `DIMTABSZ`) and the help goes.

## The system calls

Step 4, 2026-12-26. Read in the sources, nothing tried.

**What is there.** The instruction `sc #n` has 8 bits for the number. `MAXSCID` is 67: the free entries 68 to 79 are not even reached. For each call `scfunc()` (`machdep.c`) knows where its pointers are: it clears the segment word for a
segmented process and makes a segment for a nonsegmented one. `u_arg` holds 6 words; `select`, `sendto` and `recvfrom` need 8 or 9. (`sread` and `swrite` with their 8 write over `u_tsize` and `u_dsize` today: issue #753.)

**The calls of the network: a table of their own, from 128 on.** `sysent[]` stays as it is, so nothing meets what 280 or 310 may add. A call from 128 on has one argument, the address of its argument list in the memory
of the user; the kernel copies the list. The table says for each word whether it is a value or a pointer, and for a nonsegmented process the kernel widens the pointers. The result is laid out exactly as the `struct a` of the BSD
functions, so `uipc_syscalls.c` keeps its `uap = (struct a *)u.u_ap`. The stubs in the library are one line each.

| Calls | Why |
|---|---|
| `socket`, `bind`, `listen`, `accept`, `connect`, `shutdown`, `send`, `sendto`, `recv`, `recvfrom`, `setsockopt`, `getsockopt`, `getsockname`, `getpeername`, `sendmsg`, `recvmsg` | `uipc_syscalls.c` |
| `select` | step 6; without `pselect` |
| `sigaction`, `sigprocmask`, `sigpending`, `sigsuspend` | below |
| `ioctl` with a `long` command | the commands of BSD hold the size and the direction of the argument in the upper word; ours has an `int`. The old `ioctl` (54) stays; the header of the network turns the calls of BSD programs to the new one |
| `wait3` | `inetd` must not block |
| `seteuid`, `setegid` | `ftpd` changes to the user and back to root (port 20) |

Not in the kernel: `gettimeofday` (from `ftime`), `gethostname` (from `uname`), `dup2`, `setsid` (from `setpgrp`), `readv` and `writev` as loops, `initgroups` (we have one group, does nothing), `socketpair` (needs UNIX domain).

Structures with pointers inside (`msghdr`, `ifconf`) differ between segmented and nonsegmented programs. The kernel takes them from segmented ones only: `sendmsg` and `recvmsg` are not used by any of our programs, and `ifconfig`,
`route`, `netstat`, `arp` are compiled with `scc`. `inetd`, `telnetd`, `ftpd`, `telnet`, `ftp`, `ping` need none of it.

**The signals.** The kernel of 2.11BSD itself has only `sigaction`, `sigprocmask`, `sigpending`, `sigsuspend` (`kern_sig2.c`); `sigvec`, `sigblock`, `sigsetmask`, `sigpause` are functions of the library over them
(`compat-43/sigcompat.c`, 85 lines, taken as they are). We do the same:

- `signal()` of System III (48) keeps its meaning: the handler is taken out when the signal comes. Programs of today notice nothing. A handler set by `sigaction` stays, and its signal is blocked while it runs.
- `NSIG` 20 becomes 32. Numbers 1 to 19 stay; new from 20 on: `SIGURG` (urgent data of telnet and ftp), `SIGIO`, `SIGTSTP`, `SIGCONT`, `SIGTTIN`, `SIGTTOU`, `SIGWINCH`. The numbers differ from BSD (there `SIGURG` is 16, here that is `SIGUSR1`),
  the sources use the names. `SIGCHLD` is our `SIGCLD` (18). There is no job control: `SIGTSTP` and the others exist as names and are ignored.
- A system call interrupted by a signal ends with `EINTR`, as today; BSD would start some again. The programs are to be looked at for it.
- `struct proc` gets a word pair for the mask, `struct user` the masks of the handlers and 12 more signals, at the end of both, so that ps, pstat, crash and adb keep their offsets; `z.c` has the size of `struct proc` by hand.

**This costs kernel stack.** About 200 bytes more in `struct user` leave about 1370 for the stack, less than the 1390 counted in step 2. So `USIZE` grows with the network (step 8: 14 clicks).

**Error numbers.** 35 to 38 are taken here by others than in BSD. The errors of the network (`EWOULDBLOCK`, `EADDRINUSE`, `ECONNREFUSED` ...) get numbers from 40 on, `perror` their texts.

## Files that are no inodes

Step 5, 2026-12-26. Read in the sources of ZEUS and 2.11BSD, nothing tried.

**`struct file`** gets a field `f_type` at its end (12 bytes become 14, 350 bytes for the 175 files). 0 is a file with an inode as today, `DTYPE_SOCKET` a socket; `falloc()` sets it to 0. The pointer to the socket shares its place with
the position (`f_un`), which a socket does not have; `f_inode` is 0 for a socket. With `f_socket` and `f_data` as macros the names are those of BSD, so `uipc_syscalls.c` needs no change here.
The table of functions of BSD (`Fops`) is not taken: with two kinds, a test for the socket is smaller and leaves the way of the files as it is.

**Every place that uses a file**, each with a test for the socket in front, under `#ifdef INET`:

| Place | A socket there |
|---|---|
| `sys2.c` `rdwr` (`read`, `write`; `sread` and `swrite` come here too) | `soreceive`, `sosend` with a `struct uio` made here. When a signal ends the waiting after a part of the data, the call returns that part, as in `rwuio` of BSD |
| `sys2.c` `seek` | `ESPIPE`, as for a pipe |
| `fio.c` `closef` | first of all, before `unlock(f_inode)`: the last close calls `soclose`; before it the count goes down as usual |
| `fio.c` `closef`, the search for others with the same device | sockets are skipped, they have no inode to look at |
| `sys3.c` `fstat` | a structure of its own: type socket (`0140000`), size 0 |
| `sys3.c` `ioctl` | `soo_ioctl`; also from the new call with the `long` command, which copies the argument in and out by the size in the command |
| `sys3.c` `fcntl`, setting the flags | `FNDELAY` also sets `SS_NBIO` in the socket |
| `lock.c` `lkfront` (`lkdata`, `unlk`) | `EINVAL`; today it would print "PANIC ip null in lkfront" |

Nothing to do: `getf`, `ufalloc`, `dup`, the copying in `fork` (count of the file), closing in `exec` and `exit` (`closef`), `lock.c:267` (compares the inode only). That a signal cannot end `soclose` in the middle of an `exit`
follows from `exit` itself, which ignores all signals first.

**What the BSD files expect of the kernel** goes into the header of our own (step 3, rule 3):

- `copyin` and `copyout` have the same arguments, but give -1 after a fault, BSD an error number: a macro makes `EFAULT` of it.
- `setjmp(&u.u_qsave)` is our `save(u.u_qsav)`. Our `sleep` ends a waiting process in the same way as the old one of BSD, by a jump to `u_qsav`, so the three places in `uipc_syscalls.c` work as they are.
- `struct stat` of BSD has a field more (`st_blksize`), which TCP writes. The network keeps the structure of BSD for itself, `fstat` fills ours.

**Programs that read the table:** `pstat` and `crash` are compiled anew for the longer structure; both already print a file without an inode without following the pointer. `z.c` holds the size by hand (`boop[12]`). Showing the kind of the
file in both is a small extension for later.

About 60 lines in four files of the kernel (estimated).

## select

Step 6, 2026-12-26. Read in the sources of ZEUS and 2.11BSD, nothing tried.

**What is taken.** `select()`, `select1()`, `selscan()`, `seltrue()` of `sys/sys_generic.c`, with their names and their logic: scan all files; when none is ready, sleep on `selwait`; after waking scan again. A process that is woken
while it still scans loses its flag `P_SELECT` and scans once more, so nothing is missed. The flag is the last free bit of `p_flag` (0200). `pselect` is left out: no program we take uses it.

**What our kernel lacks:**

| Missing | Remedy |
|---|---|
| a `sleep` with a time limit (`tsleep`) | `timeout()` wakes the process; when the process wakes earlier, the entry must go, or the table of 100 fills up and the kernel panics ("Timeout table overflow"). For that a new `untimeout()` in `subr.c`, as BSD has it |
| the time in microseconds (`time` is a `long` in seconds) | the end is counted in ticks on `lifetime`, which runs since the start: setting the date does not disturb a waiting process. `timeout()` takes at most 32767 ticks (9 minutes at 60 Hz), a longer wait goes in several rounds |
| waking one process only: `setrun()` wakes all that sleep on the same address | `selwakeup()` is written anew: it takes this one process out of the sleep queue. Otherwise each key pressed by one user would wake every `telnetd` and `inetd`, and on 1 MB fetch them from the disk |

A signal ends `select` with `EINTR`. Our `sleep` then jumps to `u_qsav`, so `select` sets it itself first (as in step 5) and takes flag and `untimeout` back before it returns.

**When a file is ready:**

| File | to read | to write | exception |
|---|---|---|---|
| terminal | a finished line or, raw, what `VMIN` and `VTIME` ask for (`t_canq` not empty or `t_delct`); no carrier | output queue not above `tthiwat`, where `ttwrite` would wait; no carrier | never |
| pipe, FIFO | something in it, or no writer left | room for a block of 512 bytes, or no reader left | never |
| socket | `soo_select` of BSD, unchanged | the same | urgent data |
| pty | step 7 | step 7 | packet mode, step 7 |
| `/dev/tty` | asks the terminal behind it | | |
| file, directory, block device, any other driver | always | always | always, as in BSD |

"Ready" means: the next `read` or `write` does not wait. A `write` of more than fits can still wait; `telnetd` and `telnet` set their files to not blocking for that (`FIONBIO`). On a
terminal that is only half there in our kernel: with `FNDELAY` `ttread` returns 0 when nothing has come (BSD: `EWOULDBLOCK`), and `ttwrite` waits all the same. `FIONBIO` must set `FNDELAY` for terminals too, and both functions must
answer as in BSD for a file set by `FIONBIO`; programs of today that set `FNDELAY` by `fcntl` keep the 0. Step 7 works it out with the pty.

**Where it goes in the kernel**, all under `#ifdef INET`:

- `conf.h`, `conf1.c`: `cdevsw` gets a column `d_select` at the end, as in BSD. Terminals have `ttselect`, `/dev/tty` `syselect`, all others `seltrue`. The column needs one new entry in each line of the table.
- `tty.h`: `struct tty` gets `t_rsel` and `t_wsel` at its end (8 bytes for each of the 24 lines) and two bits in `t_state` for two processes waiting on one terminal, with the names of BSD.
- `tty.c`, `tt0.c`, `sio.c`: `ttselect` sets `IASLP` or `OASLP`, the flags a waiting `read` or `write` sets too. So the way of a character does not change; only where the driver wakes such a process (`tt0.c` 3 places, `tty.c` 2,
  `sio.c` 1) a line with `selwakeup` is added.
- `pipe.c`, `rdwri.c`: the same with `IFIR` and `IFIW` at their 4 places. The inode gets no new fields (200 inodes): two bits in `i_fflag`, and then all processes in `select` are woken and scan again. None of our servers uses it on a pipe.
- `slp.c`: `selwakeup`; `subr.c`: `untimeout`; the rest in a file of its own.

**Not possible:** terminals on an ICP card. Their driver is not in the tree nor on the tape: `itty.d.o` is only the dummy that answers `ENODEV`.

**`FD_SETSIZE`** is 64 here (32 in BSD, but `NOFILE` is 40): `fds_bits` has two `long`. The kernel copies only as many `long` as the first argument asks for, so programs with a smaller set work.

**The programs:** `inetd`, `telnetd`, `telnet`, `ftp` and `rcmd` use `fd_set` and its macros, nothing to do. `ping -f` hands over an `int` as a set (`ping.c:347`), which is wrong here, and by the order of the halves of a `long` on the
PDP-11 too: a small change of ours.

About 250 lines, of them about 150 from BSD (estimated).

## Pseudo terminals

Step 7, 2026-12-26. Read in the sources of ZEUS and 2.11BSD, nothing tried.

A pseudo terminal is a pair of devices: `telnetd` holds the master, the shell of the user the slave, which behaves as a terminal. Between them stands the terminal code we have (`tty.c`, `tt0.c`).

**The driver** has the names and the logic of `sys/tty_pty.c`, but it is written on our terminal code: `struct uio`, `t_oproc`, the names of the states and the arguments of `linesw` differ in nearly every function. It is a file of its own,
`tty_pty.c`, and a later patch of BSD must be carried over by hand here.

| Point | How |
|---|---|
| Entries | two new lines in `cdevsw`, master (`ptc`) and slave (`pts`) as in BSD. The major numbers are fixed when WEGA's table comes in |
| Names | `/dev/ptyp0` and `/dev/ttyp0` on, as in BSD: `telnetd` looks for them by itself. They fit into the 8 characters of utmp |
| Number | constant `NPTY` in `sysparm.h`: 8 (owner; BSD 16) |
| Memory | `struct tty` 64 bytes (measured with `scc`), 80 with the fields of `select` and the window; with the state of the pty about 100 for each, in segment 12 |
| Output of the slave | `t_proc` is `ptsproc`: where a serial line sends a character, it wakes the reader of the master |
| Input of the slave | what is written to the master goes through `ttin`, as characters of a line do: echo, erase, `^C` as usual |
| Limit of users | `ttchkopen` is not called: `numterms` counts serial lines, the ptys have their own number |

**What differs from BSD in our terminal code**, and so in the driver:

- Delays in the output stand in the queue as a pair (0200 and the time). `ptcread` must take them out, and turn a doubled 0200 back into the character.
- `ttywait` waits for an empty queue without a look at the carrier. When the master is gone, nobody empties it: `ptcclose` and `ptsproc` without a master throw the output away, otherwise a process hangs for ever.
- `TIOCSETP`, `TCSETAW`, `TCSETAF` on the master would wait for its own reading: `ptyioctl` empties the queue first, as BSD does.
- A finished line stays in `t_rawq` here, with a count in `t_delct` (BSD: in `t_canq`). The test whether the master may write goes by `t_delct`.
- Packet mode (`TIOCPKT`): `ptsproc` turns `T_SUSPEND`, `T_RESUME`, `T_WFLUSH`, `T_RFLUSH` into the bytes `TIOCPKT_STOP`, `START`, `FLUSHWRITE`, `FLUSHREAD`. So `^C` clears what `telnetd` still holds.
- `TIOCREMOTE` and `TIOCUCNTL` are left out: `telnetd` does not use them.
- When the master is closed, the group of the slave gets `SIGHUP`, as when a line loses its carrier (`mdmchk`).

**Not blocking** (from step 6). `FIONBIO` gets a flag of its own in `f_flag`, `FNBIO` 020, beside `FNDELAY`. With it `ttread`, `ttwrite` and the master answer `EWOULDBLOCK` or a part of the count; `FNDELAY` stays as it is today.

**Buffers.** All terminals share 100 blocks of 24 characters (`NCLIST`). At the speed `telnetd` sets (`EXTB`) `tthiwat` allows a terminal 100 characters of output, about 5 blocks, and up to 256 of input, 11 blocks: 8 ptys beside the
serial lines can use up all of them, and then `ttwrite` returns too early and output is lost. `NCLIST` becomes 200 with the network (3000 bytes more); the right number comes from a measurement. The 100 characters of output are also
the most `telnetd` can fetch at once: whether a pty should get more (9600 baud has 240) is measured too.

**The size of the window.** `TIOCSWINSZ` and `TIOCGWINSZ` with `struct winsize` (8 bytes) in `struct tty`, as in BSD, for all terminals; a change sends `SIGWINCH`, which does nothing by default. `vi` and others do not ask for it yet: later.

**The controlling terminal** works here as in System III: a process gets it when it leads its group, has none yet, and opens a terminal that belongs to nobody (`ttopen`). `TIOCNOTTY` and `vhangup` do not exist. So in `telnetd`,
under `#ifdef Z8000`:

- The parent opens the slave to set the modes. It leads no group (`inetd` made it with `fork`), so it does not get the terminal.
- The child calls `setpgrp()` and opens the slave once more: now it leads a group and the terminal is its own, as after `getty`.
- `vhangup` is left out. What remains running of the user before has got `SIGHUP`; the modes of the device are set back by `telnetd`. A process that ignores `SIGHUP` and kept the file open could still read: the same is true for the serial
  lines today.

**The modes.** The old calls `TIOCSETP`, `TIOCGETP`, `TIOCSETC`, `TIOCGETC` exist in our kernel, with the same bits as in BSD (`ttold.h`). The calls for local modes and further characters (`TIOCLSET`, `TIOCSLTC`) do not:
they fail, and `telnetd` does not look at it. One place reads what it did not get (`TIOCGLTC` at "abort output"): a change of ours. The binary mode switches to `RAW`, which passes 8 bits here.

**`login`** (`src/common/cmd/login.c`) needs, whatever the system:

- `-h HOST`, for root only, and `-p`: `TERM` from `telnetd` stays; today `login` overwrites it from `/etc/ttytype`, where a pty has no line (`un`).
- An entry in `/etc/utmp`: `login` ends with "No entry in utmp" when its terminal has none, and only the terminals of the inittab have one. With `-h` it adds one at the end.
- `struct utmp` stays (20 bytes): it has no place for the host, and a longer one would change `who`, `init`, `acct` and all old files. The host is not kept; the two lines with `ut_host` in `telnetd` go under `#ifdef`.

At the end `telnetd` gets `SIGCLD`, clears the entry in utmp and gives the device back, as in BSD.

About 400 lines for the driver, 40 in the terminal code, 40 in `login`, 20 changed in `telnetd` (estimated).

## Interrupts, time and the kernel stack

Step 8, 2026-12-26. Read in the sources; the frames of the stack taken from compiled code by script, nothing run.

**How BSD does it.** The driver puts a received packet into a queue and asks for a software interrupt of the PDP-11 (`schednetisr`). `netintr` then handles the queue, above the processes and below the devices. `splnet` holds it off, `splimp`
holds off the devices too. It has a stack of its own.

**What we have.** One level only: vectored interrupts allowed or not (`evi`, `dvi`, `rvi`). There is no software interrupt.

**A stack of its own is not possible.** The C compiler reads local variables and arguments through the fixed segment of the stack (`_stkseg`, 3E), only the offset comes from `r15`. A stack in another segment gives wrong values in every C
function, also in the interrupts that come meanwhile. And 3E always shows the memory of the running process, with `_u` in it.

**So the input of the network is a process of the kernel**, `netproc`, like process 0 (`sched`) without a program:

- `main()` makes it with a second `newproc()` after `init` (so `init` stays process 1). It is never swapped (`SSYS`) and sleeps with a priority at which signals do not count.
- Its loop stands in the text of the kernel as it was (segment 2 has room, 10 is full with the BSD code) and calls `ipintr` and the others in segments 10 and 11. Its stack is, as for every process, in its own `_u` (segment 3E).
- `schednetisr` of BSD stays; only `setsoftnet` in `netisr.h` becomes a `wakeup`. `netproc` runs the loop of `net_trap.s`: `ipintr`, `rawintr`, until `netisr` is empty.
- Its priority is above that of every program. When a packet comes while a program runs, the end of the interrupt switches to it at once (`runrun`); when the kernel works for a process, at the end of the call or when that sleeps.
- Our kernel never takes the processor from a process inside the kernel. So `netproc` and a system call never meet in the data of the network, except where BSD sleeps too.

| BSD | here |
|---|---|
| `splnet()` | changes nothing, returns the state |
| `splimp()`, `splhigh()` | `dvi()` |
| `splx(s)` | `rvi(s)` |

**When packets come faster than they are handled.** The checksums of received packets are computed by `netproc`, those of packets sent by the process that sends. The queue of BSD (`ipintrq`) holds 15 packets; when it or the pool of
mbufs is full, the packet is dropped and counted, TCP sends it again later and slower. As `netproc` goes before all programs, a flood could keep them from running: after a certain number of packets it lets one of them run first
(owner). The number is a constant and comes from a measurement.

The BSD files stay as they are here; interrupts are only off for the short stretches under `splimp` (queues and mbufs), so no character of a serial line gets lost.

**Time.** The four periodic functions (`pfslowtimo` 2 times, `pffasttimo` 5 times a second, `if_slowtimo` each second, `arptimer` each minute) hang on `timeout()`. That calls them inside the clock interrupt with interrupts off, and
`tcp_slowtimo` may send a packet from there: too long for the serial lines. The macro `TIMEOUT` of `net_mac.h` puts a small function in between that only notes the call and wakes `netproc`. The time as `struct timeval` (`nettime`) is
made from `time` and `lbolt`.

**The kernel stack.** The deepest ways with the network, in bytes (estimated; indirect calls entered by hand):

| Part | bytes |
|---|---|
| system call `sendto` or `send` down to `slstart` (`sendit` alone has a frame of 314), with the entry | about 980 |
| clock, terminal and one more device on top of each other, with their entries | about 560 |
| together, with `netproc` | about 1540 |
| the same without `netproc`, with the input as an interrupt on top | about 2170 |
| free today; with the signals of step 4 | 1570; 1370 |

So the stack must grow in any case:

| | `USIZE` | free | to spare | cost |
|---|---|---|---|---|
| **with `netproc` (taken, owner)** | 14 clicks | about 1880 | about 340 | 512 bytes for each process, once 3584 for `netproc` |
| without, input as an interrupt | 16 clicks | about 2390 | about 220 | 1024 bytes for each process |

With 20 processes that costs about 14 KB of the 1 MB. `_u` moves from F400 to F200: `USIZE` and `UBASE` in `param.h`, four constants in `mch.s`. `adb`, `pstat`, `ps`, `crash` are compiled anew (they are anyway, for
`struct user`); old core files do not fit the new `adb`.

As these are estimates, a test kernel fills the stack of each process with a pattern at its start and reports how much was used. If the space is not enough, `sendit` can take its two mbufs from the pool instead of the stack.

About 150 lines of our own (estimated).

## SLIP

Step 9, 2026-12-26. Read in the sources, nothing tried.

`net/if_sl.c` is taken. It hangs in the terminal driver as the second line discipline (`linesw`, today one entry; `SLIPDISC` is 1 here, 4 in BSD). A small file of ours between the two adapts what differs:

| Point | How |
|---|---|
| Receive | `sio_procin` hands each character to `l_input`; for SLIP that is `slinput` (its arguments are the other way round). A whole packet goes into `ipintrq` and wakes `netproc` |
| Send | `slstart` puts the packet into the output queue of the terminal, the driver sends it as always. New: when the queue runs low (`ttlowat`, 80 characters at 9600 baud), `sioproc` calls `l_start` of the discipline (an entry of the table nobody calls today). One line in `sio.c`. **Not `slstart` itself, but a note for `netproc`, which calls it** (found with part 6): `sioxint` runs with interrupts off, a packet of 296 characters would hold off the receivers for milliseconds; and a `slstart` in the interrupt could meet one of a system call and mix two packets |
| Frame on the stack | `slstart` copies through 114 bytes on the stack, as the PDP-11 has two address spaces. Not needed here: goes under `#ifdef Z8000`, the deepest way in step 8 gets that much shorter |
| Switch on | `slattach` uses `TIOCSETD`: the call comes into `ttiocom` (with `TIOCGETD`), over the way `TCSETA` already has for `c_line` |
| `read`, `write` on such a line | an error; the last `close` gives the line back |
| Terminal | `struct tty` gets a pointer for the discipline (`t_sc`), 4 bytes |

**The line.** Any serial line without a `getty`; `slattach` in the start file, then `ifconfig` and a route. The driver takes at most 19200 baud (`EXTA` and `EXTB` have the same divisor for the SIOs). That is 1920 characters a second,
each with an interrupt: how much of the CPU that takes is not known and must be measured; 9600 is the safe start.

**The size of a packet.** BSD sends up to 1006 bytes: at 9600 baud a second, in which a key pressed in telnet waits. So `if_mtu` is 296 (owner), usual for slow lines (a third of a second; 40 of 296 bytes are heads), while up to
1006 are still received. TCP tells the other side, so it sends small packets too. It also needs fewer blocks of the terminals: about 1100 characters at most, 46 of 200 blocks.

**SLIP has no checksum, no login and no address of its own:** the other side is a machine one trusts; errors on the line are found by the checksums of IP and TCP.

## Where the time goes

2026-12-26, question of the owner: what can be made faster, with assembler or otherwise? Counted from code compiled with `scc -O` and the clocks of the instructions, not measured; 4 MHz assumed.

| What | in C | in assembler |
|---|---|---|
| Checksum, for each byte | 17.5 clocks (35 for each word: `ldk`, `ld`, `addl`, `inc`, `djnz`) | about 5.6 (`ldm` of 8 words, 8 times `adc`, `inc`, `djnz`: 90 for 16 bytes) |
| Checksum of 296 bytes | 1.3 ms | 0.4 ms |
| One character received by SLIP (`event.s`, `siorint`, `sio_procin`, `slinput`) | roughly 260 instructions, 2500 clocks, 0.6 ms (rough) | roughly 500 to 600 clocks, when a line with SLIP gets a short way of its own in the interrupt |

- **The way of the characters is the largest part, not the checksum.** At 9600 baud 960 characters a second would take about 60 % of the CPU, at 19200 more than all of it (when the interrupts come late, one fetches up to 3 characters, which helps a little).
  The terminal driver stays in C all the same (owner): at most a test at the beginning of `siorint` that gives the characters of a SLIP line to `slinput` directly, without `sio_buff`.
- **The heads.** One key in telnet is 1 byte of data and 40 of heads. Compressed heads (Van Jacobson, RFC 1144, "CSLIP") need 3 to 5 bytes instead; Linux can do it. 2.11BSD does not have it; the source is in later BSDs. It saves line and CPU alike.
- **The processes.** One key changes the CPU to `netproc`, then `telnetd`, then perhaps the shell. BSD keeps `telnetd` as a program; a way inside the kernel would save the changes, but leaves BSD. Not proposed.
- Copying is done by block instructions already (`bcopy`: `ldir`).
- For Ethernet it is the other way round: there checksum and copying count, no characters.

Order: first all in C or as BSD has it, except the checksum (assembler there too); then measure; then CSLIP and, if needed, the test in `siorint`. CSLIP or SLIP is chosen for each line: `slattach -c` sets a flag of the interface (`IFF_LINK0` in the later BSDs), SLIP is the normal case.
The considerations stand in part 8 of `concepts/network.md`; after the implementation the results and the reasons for what was not done come in there (owner).

## Ethernet

The card and its driver get an increment of their own. Here: what is ready for it from the start, and what the card should look like. The facts on the NE2000 (DP8390) are from general knowledge, to be checked with the data sheet.

**Ready in the stack:** `if_ether.c` (ARP), the Ethernet part of `if.c`, `struct arpcom`, room for the driver in segment 11. The driver `if_ne.c` is written after the pattern of `pdpif/if_de.c` (attach, init, start, interrupt, read, output,
ioctl): about 500 lines (estimated).

**The way of a packet.** The card has 16 KB of its own memory, a ring for received packets of about 13 KB, that is 8 of the largest. With `netproc` the driver becomes simple:

- The interrupt only reads the cause, turns the interrupts of the card off and wakes `netproc`.
- `netproc` fetches the packets out of the ring, turns the interrupts on again and hands them to IP or ARP. So the long copy does not block the serial lines, and in a flood the card itself drops the packets, without any work for the CPU.
- Sending is done by the process that sends. The one data port of the card is never used by two at once, as nobody is interrupted inside the kernel by another process.

**Memory.** A packet of 1514 bytes takes one cluster of 1 KB and about 5 mbufs. The 12 clusters of BSD are few for that: their number and that of the mbufs are constants; segment 13 has room up to 64 KB.

**What the card should do** (for its design):

| Point | Why |
|---|---|
| 16 bit data port with the two bytes crossed | The NE2000 has the first byte in the lower half, the Z8000 in the upper. Crossed on the card, whole packets can be read with one instruction (`inir`, about 10 clocks for 2 bytes); otherwise the CPU must turn each word |
| The registers at odd addresses, two apart | bytes at odd port addresses go over the lower half of the bus, as with the other devices of the S8000 |
| An interrupt with a vector | The DP8390 has only a line, the Z8000 wants a vector from the device. The kernel has six free ones (`f0` to `f5`, `usr1int` to `usr6int`) |
| The address (MAC) in a PROM, as on the NE2000 | the driver reads it at the start |

What the machine does when a port is read where no card is, is open: the driver must know that before it looks for the card.

**Test without the card.** MAME has the DP8390 and an NE2000 for the ISA bus (`machine/dp8390.cpp`, `bus/isa/ne2000.cpp`): a card for the P8000 or S8000 in the owner's fork can be built from it before the real one exists.

## The first kernel

2026-12-26, in the night, on the owner's word: structure, sources and kernel prepared; the test is only that everything compiles. **Nothing has run**: no boot, no packet, no program that calls it.

| Where | What |
|---|---|
| `src/common/uts/bsd/{h,net,netinet,sys}` | 2.11BSD, patch level 500; the first commit is unchanged, ours is under `#ifdef Z8000` |
| `src/common/uts/bsd/machine` | headers in front of those of BSD (names, `u`, mbufs), `netsub.c` (copies, `sordwr`), `netasm.s` (`in_cksum`, `locc`, copies) |
| `src/zeus/uts/net` | `netproc.c`, `netsys.c` (calls 128 to 153), `select.c`, `sigbsd.c`, `ttynet.c` (select and SLIP of a terminal), `tty_pty.c`; the Makefile makes `zeus.net` |
| `src/zeus/uts/{sys,dev,conf}`, `src/zeus/head/sys`, `src/common/head/sys/signal.h` | the edge, under `#ifdef INET` |

Measured with the shipped tools of ZEUS under the emulator:

- `make` in `src/zeus/uts/net` gives `zeus.net`: no error, no open name; built twice, the same bytes.
- Without `INET` the kernel is the same as before, byte for byte (136724 bytes, `cmp`).
- `size`: 179198 + 19518 + 173250 = 371966 bytes, without the network 103934 + 16640 + 129536 = 250110: 121856 more, as step 1 expected (112640 and the kernel's own part).
- Segments: 10 to 8AB0 and more, 11 to 70F8 and more, 12 (data), 13 (mbufs, 35200 bytes); nothing of the network lies in those of the kernel but its commons.
- `netlint.py` over network and kernel: no argument of a wrong size in our files; `icmp_error` with 4 of 5 arguments is BSD's own.

Local help until the compiler is improved: `netcpp` (cpp with a larger `SBSIZE`); `main.c` and `sys1.c` with the `scc` of ZEUS, as the symbol table of `sccvl` is too small. The network needs the `scc` of ZEUS 3.21:
that of WEGA 3.1 stops at `ifaddr`, at the symbol table of `udp_usrreq.c` and the string table of `tcp_usrreq.c`, and gives a damaged `tcp_input.o` without a message. So the tools in the PATH come from `sh host/tools/wbin.sh DIR $ZEUS_ROOT $OLDROOT EMU`.

This was the first night's state; what followed is in the next chapter, which also replaces the places given here.

## The first system

2026-12-26, on the owner's word ("complete the net integration with all programs and sysgen for WEGA and ZEUS"; both have the compiler of 3.21).

| Where | What |
|---|---|
| `src/common/uts/net` | our files between kernel and network, for both systems, and their Makefile |
| `src/zeus/uts/inet`, `src/wega/uts/inet` | what is built with `INET`; `make install` puts the modules into `/z/net`; `zeus.net`, `wega.net` |
| `src/zeus/cmd/sysgen.c`, `src/wega/cmd/sysgen.sh` | the question about the network (ZEUS: also `sysgen -n`; WEGA: `make.net`) |
| `src/common/lib/libnet`, `src/common/head/bsd` | `libnet.a`, `slibnet.a`: the calls, the resolver from `/etc/hosts`, signals and what else the programs of BSD need; their headers in `/usr/include/bsd` |
| `src/common/cmd/net` | telnet, ftp, netstat, ping, ifconfig, route, slattach (`-c`: CSLIP), arp, inetd, telnetd, ftpd; man pages |
| `src/common/etc` | hosts, networks, protocols, services, ftpusers, inetd.conf, netstart (called by `rc_csh`; the settings of the line are at its head) |
| `compare/uts/netstack` | the TCP/IP of the kernel as a program under the emulator: `run.sh zeus DIR`, `run.sh wega DIR` |

**What has run under `z8k-emu`** (before the first boot):

- The objects of the network of both kernels (`netstack`): UDP, ICMP echo, a refused connection, TCP with 20 to 40 KB in both directions, end of file; over loopback, over SLIP and CSLIP between two lines, with every 2503rd character wrong as well.
  No mbuf is lost. The 20 KB took 26866 characters by SLIP, 22422 by CSLIP. Around them stand stand-ins for clock, `sleep`, files and characters: interrupts, the MMU, `USIZE` and the scheduler are not tested by it.
- The programs as `make install` gives them, on the sockets of the host (`Z8K_NET=1`): inetd with its own services, a login through telnetd (TERM comes from the client), ftp and ftpd passive with binary and ascii files, directories, errors;
  the active mode with an earlier build.
- `sysgen` of both systems, asked for a network: it links a kernel. `netstart` with ZEUS's `/bin/sh` and stand-ins for the programs.
- Without `INET` both kernels are the same as before, byte for byte.

**What has run in MAME** (2026-12-26; both systems with 1 MB, the kernels linked with the network; `netdisk.py`, `slipnet.py`, `linejoin.py` of `host/mame`):

| Test | ZEUS | WEGA |
|---|---|---|
| boot to multi-user, `netstart` from `rc_csh`, halt | yes | yes, with the changed `boot` |
| loopback: ping, `netstat`, `ifconfig` | yes | yes |
| SLIP to the TCP/IP of Linux: ping | both directions | from Linux |
| login by telnet from Linux, `who`, `tty`, TERM | yes (SLIP, CSLIP) | yes (CSLIP) |
| telnet to Linux | yes | not tried |
| ftp from Linux, 9000 bytes there and back equal | yes (SLIP, CSLIP) | yes (SLIP, CSLIP) |
| ftp to Linux, passive and active | yes | not tried |
| CSLIP against a compressor written from RFC 1144 | no wrong packet | no wrong packet |
| CSLIP, one of 4001 characters wrong, ftp 12000 bytes there and back | equal | equal |
| ZEUS and WEGA joined by CSLIP: ping, ftp from ZEUS (13512 bytes there and back equal), telnet to the prompt of `login` | yes | yes |

At 9600 baud ZEUS moved about 800 bytes a second by SLIP and 1000 by CSLIP; a ping of 84 bytes takes 145 to 200 ms, nearly all of it the line. The speeds are those of MAME, which does not keep to the real time exactly (WEGA ran many times faster:
the 60 seconds `login` waits were over in 2). With an error in every 600 characters a transfer still goes on, but the other side waits longer after each loss (42 s and more).

**Not tried yet:** a real machine, `arp` with more than an empty table, forwarding between two lines, many sessions at once, SLIP faster than 9600 baud, 8 pseudo terminals at once. `checkall` has not run on this branch since.

**Faults found by the boot**, all corrected:

- The calls from 128 on gave back what stood in the register before when they had nothing to give (`setsockopt` -116): BSD counts on 0, `syscall()` now sets it. The emulator hid it.
- `slattach` died with the shell of `rc`: it now has a process group of its own whose terminal is the line. `setpgrp` of `slibc` does nothing (issue #475), so `slibnet` has one.
- `k` without `c` in `/etc/inittab` starts a program once; off is `o`. The advice in `netstart` was wrong, a getty and SLIP had the same line.
- `ps`, `killall`, `pstat`, `crash` read the tables of the kernel, whose entries are longer with the network; they look for `_netoff` in the kernel and so work with both kinds (`NETKERN`). `killall` would have killed wrong processes.
- `boot` of WEGA lay at 030000 and was overwritten by a kernel longer than 192 KB. It now goes to 070000 when there is memory.
- `ping` showed a negative average from 32.8 ms on (an `int`; in 2.11BSD too).

**Room for the network on the disk** (owner, 2026-12-26; the same for ZEUS and WEGA). In 3.21 `/` of ZEUS (6000 blocks) had 91 blocks free, too few for the kernel with the network (78 KB longer) and its programs; `/usr` (12000) had
725, and the network brings 1936: programs, servers and manual pages 674, libraries and headers 460, the modules of the kernel 802; a kernel being linked takes 425 more. The layout of WEGA stands in its manuals and stays. So:

- The manual pages are installed packed (`src/packman.sh`, after `make install`: 390 of 557 pages of ZEUS, about 900 blocks less) and unpacked only when read: `man`, `getNAME` (for `makewhatis`) and `whereis` take `NAME.z`,
  `/usr/bin/pcat` unpacks. Pages others take in by `.so` stay plain (nroff opens them itself), on the floppies of WEGA too (`manifest.csv`). `new.install` of WEGA unpacks no more.
- The modules of the kernel are in `/z/net`, and `sysgen` links the kernel with the network there (`/z/net/zeus`, `/z/net/wega`); it is started from `/` only, where it is copied to (owner).
- All programs of the network, the servers too, are in `/z/bin` (owner; on WEGA with them in `/etc` and `/usr` only 10 blocks were free on `/`). `login` had `/z/bin` in PATH already; `.cshrc` of root, `inittab` (the console), `su` and
  `netstart` have it now. `netstart` and the tables stay in `/etc`: `/` is always mounted. Headers, libraries and manual pages stay in `/usr`.
- `/` of ZEUS gets 2000 blocks from `/tmp`; `/usr`, `/z` and the start of the root (`smd(0,15200)zeus`) are those of 3.21:

| Disk | Name | Start | Blocks | 3.21 |
|---|---|---|---|---|
| smd0 | /usr | 0 | 12000 | the same |
| smd1 | swap | 12000 | 3200 | the same |
| smd2 | / | 15200 | 8000 | 6000 |
| smd3 | /tmp | 23200 | 4000 | 6000 at 21200 |
| smd4 | /z | 27200 | 234944 (the rest) | the same |

The same for md and zd with their own `/z`; the md of 14 and 15 MB stay as they were. The numbers stand in `sawbz.c`, `sarestor.c`, `makenewfs.sh`, `mkzeusdisk.py`, `mkexpected.py` and `zeus_install.py` (`netdisk.py` reads block 0). A disk
already installed keeps its layout.
Checked in MAME, 2026-12-26. ZEUS: installed from a tape with the packed pages and the changed programs (1396 paths as on the disk of `mkzeusdisk.py`; 1631 blocks free on `/usr`, 2000 on `/`). With the network 552 are free on `/usr`, 1589 on `/`;
`sysgen -n` made `/z/net/zeus` without taking any of `/usr`; copied to `/` it booted, loopback and SLIP answered without loss. WEGA: installed from floppies made with the new manifest and `new.install` (1298 files as in the tree but `utmp` and
`mnttab`; the start disk was that of 3.1); 1689 blocks free on `/usr`, with the network 609; `sysgen` made `/z/net/wega`, which booted and answered over SLIP. `man` and `whereis` found the packed pages on both; 9 pages of WEGA, seven of them with `.so`,
print the same as from unpacked ones (emulator). `makewhatis` takes 9 minutes on ZEUS, 13 on WEGA (not measured with unpacked pages). The pages of the network get `UCB` for their date in `.TH` when installed: `makewhatis` took
the date for the chapter.
With the programs in `/z/bin` (checked in MAME the same day, both systems): free on ZEUS 1731 blocks of `/` and 1031 of `/usr`, on WEGA 152 and 1087. The network started from `/z/bin` at boot, PATH had it on the console, by telnet and by `su`; SLIP,
telnet and ftp (6001 bytes there and back, equal) worked; without `/z` mounted `netstart` said so and started nothing. A second kernel (383 blocks) still does not fit on `/` of WEGA.
**The network is a package of its own** (owner, 2026-12-26): without it nothing of the network is on the disk; the system has only what does nothing then: `rc_csh` starts `/etc/netstart` when it is there, `sysgen` asks for the network when its modules are in
`/z/net`, PATH has `/z/bin`, and `ps`, `login` and the others work with both kernels. One list for both systems, `host/floppies/packages.csv`:

- ZEUS: the package `net` of `/etc/package`, a file of the tape behind `crash` (`mktape.py --net`); `package` looks at the free blocks of `/z` too. 20 blocks of `/`, 590 of `/usr`, 1450 of `/z`.
- WEGA: the tar floppies `net1` (programs, servers, tables, pages) and `net2` (the modules, and on demand headers and libraries). Floppies work only when WEGA was started from the start disk (not with `X`), and the other drive must be empty (owner).
- The tables and `netstart` are delivered in `/z/net/etc`; `/z/net/netinst`, the last step on both, copies to `/etc` what is not there yet, so settings stay when the package is installed again, and gives `/z`, `/z/bin`, `/z/net` the mode 755.

Checked in MAME, WEGA on a base system without the network: `sysgen` does not ask for it; both floppies installed, `sysgen` asks, the kernel (383 blocks) copied to `/wega`, after the restart SLIP, `ping`, telnet and ftp in both directions; `/` has 152 blocks
free, `/usr` 1077. ZEUS: the same way with `/etc/package`: 105 files equal, `sysgen` asks only with the package, SLIP, `ping`, telnet and ftp after the restart; `/` 2206 blocks free, `/usr` 1039.
The MAME of the S8000 with the tape controller (`MAME_ZEUS`) prints some numbers wrong (`ls`: netstat 16524 for 32524): its `DAB` lacks two corrections (436f255bd71, 6f93ea28194 of `p8k-clean`, github.com/OlliL/mame). With `MAME_BIN` the same disk shows them right.

Open, and left so on purpose (owner, 2026-12-26: the sessions for 3.21 and 3.3 still change much there): the release scripts (`host/release/release.sh`, `zeus-images.sh`) do not make 4.0 yet: `packman.sh` after `make install`, `mktape.py --changed --net`, the floppies net1 and net2, new expected lists and checksums.
The model of the tape controller in MAME rewinds at every open (`host/KNOWLEDGE.md`), so `/etc/package` finds only the first file of a tape there: the way to file 19 was tried under z8k-emu, whose tape keeps its place as the controller does, and in MAME the package
from a tape with only this file.
Open: md and zd are not tried. A zd of "24 MB" (zd(4); 43200 blocks if it has 3 heads where the large one has 4, a guess) is too small for the
standard layout, as in 3.21: its sizes are typed into `sawbz`, `/z` is made by hand. The expected list and the checksums of the tape (`expected-zeus321.csv`, `images-zeus321.sha256`), and that of WEGA (`expected-wega321.csv`: unpacked pages), are still those of 3.21.

**Faults found by running it.** An argument through a pointer to a function is checked by nobody: `PRU_CONTROL`, `PRU_SOCKADDR` and `PRU_PEERADDR` gave an `int` where a pointer of 32 bits is expected (every ioctl of an interface, `getsockname`,
`getpeername`). `raw_init()` was called by nobody, as BSD has it in the table of the UNIX domain (ping would have stopped the kernel). In the ftp of 2.11BSD the second transfer of a session closed the local file.

**The concept and the code** were compared 2026-12-26; `concepts/network.md` and its pictures now say how it is built. Parts 7 (decisions) and 9 (source tree, test, state) are written; the review of the owner is open for them and for 6.8 to 6.15.

**Open: `adb`** on a kernel with the network reads core files and the registers of a running program 512 bytes beside their place: issue #758, label `version:4.0` (fixed only with 4.0; owner: not now).

**Decided by the owner, 2026-12-26:** all programs of the network are in `/z/bin`, the kernel stays on `/`; the super-user may log in by telnet, not by ftp (`/etc/ftpusers`); the terminals of the ICP (ITTY) may be missing in a kernel with the network for now; `/` of ZEUS grows, the manual pages are packed, the modules of the kernel are in `/z/net` (above).

**Local help, to go with the better compiler after 3.3:** `netcpp`; the kernel with the network takes the `scc` of 3.21 (`scc321`, `src/common/uts/net/scc.sh`), as no compiler of the tree can.

## Decisions

- 2026-12-25 (owner): the port is prepared on a branch and in a worktree of its own, beside the work on 3.21; the branch is `zeus40`. SLIP is the first interface. A detailed concept comes before any code.

- 2026-12-26, found while writing part 6 of the concept: `IFQ_MAXLEN` 15 as for the PDP-11 (50 packets could take all mbufs). A connected TCP socket takes 4 mbufs, not 3 (`t_template`). `MGET` tests the priority of the PDP-11
  (`ms & 0340`) and lets the network's input ask the protocols to give memory back (`M_DONTWAITLONG`). Not taken over: `slinput` runs in an interrupt with interrupts on (`sio_procin` calls `l_input` after `evi`), and `ip_drain`
  would change the queue `netproc` is working on. Here only `M_WAIT` drains. No `sysctl`: its values are fixed at the build; IP passes on packets as in BSD (`ipforwarding` 1).
- 2026-12-26: CSLIP from 4.4BSD (`sys/net/slcompress.c`, `.h`, and the places in its `if_sl.c`); 16 states for each direction, 136 bytes each here.
- 2026-12-26 (owner): SLIP and CSLIP, chosen by the administrator for each line. The terminal driver stays in C; assembler only for few small functions such as `in_cksum`.
- 2026-12-26 (owner): SLIP sends packets of at most 296 bytes.
- 2026-12-26 (owner): the input of the network runs in a process of the kernel (`netproc`), limited so that programs still run; the kernel stack of each process grows by 512 bytes (`USIZE` 14).
- 2026-12-26 (owner): 8 pseudo terminals.
- 2026-12-26 (owner): the concept becomes a document of its own with UML diagrams, in `concepts/`, written as step 10; the former steps 10 to 12 are 11 to 13.
- 2026-12-26 (owner): the base is 2.11BSD at patch level 500, not 431.
- 2026-12-26 (owner): no UNIX domain sockets for now. The system is a server too: `inetd`, `telnetd`, `ftpd`.
- 2026-12-26 (owner): as near to 2.11BSD as possible, to make later backports easy.
- 2026-12-26 (owner): the compilers and `cpp` are made fit for the larger sources later, after 3.3; until then only local help on this branch, no change to them (merge conflicts).
- 2026-12-26 (owner): the signals of BSD come into the kernel.
- 2026-12-26 (owner): log files that grow are a problem (small, slow disks). So no `syslogd`: errors to the console, the rest dropped.
- 2026-12-26 (owner): the aim is an NE2000 compatible network card of his own some day; ARP and Ethernet are not left out.
- 2026-12-25 (owner): first ZEUS only (`src/zeus/uts`); WEGA after 262 has come in by a merge.
- 2026-12-25 (owner): 1 MB of memory is the default machine and should work with the network (his own has 4 MB).
- 2026-12-25 (owner): the kernel need not stay byte-identical (3.3 gives that up anyway), but what the network changes in shared parts of the kernel stands under `#ifdef` (`INET`).

## Not part of it

- The hardware of the network card and its driver (later, an increment of its own), NFS, the r-commands, mail over TCP, a name server.
- Everything of 3.21 and 3.3 (`zeus321`): the bugs, the shipped compilers, one `sys`.

## Log

- 2026-12-26: `concepts/network.md` and its pictures compared with the sources and corrected; found: `adb` does not know the longer core file.
- 2026-12-26: the network is a package of its own on both systems (ZEUS: `net` of `/etc/package`; WEGA: floppies net1, net2); without it `rc_csh` and `sysgen` know nothing of it. `mktape.py --changed` kept the rest of the last block of 3.21 for a file of another size: mended.
- 2026-12-26: the programs of the network are in `/z/bin` on both systems (owner), PATH where it was missing.
- 2026-12-26: `/` of ZEUS has 8000 blocks, the manual pages are packed, the modules of the kernel are in `/z/net` ("Room for the network on the disk"); this replaces the larger `/usr` of 1903c0dea.
- 2026-12-26: both systems have booted with the network in MAME; SLIP and CSLIP to Linux and to each other ("What has run in MAME").
- 2026-12-26: both systems, CSLIP, `sysgen`, library, programs and start-up; TCP/IP has run under the emulator ("The first system").
- 2026-12-26: the kernel with the network compiles and links ("The first kernel"); the concept is paused.
- 2026-12-26: step 9 done: SLIP as the second line discipline, the way of a packet from an NE2000 through `netproc`, wishes for the card.
- 2026-12-26: step 8 done: the input of the network as a kernel process, as a stack of its own is not possible; the stack grows from 12 to 14 clicks.
- 2026-12-26: step 7 done: the pty driver of BSD on our terminal code; what `login` and `telnetd` need.
- 2026-12-26: step 6 done: `select` of BSD; new for it `untimeout`, `selwakeup`, a column in `cdevsw`.
- 2026-12-26: the base changed from patch level 431 to 500 (owner): all units compile, 612 bytes of text less; steps 2 and 3 brought up to date.
- 2026-12-26: step 5 done: sockets in `struct file`, eight places in `sys2.c`, `sys3.c`, `fio.c`, `lock.c`.
- 2026-12-26: step 4 done: the calls of the network from 128 on in a table of their own, the signals as in the kernel of 2.11BSD.
- 2026-12-26: step 3 done: what is taken, file by file; near to 2.11BSD, about 20 lines of 12077 to change.
- 2026-12-26: ARP and Ethernet taken in (owner): 3238 bytes of text more.
- 2026-12-26: step 2 done: 61676 bytes of text, compiled with the shipped `scc`; what cpp, the compiler and the segmented addresses ask for.
- 2026-12-25: step 1 done: segments 10 to 13 for the network, 1 MB is enough; the kernel stack is a question for steps 2 and 8.
- 2026-12-25: planned; the branch and the worktree made (8dcc31e68).
