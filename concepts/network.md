# The network of 2.11BSD in the kernel of ZEUS and WEGA

How the network part of the 2.11BSD kernel is joined to our kernel, and why it is done this way. For people and for AI.

**State:** built, for ZEUS and WEGA. Both have run with it in MAME (SLIP and CSLIP to Linux and to each other), not yet on a real machine. The text says how it is; what is only planned or estimated is marked. The base is 2.11BSD, patch
level 500. Compared with the sources 2026-12-26. Measurements and the way to each decision are in `host/increments/400-network.md`.

| Part | Question | State |
|---|---|---|
| [1 Introduction](#1-introduction) | What is the goal, what is left out, which words are needed? | accepted 2026-12-26 |
| [2 Black box](#2-black-box) | What can the system do, seen from outside? | accepted 2026-12-26 |
| [3 BSD and ours](#3-bsd-and-ours) | Where is the network joined to the kernel, there and here? | accepted 2026-12-26 |
| [4 Grey box](#4-grey-box) | Which building blocks are there, and where do they touch the old kernel? | accepted 2026-12-26 |
| [5 Sequences](#5-sequences) | What happens, in which order? | accepted 2026-12-26 |
| [6 White box](#6-white-box) | What does each block look like inside? | accepted 2026-12-26 |
| [7 Decisions](#7-decisions) | Why this way, and what was rejected? | accepted 2026-12-26 |
| [8 Performance](#8-performance) | Where does the time go, what is made faster, and what not? | accepted 2026-12-26; 8.4 has the values from MAME, the real machine is to be measured |
| [9 Source tree, test, state](#9-source-tree-test-state) | Where does it stand, how is it built and tested, what is still open? | accepted 2026-12-26 |

Accepted by the owner as a whole, after the comparison with the sources. What is changed in the network later is changed here too.

## 1 Introduction

### 1.1 The goal

ZEUS and WEGA 4.0 can talk to other machines: with the TCP/IP network of 2.11BSD, in the kernel, and the programs that belong to it. The machine is a client (it goes to others) and a server (others come to it).

Four things decide how it is built:

- **Near to 2.11BSD.** The sources stay as they are where that is possible. A later repair or extension of BSD can then be taken over with little work.
- **It fits into 1 MB of memory.** That is the size of the usual machine.
- **The first way out is a serial line** (SLIP), as every machine has one. An Ethernet card, compatible with the NE2000, comes later; the network is ready for it from the start.
- **The system as it was goes on.** Old programs run without a change. What the network adds to the kernel stands under `#ifdef INET`. The network is a package of its own: who does not install it has the system and the kernel as before.

### 1.2 What is not part of it

| Left out | Why, and what there is instead |
|---|---|
| Sockets between programs of one machine (UNIX domain) | Not needed for telnet and ftp; may come later. Pipes do this work |
| Name server (DNS) | Names and addresses stand in the file `/etc/hosts` |
| `rlogin`, `rsh`, `rcp`, NFS, mail over TCP | Not planned; telnet and ftp do the first tasks |
| `syslogd` and log files | The disks are small and slow. `syslog` of the library writes errors to the console, the rest is dropped |
| Encryption | 2.11BSD has none here: telnet and ftp send passwords in the clear. So the machine belongs into a network one trusts |
| Stopping and continuing programs (job control) | The kernel does not have it; the names of the signals exist |

### 1.3 Words

| Word | Meaning |
|---|---|
| IP | Brings single packets from machine to machine. A packet may get lost |
| TCP | Makes a safe connection out of packets: all data arrive, once and in order |
| UDP | Sends single packets without this safety, for short questions and answers |
| ICMP | Messages of the network itself, such as the answer to `ping` |
| ARP | Finds the hardware address that belongs to an IP address, for Ethernet |
| SLIP | The simplest way to send IP packets over a serial line |
| CSLIP | SLIP with compressed heads: 3 to 5 bytes instead of 40 for most packets of TCP |
| Head | The first 40 bytes of a TCP packet: addresses, numbers, checksum. The data come behind it |
| Socket | The end of a connection in a program; read and written as a file |
| Port | Number of a service on a machine: 23 is telnet, 21 is ftp |
| Interface | A way out of the machine: a line with SLIP, the Ethernet card, the way to itself (loopback) |
| mbuf | Small piece of memory (128 bytes) in which the network keeps its data |
| Pseudo terminal | A terminal without a device: at its other end is a program, such as `telnetd` |
| `netproc` | The process of our kernel that handles received packets |
| Line discipline | The part of the terminal driver that decides what becomes of the characters of a line: a normal terminal, or SLIP |
| Click | 256 bytes, the unit in which the kernel counts memory |
| Segment | A piece of address space of the Z8001, up to 64 KB; written in hexadecimal here |

### 1.4 How to read this document

Part 2 shows the machine from outside, part 3 what we do otherwise than BSD. That is enough to understand the idea. Parts 4 to 6 go inside, step by step; part 6 can be read block by block.
Part 7 says why it is so and what was rejected, part 8 looks at the performance. Names of functions and files are those of the sources, so that they can be searched.

## 2 Black box

### 2.1 The picture

![Block diagram: the machine seen from outside](network/black_box.svg)

### 2.2 What a user can do

| Task | Program |
|---|---|
| Work on another machine | `telnet` |
| Fetch and send files | `ftp` |
| See whether a machine answers | `ping` |
| Log in here from outside | `telnetd`, then `login` and the shell as at every terminal |
| Fetch and leave files here from outside | `ftpd` |

All of these are new and stand in `/z/bin`. A user from outside works as one at a terminal of the machine, with `vi` and `^C`; `who` shows them under a terminal such as `ttyp0`. The system knows the size of their window, but `vi` does not ask for it yet.

### 2.3 What the administrator does

| Task | With |
|---|---|
| Install the network | ZEUS: the package `net` of `/etc/package`; WEGA: the floppies `net1` and `net2` |
| Make a kernel with the network | `sysgen`. It asks for the network when the package is there, and makes the kernel in `/z/net`; from there it is copied to `/` |
| Say what is started with the system | `/etc/netstart`. At its head stand the line, its speed, SLIP or CSLIP, the addresses, and whether `inetd` runs. It calls the next three programs |
| Turn a serial line into a network line | `slattach`; the line must have no `getty` (`/etc/inittab`) |
| Choose SLIP or CSLIP for this line | `slattach` without an option: SLIP; with `-c`: CSLIP. Both ends of the line must use the same |
| Give the machine its address | `ifconfig` |
| Say where packets go | `route` |
| Look at connections, lines and errors | `netstat`; with Ethernet also `arp` |
| Say which services there are | `/etc/inetd.conf`. `inetd` waits for all of them and starts the program when somebody comes |
| Name other machines | `/etc/hosts` |
| Keep users away from ftp | `/etc/ftpusers`. The super-user stands in it: login by telnet is allowed, ftp not |

### 2.4 What a program gets

The calls of 2.11BSD, with its names, arguments and headers, so that programs written for it can be compiled:

- **Sockets:** `socket`, `bind`, `listen`, `accept`, `connect`, `shutdown`, `send`, `recv` and their relatives, `setsockopt`, `getsockname` ...; `read`, `write`, `close` and `ioctl` as for a file.
- **Waiting for several files at once:** `select`, for sockets, terminals, pipes and pseudo terminals.
- **The signals of BSD:** `sigvec`, `sigblock`, `sigpause` ... `signal` of the network library is that of BSD too (the handler stays); that of the C library keeps its meaning.
- **The library:** `gethostbyname`, `getservbyname`, `inet_addr` ...

Segmented and nonsegmented programs can use them. Only `sendmsg`, `recvmsg` and the list of interfaces (`SIOCGIFCONF`) need a segmented program.

### 2.5 Limits

| What | Limit |
|---|---|
| Memory of the machine | 1 MB; with 512 KB there would hardly be room for programs |
| Logins from outside at the same time | 8 |
| Speed of a line with SLIP | 9600 baud; 19200 works without loss, but while it is busy the programs nearly stand still (8.4) |
| Size of a packet with SLIP | 296 bytes sent, up to 1006 received |
| Files and sockets of one process | 40, as today |
| Lines with SLIP | 2 |
| Free places on the disk | ZEUS 20 blocks of `/`, 590 of `/usr`, 1450 of `/z`; to this the new kernel, about 400 blocks of `/` |
| Lines on an ICP card | Not in a kernel with the network for now. SLIP and `select` would not work there anyway, as the source of their driver is missing |

At 9600 baud ZEUS moved about 800 bytes a second by SLIP and 1000 by CSLIP; a `ping` of 84 bytes took 145 to 200 ms, nearly all of it on the line. This is measured in MAME. How much of the CPU a line takes: 8.4. All of it is still
to be measured on a real machine.

## 3 BSD and ours

### 3.1 The idea in short

In 2.11BSD the network is almost a second kernel. The PDP-11 can address only 64 KB of code at a time, so the network was moved into a program of its own, `/netnix`. It runs in another mode of the CPU (supervisor mode), with its own
memory and its own stack. Kernel and network call each other through two small gates, `KScall` and `SKcall`.

The Z8001 has segments, so this split is not needed. Here the network is **a part of the one kernel**, in segments of its own, and the two sides call each other directly. The protocols themselves (sockets, TCP, UDP, IP) stay the code
of BSD. What changes is the edge: the places where the network meets the rest of the kernel.

How to read the pictures: a box is always a building block with its task and its files, never a single call. Thick blue arrows are data, thin black ones calls and signals. The colour says where a block comes from, and each picture
has its legend. They are drawn by `network/figures.py`.

### 3.2 The overview

On the left the programs, on the right the lines to other machines, between them the kernel. The same block stands at the same place in both pictures. A to E is the way of a packet out, 1 to 6 the way of a packet in, both by SLIP.

**2.11BSD**

![Block diagram: the network and the kernel of 2.11BSD](network/blocks_bsd.svg)

**ZEUS and WEGA 4.0**

![Block diagram: the network in the kernel of ZEUS and WEGA 4.0](network/blocks_ours.svg)

What to look at:

- **The frame of the network.** In BSD it is closed, and every way through it is a gate (black square). Here it only shows which code stands in the new segments;
  the calls go straight through. (Variables without a first value lie elsewhere: the linker puts them with those of the kernel, see 4.2.)
- **Who handles received packets.** In BSD `netintr`, started at the end of an interrupt. Here `netproc`, a process of the kernel. Clock and Ethernet card only wake it.
  `netproc` itself is not part of the network: its small loop (`netproc.c`) stands in the segments the kernel had before, and the kernel makes it and gives it the CPU. From there it calls the functions of the network in segments 10 and 11. As every process it has
  a stack of its own.
- **Queues.** Received packets wait in one input queue for IP, whatever interface they come from. Packets to send wait in the output queue of their interface; with SLIP the characters then wait once more in the terminal driver.
  Each socket has a send and a receive buffer.
- **The pseudo terminal** has no tie to the network. Its two users are `telnetd` and the session of the user from outside: what comes from the socket, `telnetd` writes to the pseudo terminal, and the other way round.

### 3.3 A packet comes in

A program (here `telnet`) waits for data, and a packet arrives by SLIP.

**2.11BSD**

![Sequence diagram: a packet comes in, 2.11BSD](network/packet_in_bsd.svg)

**ZEUS and WEGA 4.0**

![Sequence diagram: a packet comes in, ZEUS and WEGA 4.0](network/packet_in_ours.svg)

Up to the input queue all happens in the interrupt, so it must be short. The queue cuts the way in two: behind it the work goes on with interrupts allowed. The difference is only who does this work, and when. When the queue is full
(15 packets), the packet is dropped, and TCP on the other side sends it again.

### 3.4 A packet goes out

![Sequence diagram: a packet goes out, ZEUS and WEGA 4.0](network/packet_out.svg)

In 2.11BSD the way is the same; there `sosend` and the characters for the terminal driver go through the gates, the interrupt of the line calls `slstart` itself (why not here: 6.8), and the confirmation is handled by `netintr`.

The program itself does the work down to the output queue, inside its `write`. It does not wait until the packet is sent, only when the send buffer is full. The data stay in the send buffer until the other side has confirmed them.
With Ethernet the card takes the place of terminal driver and serial line.

### 3.5 A socket is a file

A program reads and writes a socket as a file, by its number. So the kernel must know behind each number what is there.

![Class diagram: struct file and the socket](network/file_socket.svg)

BSD finds the functions for a kind of file in a table (`Fops`). Here the few functions that use a file test `f_type` (0: a file with an inode, 2: a socket): with two kinds that is smaller, and the way of normal files stays as it is.

### 3.6 All places where network and kernel meet

| Block | 2.11BSD | Ours | Why different |
|---|---|---|---|
| System calls: `socket`, `connect` ... | Entries in the one table `sysent`; `uipc_syscalls.c` belongs to the kernel and calls the network through `KScall` | A second table from number 128 on (`netsys.c`); one argument, the address of the argument list. `uipc_syscalls.c` stays | Our calls take at most 6 words, `sendto` needs 9. The old numbers stay free for ZEUS |
| System calls: files | `Fops`, a table of functions for each kind of file | A field `f_type` in `struct file`, and a test at the few places that use a file | See 3.5 |
| System calls: `select` | Asks files through `Fops`, devices through `cdevsw` | After the code of BSD (`select.c`); asks sockets directly, devices through a new column in `cdevsw` | ZEUS has no `select` |
| Services of the kernel | Macros in `net_mac.h` make a `SKcall` of each | The same macros, now a direct call | One address space. As the macros keep their names, the BSD files do not change |
| Clock | Calls the timers of the network through `KScall`, at low priority | Only notes the call and wakes `netproc`, which runs the timer | Our `timeout` runs with interrupts off; TCP may send from a timer, and serial characters would be lost |
| `netintr`, `netproc` | Software interrupt at the end of an interrupt, on the stack of the network | A process of the kernel | The Z8001 has no software interrupt, and our C compiler allows no second stack |
| Terminal driver, SLIP | Line discipline 4 | Line discipline 1, with a small file of ours between the two | Nearly the same; arguments and the names of the states differ |
| Ethernet card | Its interrupt goes straight into the network, which fetches the packet at once | Its interrupt only wakes `netproc`, which fetches the packet | A long copy inside the interrupt would lose serial characters |
| Pseudo terminal | A driver of the kernel | The same, written anew on our terminal code, with the names of BSD | The terminal code of ZEUS is that of System III |

Two more things are no blocks:

- **The start.** BSD loads the file `/netnix` and calls `netstart` in it; without the file it runs without a network. Here the network is linked into the kernel; `main` calls `netstart` and makes `netproc`.
  (The start file `/etc/netstart` has the same name, but is another thing: 5.1.)
- **The protection of data that two sides use.** BSD has priority levels: `splnet` holds off the network, `splimp` the devices too. Here there are only two, interrupts on and off: `splimp` turns them off, `splnet` does nothing (3.7).

### 3.7 The three great differences

| | 2.11BSD | ZEUS and WEGA 4.0 |
|---|---|---|
| **1. Where the network is** | **A program of its own**, `/netnix`, beside the kernel | **A part of the one kernel**, in segments of its own |
| How the two sides call each other | Through the gates `KScall` and `SKcall`; data are copied between two address spaces | Directly |
| A fault in the network | Is kept away from the kernel to some degree by the two modes of the CPU | Can hit any part of the kernel: the price of the simple way |
| **2. Who handles received packets** | **A software interrupt**, `netintr` | **A process of the kernel**, `netproc` |
| When it runs | At the end of an interrupt, when no other interrupt is open and the kernel is not protected by a level | Before every program, but a running system call first ends or sleeps |
| Timers of the protocols | The clock calls them at low priority | `netproc` runs them too |
| Terminals and disks meanwhile | Go on, their level is higher | Go on, the interrupts stay on |
| In a flood of packets | The programs hardly run | After 16 packets `netproc` lets a program run |
| **3. How shared data are protected** | **Priority levels** of the CPU | **Interrupts on or off**, nothing between |
| Against the network's input: `splnet` | Raises the level, so `netintr` waits | Does nothing: `netproc` can only run when the system call has ended or sleeps, and there BSD opens the way too |
| Against the devices: `splimp` | Raises the level further | Turns the interrupts off, for the short work on queues and mbufs |

### 3.8 What stays the same

- The protocols and the sockets: files, names and logic are those of BSD, so that later patches fit.
- The interface to the programs: the calls, their arguments and structures. The programs of BSD needed few changes, under `#ifdef Z8000`; only `telnetd` has some more, for the terminal and for `utmp`.
- The way of a packet: interface, input queue, IP, TCP or UDP, socket.
- The macros at the edge (`net_mac.h`): what is behind them is ours, their names are not.

Not taken are the sockets of the UNIX domain, and the protocols NS (Xerox) and IMP.

## 4 Grey box

Part 3 showed the network as a few blocks. Here it is opened one step: which blocks there are, where they lie in memory, who runs them, how they talk to each other, and what changes in the kernel as it was.
How a block looks inside comes in part 6.

### 4.1 The blocks

![Block diagram: the network opened one step](network/inside.svg)

| Block | Task | Source | Code, bytes |
|---|---|---|---|
| Sockets, mbufs | The part all protocols share: connections with their buffers; the memory for all data | BSD; `mbuf.h` changed for segmented addresses | 18882 |
| TCP | Safe connections: numbers the data, confirms, repeats, slows down | BSD | 14586 |
| IP, ICMP, raw IP | Way of single packets, messages of the network, direct access for `ping` | BSD | 16120 |
| UDP | Single packets for programs | BSD | 2168 |
| Routes, interfaces, loopback | Table of ways, list of interfaces, the way to the machine itself | BSD | 5928 |
| SLIP, CSLIP | Packets on a serial line | BSD (CSLIP: 4.4BSD), with a small file of ours to the terminal driver | 6370 |
| ARP and Ethernet | Hardware address for an IP address; the driver of the card comes later | BSD, the driver will be ours | 2698 |
| The edge | Copying from and to programs, time, checksum (6.15) | ours | 1158 |
| `netproc` | Handles received packets and timers | ours | 570 |
| Pseudo terminal | Terminal for users from outside | written by us after BSD | 3178 |
| System calls, `select`, signals, the piece to the terminal driver | The doors from the kernel as it was (6.12 to 6.14) | ours | 5124 |

The first eight are the network, 67910 bytes, the same for both systems. The last three, 8872 bytes, stand in the segments the kernel had before.

### 4.2 Where it lies in memory

The kernel is one program in several segments. The network gets segments of its own, so the segments it had before do not become too small.

![Memory map: segments of the kernel](network/segments.svg)

The picture shows ZEUS. The segments 10 to 13 are the same for WEGA, whose kernel as it was takes only 0 to 3; `netproc` is in segment 2 of ZEUS and 0 of WEGA. Free are 5 to F, for the kernel, and 14 to 1F, for the network. The mbufs have segment 13 for
themselves, so the way from a piece of data to its mbuf stays a simple rounding of the address, as in BSD.

Segment 12 holds only what has a first value. Tables without one (ARP, the heads of CSLIP, the pseudo terminals) go to the variables of the kernel, as our linker can place only the mbufs on their own.

What this means for a machine with 1 MB:

| Bytes | ZEUS | WEGA |
|---|---|---|
| Kernel without the network, with the first process | 253184 | about 171600 (3.1) |
| Kernel with the network, with the first process | 386560 | 313344 |
| Left for programs | 662016 (without the network 795392) | 735232 (without about 877000) |

These are kernels with all drivers of disks and tapes; calculated from their sizes, not read from a running system. Of the 133376 bytes more of ZEUS 105728 are the segments 10 to 13; the rest is our code, 8 KB for the heads of CSLIP, and more blocks for characters.
`netproc` takes the 3584 bytes of a process without a program, and every process 512 bytes more than before (4.3), about 10 KB with 20 processes.

### 4.3 Who runs the code

The code of the network has no life of its own; there are three occasions on which it runs:

| | In a system call | In `netproc` | In an interrupt |
|---|---|---|---|
| Who | The process of the program | The process of the kernel | Whatever process runs just then |
| Does | Connects, sends down to the output queue, fetches received data | Handles received packets, confirms, sends again; timers; gives a SLIP line its next packet | SLIP: collects characters, puts a packet into the input queue; asks `netproc` for the next one to send. Ethernet: only wakes `netproc` |
| May sleep | Yes, to wait for data or room | Only when there is nothing to do | Never |
| Is interrupted by | Devices | Devices | Other devices |

System call and `netproc` never run at the same time, as the kernel takes the CPU from no process inside the kernel. So only the interrupts need protection (`splimp`): input queue, output queues and the list of free mbufs.

All three use the kernel stack of the process that runs. It lies behind `struct user` in the same piece of memory, and this piece grows by 512 bytes for each process:

![Memory map: struct user and kernel stack, today and with the network](network/stack.svg)

- `struct user` grows by about 200 bytes, for the signals of BSD and the arguments of the new calls.
- The deepest system call needs more than twice as much stack, as `sendto` goes through all blocks down to the line.
- Interrupts need as much as today: the handling of packets is not on top of them, it is in `netproc`.

How deep it really goes was measured with a test kernel in MAME, under load: 8 logins, two ftp with 5 logins, disk, floods of packets, and on ZEUS forwarding:

| | ZEUS | WEGA |
|---|---|---|
| Room for the stack behind `struct user` | 1878 bytes | 1878 bytes |
| Deepest use by a system call, with the interrupts that came just then | 1020 | 1034 |
| Interrupts alone, over a program that only calculates | 326 | 376 |
| Left, if both met at their deepest | 532 | 468 |

Without the 512 bytes more there would be nothing left in the worst case. So the size stays.

### 4.4 How the blocks talk to each other

These are the functions of BSD; only the places marked with a star are ours.

| From | To | Through |
|---|---|---|
| System calls | Sockets | `socreate`, `soconnect`, `soaccept` ..., `sosend`, `soreceive`, `soo_ioctl`, `soo_select`, `soclose` |
| Sockets | TCP, UDP, raw IP | `pr_usrreq`, one function for each protocol, with a number for what is wanted (connect, send, close ...) |
| TCP, UDP, raw IP, ICMP | IP | `ip_output` |
| IP | Interfaces | `if_output` of the interface: `sloutput`, `looutput`, later that of the card |
| Terminal driver | SLIP | `l_input` (a character has come) \* |
| Terminal driver | `netproc` | `l_start` (room for the next packet), `netsched`, which wakes it \* |
| `netproc` | SLIP | `slrun`, which calls `slstart` for each line \* |
| SLIP | Terminal driver | The output queue of the terminal |
| Interfaces | Input queue | `IF_ENQUEUE`, then `schednetisr`, here a macro for `netsched` \* |
| `netproc` | IP, raw IP | `ipintr`, `rawintr` \* |
| `netproc` | TCP, interfaces, ARP | `pfslowtimo` (twice a second), `pffasttimo` (five times), `if_slowtimo` (each second), `arptimer` (each minute) \* |
| IP | TCP, UDP, raw IP, ICMP | `pr_input` of the protocol |
| TCP, UDP | Sockets | `sbappend` (data have come), `soisconnected`, `sorwakeup`, `sowwakeup` |
| Sockets | Kernel | `sleep`, `wakeup`, `selwakeup`, `psignal`, through the macros of `net_mac.h` \* |

### 4.5 What changes in the kernel as it was

All of it stands under `#ifdef INET`. Without it the kernel is the same as before, byte for byte. The lines are those added, for ZEUS; WEGA has about the same (`siok.c`, `conf.c` and `wpar.c` in the place of `sio.c`, `conf1.c` and `z.c`).

| Files | Change | Lines |
|---|---|---|
| `trap.c`, `machdep.c` | System calls from 128 on go to the table in `netsys.c`; a handler of BSD finds the old mask on the stack | 35 |
| `file.h`, `fio.c`, `sys2.c`, `sys3.c`, `lock.c` | `f_type`; a test for a socket in `read`, `write`, `seek`, `close`, `fstat`, `ioctl`, `fcntl` and the locks | 78 |
| `conf.h`, `conf1.c` | Column `d_select` for all devices, two devices for the pseudo terminal, SLIP as line discipline 1 | 58 |
| `bio.c` | The search for buffers to be written (`sync`) with interrupts on (8.4) | 8 |
| `tty.c`, `tt0.c`, `sio.c`, `sys.c`, `tty.h`, `ioctl.h` | `select`, reading and writing without waiting, size of the window, changing the line discipline, `l_start` | 114 |
| `pipe.c`, `rdwri.c` | `select` for pipes, reading and writing without waiting | 24 |
| `slp.c`, `subr.c` | `selwakeup` wakes one process only; `untimeout` takes back a timer | 68 |
| `sig.c`, `signal.h`, `user.h`, `proc.h`; `sys1.c`, `sys4.c` | Signals of BSD: masks, handlers that stay, 32 instead of 20; what `fork`, `exec` and `signal` do with them | 110 |
| `main.c` | Starts the network, makes `netproc` | 9 |
| `param.h` | Kernel stack larger: `USIZE` 14, `_u` from F200 on; `mch.s` gets the new values when it is built (`sed` in the Makefile) | 8 |
| `z.c` | Size of the longer entries of the tables; at least 200 blocks for characters | 14 |

The number of mbufs is in `mbuf.h`, as in BSD, that of the pseudo terminals in `tty_pty.c`.

Not touched are the file system on the disks, the drivers of disks and tapes, swapping, and the way of an interrupt (`event.s`). `boot` of WEGA had to change: it lay where the longer kernel is loaded, and now goes to 070000 when there is memory.

Four programs read tables of the kernel whose entries are longer with the network: `ps`, `pstat`, `killall`, and `crash` of ZEUS. They look for the name `_netoff` in the kernel and so work with both kinds. `adb` does not yet: a core file written by a kernel with the
network begins with 3584 bytes for `struct user` and stack, `adb` expects 3072; with a running program it looks for the registers at the old place (issue #758).

### 4.6 What is written anew

In `src/common/uts/net`, for both systems, in the segments the kernel had before:

| File | What | Why not from BSD | Lines |
|---|---|---|---|
| `tty_pty.c` | Pseudo terminal | Our terminal code is that of System III | 514 |
| `ttynet.c` | `select` and new `ioctl` commands for terminals; the piece between SLIP and terminal driver | Other order of the arguments, other names of the states | 395 |
| `netsys.c` | The table of the new system calls; `ioctl`, `fstat` for a socket; `wait3`, `seteuid`, `setegid` | Our way of system calls | 275 |
| `select.c` | `select`, with devices, pipes and sockets | Ours has no `Fops` | 210 |
| `netproc.c` | `netproc`, timers, time | No software interrupt here | 154 |
| `slfast.s` | The short way of the characters of a SLIP line: received ones from the interrupt straight into the packet, those to be sent straight from the output queue (8.4); PLZ/ASM | Belongs to our serial drivers | 334 |
| `sigbsd.c` | `sigaction` and its relatives | The rest of the signals is that of System III | 134 |

In `src/common/uts/bsd/machine`, beside the files of BSD:

| File | What | Why not from BSD | Lines |
|---|---|---|---|
| `netsub.c` | Start of the network; copying from and to programs; `read` and `write` of a socket | Stands in other places there, or in assembler | 188 |
| `netasm.s` | Checksum of IP (`in_cksum`), looking for a character, `splnet` | Assembler of the PDP-11 | 184 |
| `net_mac.h` | The macros of the edge | There gates between two programs, here direct calls | 47 |
| `names.h` | Short names | Our linker tells names apart by 7 characters only | 41 |

The files of BSD themselves are nearly unchanged; what differs stands under `#ifdef Z8000`. `login` has one small change: for a user from outside it leaves the type of the terminal that `telnetd` has asked for.

## 5 Sequences

How the blocks work together, in the order of time. How a single packet comes in and goes out is in 3.3 and 3.4; here these ways are drawn short ("IP and SLIP"). On the left of each picture stands which process does the work.

### 5.1 The start of the system

![Sequence diagram: the start of the system](network/start.svg)

- The kernel prepares the network, but no line is in use yet: only the start files give the machine its addresses. `/etc/rc_csh` calls `/etc/netstart` when it is there; this one does all the rest.
- `/etc/netstart` does nothing on a kernel without the network, and says so when `/z` with the programs is not mounted. It also makes the devices of the pseudo terminals when they are missing.
- `init` stays process 1. `netproc` is process 2; it is never moved to the disk and does not end.
- The program `slattach` turns a serial line into a SLIP line and stays there as a process, as the line would fall back to a normal terminal when it ends. It has a process group of its own, whose terminal is the line; otherwise it would die with the shell of the start files.
- What the machine sends to its own address of the line goes over `lo0`; `netstart` enters this way.
- `lo0` is the way of the machine to itself. With it all can be tested without a second machine.

### 5.2 A program opens a connection

![Sequence diagram: a program opens a connection](network/connect.svg)

Three packets make a connection: each side says that it wants one, and confirms the wish of the other. The first two calls into the kernel are done by the program; the answer is handled by `netproc`, which then wakes the program.

What can go differently:

| What happens | `connect` ends with |
|---|---|
| Nobody waits at this port on the other machine: it refuses at once | `ECONNREFUSED` |
| No answer: the request is repeated, after 75 seconds it is given up | `ETIMEDOUT` |
| There is no way to this machine | `ENETUNREACH`, at once |
| A signal comes, such as `^C` | `EINTR` |

### 5.3 A program waits for several files

`telnetd` must listen to two sides: to the user (socket) and to the programs of the user (pseudo terminal). It does not know which one has something next.

![Sequence diagram: select](network/select.svg)

- Each file notes who is waiting. When data come, only this process is woken, not all that wait in `select`. So it is in
  BSD; our kernel needs a small addition for it.
- After waking, `select` looks at all files once more: only this second look decides what is ready.
- With a time limit, `timeout` wakes the process at the end of it. If data come before, this timer is taken back.

### 5.4 A packet gets lost

![Sequence diagram: a packet gets lost and is sent again](network/repeat.svg)

- The data stay in the send buffer until they are confirmed. So TCP can send them again without the program noticing anything.
- How long TCP waits, it learns from the time the confirmations take, at least one second. Each further try waits twice as long, at most 64 seconds. After 12 tries without an answer the connection ends, and the program gets `ETIMEDOUT`.
- After a loss TCP sends less at a time and grows again slowly. So a line that is too full gets free.
- If only the confirmation was lost, the data come twice; the other side sees by the numbers that it has them already.

### 5.5 A user from outside logs in

![Sequence diagram: login by telnet](network/login.svg)

- One `inetd` waits for all services. A service that nobody uses costs only the memory of its socket, not a process.
- `telnetd` knows nothing of the network: `inetd` gives it the connection as file 0, 1 and 2.
- The new process opens the slave once more, after `setpgrp`. Only so the pseudo terminal becomes the terminal of the session, and `^C` reaches the right programs. This differs from BSD.
- `init` does not know this terminal, so `telnetd` makes its entry in `utmp`; `login` writes the name of the user into it. The type of the terminal comes to `login` as `TERM`.
- When all 8 pseudo terminals are in use, `telnetd` says so and ends the connection.
- When the line breaks instead, `telnetd` ends, and the programs of the session get `SIGHUP`, as at a line that loses its carrier.

### 5.6 One key in this session

![Sequence diagram: one key](network/key.svg)

This is the most frequent case, and the most expensive for its size: for one character two packets go over the line, and the CPU changes between `netproc` and `telnetd`. With SLIP and 9600 baud both packets
together take about a tenth of a second on the line (40 bytes of heads and 1 byte of data each). How fast it feels on the real machine is still to be measured.
What can be done about it is in part 8.

## 6 White box

Each block from inside: its task, its data, how it works, and what is different from BSD. Every chapter can be read alone. 6.1 to 6.9 are the blocks that come from BSD, nearly unchanged; 6.10 to 6.15 are what is ours:
`netproc`, pseudo terminal, `select`, signals, system calls and the edge between network and kernel.

### 6.1 The data of a connection

![Class diagram: what belongs to a connection by TCP](network/connection.svg)

- The **socket** is the side of the program: state, buffers, and which protocol it uses.
- **inpcb** says who talks to whom: address and port here, address and port there. By these four numbers a received packet finds its connection.
- **tcpcb** is the memory of TCP: what was sent, what is confirmed, which timers run. UDP has none.
- **protosw** is the table of the protocols. Only through it do the sockets know TCP or UDP. So a new protocol needs a new row, not a change of the sockets.
- The **way** (`rtentry`) is looked up once and kept, so not every packet has to search.

Socket, inpcb, tcpcb and the ways are not in tables of a fixed size: each takes one mbuf, and gives it back at the end. The largest, tcpcb, has 106 bytes; 114 fit. The number of connections is limited only by the mbufs.

### 6.2 Sockets

| | |
|---|---|
| Task | What all protocols have in common: making and closing a connection, the two buffers, waiting |
| Files | `uipc_syscalls.c` (system calls), `uipc_socket.c` (work for the program), `uipc_socket2.c` (buffers, waking), `sys_socket.c` (the socket as a file), `uipc_domain.c` (list of the protocols) |
| Called by | The system calls; TCP and UDP when something has come |

**The buffers.** Each socket has one for sending and one for receiving:

| | Send | Receive |
|---|---|---|
| TCP | 4096 bytes | 4096 bytes |
| UDP | 2048: the largest packet | about 4 KB |

- A program that writes faster than the line sleeps when the send buffer is full. A program that reads sleeps when the receive buffer is empty.
- Two things are counted: the bytes of data, and the memory they take (at most twice as much). So a thousand packets of one byte cannot use up the mbufs.
- TCP tells the other side how much room is left in the receive buffer. So nobody sends more than fits, also when the program here does not read.

**Waiting for connections.** A socket after `listen` never carries data. It has two queues: `so_q0` for connections that are just being made, `so_q` for those that are ready. `accept` takes the first one from `so_q`. When both together are full (about one and a
half times the number given to `listen`, which is at most 5), further requests are dropped; the other machine asks again by itself.

**Closing.** `close` comes back at once. The socket lives on without a file until TCP has sent the rest and the other side has confirmed the end.

**Different from BSD:**

- What serves only the UNIX domain is left out.
- Two calls through `pr_usrreq` gave an `int` where a pointer is expected. On the PDP-11 both are the same, here not; they are corrected.
- Waking, sleeping and signals go through the macros of BSD, which call our kernel directly.

### 6.3 mbufs

| | |
|---|---|
| Task | The memory for all data of the network: packets, connections, ways |
| Files | `uipc_mbuf.c`, `mbuf.h` |
| Called by | All blocks of the network, also from interrupts |

![Memory layout: one mbuf in BSD and ours](network/mbuf.svg)

An mbuf always has 128 bytes. Our pointers are twice as long, so 4 bytes less are left for data. `m_off` says where in it the data begin. So a head can be put in front or taken away without moving the data: from the socket down to SLIP
nothing is copied only because a head is added.

Longer data are chained. For large pieces there are clusters of 1024 bytes:

![Object diagram: two packets in a receive buffer](network/chain.svg)

**How much there is.** BSD has 170 mbufs and 12 clusters, about 34 KB. Where they go (estimated):

| Use | mbufs |
|---|---|
| A service waiting by TCP, such as telnet or ftp in `inetd` | 3 |
| A connection by TCP | 4: socket, inpcb, tcpcb, prepared head |
| 8 logins by telnet, without data | 32 |
| A full receive buffer of 4096 bytes, from packets of 256 bytes | about 48 |

So three programs that do not read can take most of what is free. BSD lives with the same number; we have kept it (`NMBUFS`, `NMBCLUSTERS` in `mbuf.h`), and segment 13 has room for more.

Measured in MAME: 41 of 170 mbufs in use with 6 logins that all write, 51 in a flood of packets, never a request denied, and none lost afterwards. Of the 200 blocks for the characters of the terminals 57 were in use at most with 8 logins. Both numbers are enough.

**When there are none left:**

- A program sleeps until one comes back.
- An interrupt and `netproc` never wait: the packet is dropped and counted. TCP sends it again.
- Before a program goes to sleep, IP gives back the parts of packets that are not complete.

**Different from BSD:**

- The macros that calculate with addresses (`mtod`, `dtom` ...) are written for segments. `dtom` finds the mbuf that belongs to a piece of data by rounding the address down to 128. This is right only because all mbufs lie in one segment; for that they are `static`, or the linker could not place them there.
- In BSD the network's input may clean up the memory too, but no interrupt of a device; it tells them apart by the level of the CPU. We have no levels, and the receiver of SLIP runs with interrupts on. So here only a program that may wait
  cleans up; all others drop the packet at once.

### 6.4 TCP

| | |
|---|---|
| Task | A safe connection: all data, once, in the right order |
| Files | `tcp_input.c` (received), `tcp_output.c` (sending), `tcp_timer.c`, `tcp_usrreq.c` (from the socket), `tcp_subr.c` |
| Called by | Sockets (`tcp_usrreq`), IP (`tcp_input`), timers |

![State diagram: a connection by TCP](network/tcp_states.svg)

`netstat` shows these names. What they mean in practice:

- Many connections in **CLOSE_WAIT**: a program here does not close. That is a fault of the program.
- **TIME_WAIT** is normal: for 60 seconds late packets of the old connection are caught. It costs its mbufs that long.
- **FIN_WAIT_2** ends after 30 seconds, when the other side never closes. That is new in patch 500 and matters for a server with little memory.

**Sending** (`tcp_output`). It is called when the program has written, when something was confirmed and when a timer has run out. It decides each time whether a packet is worth it:

- A full packet goes at once (256 bytes of data with SLIP).
- Less goes at once if nothing is still unconfirmed; otherwise it waits for the confirmation and collects. So quick typing makes fewer packets.
- Never more than the other side has room for, and never more than the line has taken so far without a loss.

**Receiving** (`tcp_input`). Find the connection, check, take the confirmation into account, hand over the data. A packet that comes too early is kept until the gap is filled.

**The four timers** of each connection, counted twice a second:

| Timer | Does |
|---|---|
| Repeat | Sends again what was not confirmed (5.4) |
| Ask | The other side has no room: asks from time to time whether there is some again, from 5 to 60 seconds apart |
| Alive | Gives up after 75 seconds while connecting. Later only if the program wants it: after two hours of silence, asks whether the other side is still there |
| End | Waits in TIME_WAIT and FIN_WAIT_2 |

**Different from BSD:** the filler bytes for the PDP-11 in the heads (`ih_pad`), one cast between pointer and number, short names for the linker. The logic is not touched.

### 6.5 IP, ICMP, raw IP

| | |
|---|---|
| Task | Single packets: to the right interface, to the right protocol |
| Files | `ip_input.c`, `ip_output.c`, `ip_icmp.c`, `raw_ip.c`, `in.c` (addresses), `in_pcb.c` (who talks to whom), `in_proto.c` (table of the protocols) |
| Called by | `netproc` (`ipintr`), TCP, UDP and raw IP (`ip_output`) |

**A received packet** (`ipintr`), one after the other until the queue is empty:

1. Check the head: length and checksum. If it is wrong, drop the packet.
2. Is it for one of our addresses? If not, pass it on or drop it.
3. Is it only a part of a packet? Then keep it until all parts are there, at most 30 seconds.
4. Give it to the protocol named in the head: TCP, UDP, ICMP or raw IP.

**A packet to send** (`ip_output`): find the way, fill in the address of the sender, calculate the checksum, give it to the interface. If it is too large for the interface, it is cut into parts. TCP avoids this: it looks first how large a packet the interface takes.

**ICMP** answers `ping`, and tells a connection that its packets do not arrive. **Raw IP** gives a program whole packets; only `ping` needs it, and only the super-user may use it.

**Passing on.** BSD passes on packets for others, for example from one SLIP line to another. We keep that. In BSD the administrator can switch it and similar values at run time (`sysctl`); our kernel has no such call, so they are fixed when the kernel is built.
Tried in MAME with two lines of 9600 baud: 8000 bytes in one direction came through whole, at 560 bytes a second. With data in both directions at once characters are lost now and then; TCP sends them again, and the data were right.

**Different from BSD:** `ipintr` stops after a number of packets that `netproc` gives it (6.10); `raw_init` is called at the start of the network, as in BSD it hangs on the UNIX domain; the functions for `sysctl` are left out; the checksum is ours, in assembler. The Z8001 stores numbers in the order of the network, so the many places that turn bytes cost nothing.

### 6.6 UDP

| | |
|---|---|
| Task | Single packets between programs, without safety |
| Files | `udp_usrreq.c` |
| Called by | Sockets, IP |

The smallest protocol: put a head with the ports in front, or find the socket by the port and lay the packet into its receive buffer, with the address of the sender. If the buffer is full, the packet is dropped. If nobody waits at this port, ICMP says so to
the sender.

None of our programs carries its main traffic by UDP. It is in because the system calls and some services of `inetd` offer it, and because a name server would need it later.

**Different from BSD:** the filler bytes for the PDP-11 and the function for `sysctl` are left out, nothing else.

### 6.7 Ways, interfaces, loopback

| | |
|---|---|
| Task | Which interface leads to which address |
| Files | `route.c`, `if.c`, `af.c`, `if_loop.c`; `raw_cb.c`, `raw_usrreq.c` (the common part of raw sockets) |
| Called by | IP; `ifconfig`, `route` and `netstat` |

**Finding the way** (`rtalloc`), the first that fits:

1. a way to exactly this machine,
2. a way to its network,
3. the way for everything else (`default`).

The usual machine with one SLIP line needs only the third. The administrator enters it with `route`; no program looks for ways by itself.

**An interface** is a structure `ifnet` with a name, the largest packet, an output queue (up to 15 packets, the number of BSD for the PDP-11; elsewhere 50, too many for our mbufs) and functions, above all `if_output`. A new device needs only this structure: that is how the Ethernet card comes in later, without a change above it.

**Loopback** (`lo0`) puts a packet to send straight into the input queue. All above it works as with a real line, and so it is the first thing to be tested.

**Different from BSD:** the timer of the interfaces is called by `netproc`; a new flag of an interface (`IFF_LINK0`) says that a SLIP line uses compressed heads; in the call of the protocol for an `ioctl` the arguments are pointers now (as in 6.2).

### 6.8 SLIP and CSLIP

| | |
|---|---|
| Task | Packets on a serial line: where one ends and the next begins; with CSLIP also shorter heads |
| Files | `if_sl.c`; for CSLIP `slcompress.c` of 4.4BSD; `ttynet.c`, ours, to the terminal driver |
| Called by | IP (`sloutput`), the terminal driver (`slinput`), `netproc` (`slrun`), `slattach` |

![Byte layout: a packet with SLIP and with CSLIP](network/slip_frame.svg)

A serial line knows only single characters. SLIP puts the character C0 behind each packet, that is all. CSLIP uses that the heads of a connection hardly change from packet to packet: both sides remember the last head, and only what is different is sent.

**A line becomes a network line.** `slattach` sets speed, 8 bits and no `^S`/`^Q`, then switches the line discipline from terminal to SLIP. From then on the characters go to SLIP, no longer to a program; `read` and `write` on this line give an error. When
`slattach` ends, the line is a terminal again.

**Receiving** is done in the interrupt, character by character, into a buffer of its own (one cluster for each line). At the end of the packet it is copied into mbufs and put into the input queue. From 512 bytes on it is not copied: the
buffer itself becomes part of the packet, and the line gets a new one.

**Sending.** `sloutput` puts the packet into the output queue of the interface. If the line is idle, `slstart` copies it to the terminal driver at once, which sends it character by character. When only few characters are left there, the next packet must
follow. **This is done by `netproc`, not by the interrupt as in BSD**, for two reasons:

- Copying a packet takes milliseconds. Our interrupt for sending runs with interrupts off, so characters coming in on other lines would be lost.
- `slstart` could then be started twice at the same time, by a system call and by the interrupt, and two packets would be mixed on the line. System call and `netproc` never run at the same time.

At 9600 baud 80 characters are left at this moment, enough for 80 ms. So the line stays busy, unless a system call takes longer.

**CSLIP** needs a table of the last heads: 16 connections for each direction, about 4100 bytes for each line. The memory is there for both lines from the start, also when they use SLIP. If a packet gets lost on the line, the next ones do not fit; the receiver drops them until TCP repeats one, which is sent with its full head. Only TCP
is compressed: `ping` and UDP go as with SLIP.

**Different from BSD:** the line discipline has number 1 (there 4); the detour of the characters over the stack is gone; who calls `slstart`; CSLIP, with the places in `if_sl.c` after 4.4BSD; the
largest packet to send is 296 bytes, not 1006. In `slcompress.c` the numbers of 32 bits are `long`, as an `int` has 16 here.

### 6.9 ARP and Ethernet

| | |
|---|---|
| Task | Packets on an Ethernet; finding the hardware address for an IP address |
| Files | `if_ether.c` (ARP, from BSD), `if_ne.c` (driver, ours, later) |
| Called by | IP (`if_output` of the card), the interrupt of the card, `netproc` |

**ARP.** On an Ethernet each card has an address of 6 bytes. If it is not known yet, ARP asks all machines "who has this IP address?" and keeps the packet meanwhile. The answer goes into a table of 65 entries. One that is not used for 20 minutes is dropped. The
administrator can look at the table and change it with `arp`.

**The driver** comes with the card. What is fixed now, so that all above it need not change:

- The interrupt only wakes `netproc`. It fetches the packets from the memory of the card, which has room for 8 of the largest.
- Sending is done by the process that sends.
- In a flood the card itself drops packets, without work for the CPU.

ARP is in the kernel from the start and is compiled with it, but without a card nobody calls it. It can be tested when MAME has a card.

**Different from BSD:** one function head in ANSI C is written in the old way.

### 6.10 netproc

| | |
|---|---|
| Task | All work of the network that belongs to no program: received packets, timers, the next packet for a line |
| Files | `netproc.c`, ours, in the segments the kernel had before |
| Called by | Nobody. It is woken by the interrupts and the clock |

![Activity diagram: what netproc does](network/netproc.svg)

- **It is a process** as `sched` (process 0): without a program, always in memory, not to be ended by a signal. `ps` shows it.
- **It comes before every program.** When a packet arrives while a program calculates, `netproc` runs at the end of the interrupt. If the kernel is just working for a program, it waits until that is finished or sleeps.
- **Notes.** Whoever has work for it sets a mark and wakes it (`netsched`). As the marks are looked at again before it sleeps, none gets lost.
- **Timers.** The clock only notes that the time of one has come; there is room for 8 at once, the network needs 4.
- **The limit.** After 16 packets it sleeps for a tick of the clock (1/60 second), so that programs can run also in a flood. What comes meanwhile waits in the input queue; when that is full, it is dropped. The number
  (`NETQUOTA`) is a guess that has held: in a flood over `lo0` a program still got a tenth (WEGA) to a third (ZEUS) of the CPU, with the test kernel of 4.3, which makes `netproc` slower. On a serial line it hardly matters, as there the characters take the time, not the packets.

**Different from BSD:** all of it, see 3.7. The functions it calls are those of BSD. The limit needs one change in `ipintr`, which otherwise empties the queue without a stop.

### 6.11 Pseudo terminal

| | |
|---|---|
| Task | A terminal whose line ends at a program |
| Files | `tty_pty.c`, ours after the pattern of BSD. The devices are `/dev/ptyp0` to `7` (master) and `/dev/ttyp0` to `7` (slave) |
| Called by | `telnetd` (master), the session of a user from outside (slave) |

![Block diagram: one pseudo terminal](network/pty.svg)

Between master and slave stands the code every terminal uses. So echo, erasing, `^C`, `stty` and `vi` work as on a serial line, without a change. New are only the two ends.

- **Master.** What `telnetd` writes is treated as if somebody had typed it. What the session writes, `telnetd` reads. With `select` it waits for that.
- **Slave.** Opens and closes as a terminal. It has no speed, no parity and no carrier; "carrier" means here that the master is open.
- **Packet mode.** `telnetd` learns by it that the user has stopped the output or thrown it away (`^C`). Then it drops what it still has itself, and the output stops at once.
- **The end.** When `telnetd` closes the master, the session gets `SIGHUP`, as when a line loses its carrier. What was still to be put out is thrown away, or a program would wait for ever.

Each one takes about 100 bytes. The characters lie in the blocks all terminals share: 100 blocks of 24 characters without the network, at least 200 with it, as 8 busy pseudo terminals could take all of them.

**Different from BSD:** the driver is written on our terminal code. Two special modes are missing that `telnetd` does not use (`TIOCREMOTE`, `TIOCUCNTL`). A slave cannot become a SLIP line. A later patch of BSD must be carried over by hand here.

### 6.12 select

| | |
|---|---|
| Task | Waiting for several files at once, with a time limit |
| Files | `select.c`, ours after BSD (`select`, `selscan`); small additions in the terminal code, pipes, `slp.c`, `subr.c` |
| Called by | `inetd`, `telnetd`, `telnet`, `ftp` |

How it runs is in 5.3. "Ready" means that the next `read` or `write` does not wait:

| File | Ready to read | Ready to write |
|---|---|---|
| Socket | Data are there, the other side has closed, or somebody wants to connect | Room in the send buffer |
| Terminal, slave | A finished line, or a key when the program wants single keys | Few characters wait for output |
| Master | Output of the session is there | Room for input |
| Pipe | Something in it, or nobody writes any more | Room, or nobody reads any more |
| Normal file, directory, disk | Always | Always |

The third set of `select` reports urgent data at a socket and packet mode at a master.

**What our kernel gets for it:**

- **Waking one process.** Our `wakeup` wakes all that sleep on the same thing. In `select` all sleep on the same: each key of one user would wake every `telnetd`, and with little memory fetch them from the disk. `selwakeup` wakes only the one the
  data are for.
- **Taking back a timer** (`untimeout`). Otherwise the table of the timers would fill up.

**Limits:** 64 files in a set (a process has at most 40). A device whose driver has no function of its own always counts as ready. When two processes wait for the same file, all in `select` are woken; that is so in BSD too. Here it is always so for a pipe.

### 6.13 Signals

| | |
|---|---|
| Task | The signals of BSD beside those of today |
| Files | `sig.c`; `sigbsd.c`, ours after `kern_sig2.c` of BSD; in the library `bsdsig.c`, `sigtram.s` |
| Called by | `inetd`, `telnetd`, `ftpd`, `ftp`, `telnet` |

| | Today, `signal` | New, `sigaction`, `sigvec` |
|---|---|---|
| The handler, when a signal comes | Is taken out; the program must set it again | Stays |
| The same signal while the handler runs | Hits the program, usually its end | Waits |
| Holding back signals for a while | Not possible | `sigblock`, `sigprocmask` |

Both ways exist side by side, also in one program: what counts is how the handler was set. A program of today notices nothing.

- **32 signals** instead of 20. The old ones keep their numbers. New are above all `SIGURG` (urgent data) and `SIGWINCH` (other size of the window), both without effect as long as a program does not ask for them. The numbers of the new ones differ from
  BSD; the sources use names.
- **The kernel has four new calls** (`sigaction`, `sigprocmask`, `sigpending`, `sigsuspend`), the library makes the rest of them (`sigvec`, `sigblock`, `sigsetmask`, `sigpause`), as in 2.11BSD. In the library for the programs of the network `signal` is that of BSD: the handler stays. That of the C library is as before.
- `struct proc` has one mask more, the signals held back (`p_sigmask`). What each handler holds back, and which handlers are of the new kind, stands in `struct user`. Both structures have the new fields at the end, so that old programs find the others.
- **Back from a handler:** the kernel lays the old mask below the frame of the handler, and the library gives it back with `sigprocmask`.

**Different from BSD:** a call that a signal interrupts ends with `EINTR`, as always here; BSD starts some of them again. No stopping and continuing of programs.

### 6.14 System calls

| | |
|---|---|
| Task | The door for the programs to the new functions |
| Files | `trap.c`, `machdep.c`; `netsys.c` with the table; behind it `uipc_syscalls.c`; in the library `netcalls.c`, `ioctl.c` |
| Called by | All programs of the network, through the library |

| | Calls of today, 0 to 67 | New calls, from 128 on |
|---|---|---|
| Arguments | In registers, at most 6 words | In the memory of the program; the kernel gets the address of the list and copies it |
| Which ones are pointers | Stands in `scfunc`, a case for each call | Stands in the table, a letter for each argument: `i` an `int`, `l` a `long`, `p` a pointer |
| Number of calls | Free numbers are left for ZEUS | 26, 128 to 153; room for 128 |
| Result when the function gives none | What stood in the register | 0, as the functions of BSD count on it |

The table must know the pointers, as a nonsegmented program has pointers of 2 bytes and a segmented one of 4. The kernel makes 4 of both. After that the list looks exactly as the functions of BSD expect it, and these need no change.

A pointer **inside** a structure is not seen by this table. It gets its segment where the kernel copies (`netuaddr`). That is not enough for `sendmsg`, `recvmsg` and `SIOCGIFCONF`: there the structure itself has another size in a nonsegmented program, so these
need a segmented one.

| New calls | |
|---|---|
| Sockets | `socket`, `bind`, `listen`, `accept`, `connect`, `shutdown`, `socketpair` (always an error, as without the UNIX domain no protocol offers it), `send`, `sendto`, `sendmsg`, `recv`, `recvfrom`, `recvmsg`, `setsockopt`, `getsockopt`, `getsockname`, `getpeername` |
| Waiting | `select` |
| Signals | `sigaction`, `sigprocmask`, `sigpending`, `sigsuspend` |
| Others | `ioctl` for the network, `wait3`, `seteuid`, `setegid` |

**ioctl.** In BSD the number of a command has 32 bits, and its upper half says how much is to be copied, and in which direction. Here the commands in the headers have 16 bits, as before. The library has a table with the size and direction of the commands of the network and gives
the kernel both; all other commands go the old way.

What can be made of existing calls is made by the library: `gettimeofday`, `gethostname`, `writev`, `getwd`, `rename` ... A process has one group only, as in System III; `initgroups` does nothing more.

**Errors.** BSD and System III use the numbers from 35 on for different things. The errors of the network have the numbers 40 to 68 (`neterr.h`); `perror` and `strerror` of the library know their texts.

### 6.15 The edge

The files of BSD call the rest of the kernel only through macros. In 2.11BSD each one leads through a gate; here it is a direct call. The header with them is ours, their names are those of BSD. That is why the files need so few changes.

| Macro | Here |
|---|---|
| `SLEEP`, `WAKEUP`, `SELWAKEUP` | `sleep`, `wakeup`, `selwakeup` |
| `NETPSIGNAL`, `GSIGNAL`, `NETPFIND` | Send signals, find a process |
| `TIMEOUT` | `nettimeo`: our `timeout` with a small function that only notes the call and wakes `netproc` |
| `PUTC`, `B_TO_Q`, `TTSTART` | Characters to the terminal driver |
| `FPFETCH`, `FPFLAGS` | Look into `struct file` |
| `SOCREATE`, `SOSEND`, `SORECEIVE` ... | The other direction: from the system calls to the sockets |
| `splnet`, `splimp`, `splx` | Nothing, interrupts off, state as before (in `param.h`) |

A second header (`names.h`) gives short names to the functions the linker would mix up, as it looks at 7 characters only. It also gives other names where our kernel has a function of the same name with other rules: `copyin`, `copyout`, `bcopy`, `bzero`, `mfree`.
Behind them stand small functions of ours (`netsub.c`, `netasm.s`): `copyin` and `copyout` give back an error number and take also a pointer without a segment, `bcopy` and `bzero` may be called with 0 bytes.

## 7 Decisions

Each table names what was decided, why, and what was rejected. "Owner" means that the owner of the project has decided it; the others follow from these or from the machine. The numbers (D1 ...) are for references. How each one works is said in the chapter named.

### 7.1 The whole

| | Decision | Why | Rejected |
|---|---|---|---|
| D1 | The network of **2.11BSD** (owner) | Written for a machine like ours: `int` of 16 bits, little memory, a C compiler of that time. System III has no network | Later BSDs (4.3, 4.4): larger, and written for an `int` of 32 bits |
| D2 | **Patch level 500** as the base (owner) | The latest. Among others TCP ends connections that hang in FIN_WAIT_2, which counts with little memory | Level 431, which was at hand first |
| D3 | **As near to BSD as possible** (owner) | Later patches can be taken over with little work | Cutting the code down to what we need today: smaller, but each patch would be handwork |
| D4 | **1 MB** of memory must be enough (owner) | The usual machine | 512 KB: about 41 KB would be left for programs |
| D5 | **The same for ZEUS and WEGA** (owner) | One source, one description | A solution for each system |
| D6 | All under **`#ifdef INET`**, and **a package of its own** (owner) | Who has no network keeps kernel, memory and disk as they were | One kernel for all |
| D7 | The machine is a **server too** (owner) | Work on it from a modern machine: telnet and ftp from outside | Only `telnet` and `ftp` to others |

### 7.2 The kernel

| | Decision | Why | Rejected |
|---|---|---|---|
| D8 | The network is **part of the one kernel**, in segments 10 to 13 (3.7, 4.2) | The Z8001 has room for it; the gates of the PDP-11 only cost time | A program of its own like `/netnix` |
| D9 | Received packets are handled by **a process**, `netproc` (owner; 6.10) | There is no software interrupt. A second stack is not possible: the C compiler reads local variables always through the one segment of the stack | Handling them in the interrupt: other lines would lose characters, and each process would need 1024 bytes more of stack, not 512 |
| D10 | `netproc` has **a limit** (owner) | In a flood of packets the programs still run | To empty the queue always, as BSD does |
| D11 | **512 bytes more** of kernel stack for each process (owner; 4.3) | The way of a packet from `sendto` down to the line is deeper than any call before | The old size: about 170 bytes would be missing |
| D12 | `splnet` does nothing, `splimp` turns interrupts off (3.7) | System call and `netproc` never run at the same time | Interrupts off in both: they would be off for long, and characters lost |
| D13 | Mbufs have **a segment for themselves** (6.3) | Finding the mbuf of a piece of data stays a rounding of the address, as in BSD | A pointer in each piece of data: changes in many files |
| D14 | Only a program that may wait **cleans up the mbufs** (6.3) | An interrupt or `netproc` could change a queue somebody is working on | As in BSD, where the level of the CPU tells who may |
| D15 | A **second table of system calls** from 128 on (6.14) | `sendto` needs 9 words, our calls take 6; the old numbers stay free | The free numbers of the old table: too few, and arguments in registers do not suffice |
| D16 | `f_type` and a few tests in `struct file` (3.5) | Two kinds of files only; the way of normal files stays | The table `Fops` of BSD |
| D17 | `select` wakes **one process** (6.12) | Each key of one user would wake every `telnetd`, and fetch them from the disk | Our `wakeup` as it is |
| D18 | **Signals of BSD** in the kernel (owner; 6.13) | `inetd` relies on them; with those of System III a second signal could end it | To imitate them in the library: the gap between signal and handler would stay |
| D19 | No `sysctl` | Our kernel has no such call; the values hardly ever change | A new call only for this |

### 7.3 Lines and packets

| | Decision | Why | Rejected |
|---|---|---|---|
| D20 | **SLIP first** (owner) | Every machine has a serial line, and no hardware must be built | To wait for the card |
| D21 | **ARP and Ethernet are in from the start** (owner) | The aim is a card compatible with the NE2000; so nothing above the driver changes then | To leave them out until the card is there: 2698 bytes saved |
| D22 | SLIP **or CSLIP, for each line** (owner; 8.3) | CSLIP saves most of the line in telnet; some other ends know only SLIP | Only one of them |
| D23 | At most **296 bytes** a packet by SLIP (owner) | A third of a second at 9600 baud. That long a key may have to wait behind a file transfer | 1006 as BSD: a whole second |
| D24 | `netproc` starts the next packet of a line (6.8) | Copying it inside the interrupt would hold up the other lines, and two packets could be mixed | The interrupt itself, as in BSD |
| D25 | The **terminal driver stays in C** (owner; 8.1) | Every terminal depends on it, and it must stay easy to change | Assembler: about four times as fast |

### 7.4 Programs and system

| | Decision | Why | Rejected |
|---|---|---|---|
| D26 | **No sockets of the UNIX domain** for now (owner) | telnet and ftp do not need them; pipes are there | To take them along: code nobody calls |
| D27 | **8 pseudo terminals** (owner) | Each one takes memory for its tables and its characters; 8 users are many for this machine | 16 as in BSD |
| D28 | **No `syslogd`, no log files** (owner) | The disks are small and slow, and files that grow become a problem | `syslogd` of BSD |
| D29 | Programs in **`/z/bin`**, the kernel on `/`, `netstart` in `/etc` (owner) | `/` and `/usr` are nearly full, above all on WEGA, whose layout stands in its handbooks; `/` is always mounted | `/etc` and `/usr/bin`: 10 blocks would be left on `/` of WEGA |
| D30 | A kernel with the network is **made in `/z/net`** (owner) | Making it takes more than 400 blocks for a while, too many for `/usr` | `/usr/sys/conf`, as without the network |
| D31 | On ZEUS `/` gets 2000 blocks of `/tmp`; the layout of WEGA stays (owner) | `/` had 91 blocks free; the start of `/` and with it the `boot` command stay | A larger `/usr`: all numbers behind it would move |
| D32 | **Manual pages stay packed** on the disk (owner) | Saves about 900 blocks of `/usr` on ZEUS | To leave them out |
| D33 | The super-user may log in **by telnet, not by ftp** (owner) | The administrator must be able to work from outside; files can be fetched by a normal user, and BSD keeps the super-user out of ftp too | Both, or neither |
| D34 | **No terminals on an ICP card** in a kernel with the network, for now (owner) | The source of their driver is missing | To make them work with it: only a dummy of the driver is there |
| D35 | Compiler and `cpp` stay as they are for now; the network has **local help** (owner; 9.2) | They are being worked on for 3.3 at the same time | To change them on this branch |
| D36 | The assembler of the network is **PLZ/ASM**, translated by `as` (owner) | Reads better: names, procedures, `if` and `do`, `$IF` for the two systems | The syntax of `cas`, as the older files of ZEUS |

## 8 Performance

The machine is slow for a network: some 4 MHz, and each character of a serial line costs an interrupt. This part says where the time goes, what we do about it, and what we do not. The numbers are counted from compiled code and the clocks of
the instructions, for 4 MHz, not measured. The first measured values are in 8.4.

### 8.1 The rules

1. First it runs, as near to BSD as possible. Then it is measured. Only then something is made faster, and what it brought is measured again.
2. The code stays in C. Assembler only for few small functions with one clear task, which are called often and hardly ever change. The terminal driver stays in C.
3. What makes the files of BSD different from BSD must bring much.

### 8.2 Where the time goes

| Work | Time | How often |
|---|---|---|
| One received character with SLIP, from the interrupt to the packet, all in C (8.4 has the short way) | about 0.6 ms | 960 times a second at 9600 baud: more than half of the CPU while the line is full |
| Checksum of a packet of 296 bytes | 1.3 ms in C, 0.4 ms in assembler | about 3 times a second at 9600 baud |
| The same packet on the line | 300 ms at 9600 baud | |
| One key in a telnet session, there and back | 90 ms on the line; two packets, two or three changes of the process | each key |

So with SLIP the line and the single characters count, and the checksum hardly. With Ethernet it is the other way round: a packet of 1500 bytes is there in about a millisecond, and then checksum and copying count.

### 8.3 What can be done

| Idea | What it brings | Plan and state |
|---|---|---|
| Checksum (`in_cksum`) in assembler | Three times as fast; matters with Ethernet | **Done.** One small function (`netasm.s`); BSD has it in assembler too |
| CSLIP: compressed heads (RFC 1144) | One key: 90 ms on the line become about 15. Fewer characters are less work for the CPU too | **Done.** The administrator chooses it for each line, SLIP stays the normal case. The source comes from 4.4BSD; about 4 KB of memory for each line |
| A shorter way for the received characters of a SLIP line | From the interrupt straight into the packet, past the driver of the terminals | **Done**, in assembler (`slfast.s`, owner), as what costs most is the way into the C code; 8.4 |
| The same for sending | At 19200 baud sending took nearly all of the CPU | **Done**, in `slfast.s` too (owner); 8.4 |
| Better code from the compiler | Everything a little faster, without a change of the sources | **Later**, with the work on the compilers after 3.3 |
| Two output queues for SLIP: short packets of telnet before those of ftp | A key does not wait behind a file transfer. 4.4BSD does it so | **After measuring.** A few lines in `if_sl.c` |
| More characters of output at once from the pseudo terminal | Fewer packets and changes of the process for long output | **After measuring.** Only a number |
| The terminal driver in assembler | The characters four times as fast | **No.** Hard to maintain, and every terminal depends on it |
| Joining socket and pseudo terminal in the kernel, without `telnetd` between | Saves the changes of the process for each key | **No.** Far from BSD; the line counts more |
| Copying (`bcopy`) | Uses the block instructions of the CPU already | Nothing to do |

**SLIP or CSLIP.** Both are the same line discipline and the same file; a flag of the interface says whether the heads are compressed, as in the later BSDs. `slattach -c` sets it, `ifconfig` shows it. Each line has its own, so one line can use SLIP and another
CSLIP. On Linux the other end is `slattach -p slip` or `slattach -p cslip`. If the two ends do not agree, `ping` works, but telnet and ftp hang as soon as
the connection is made: only packets of TCP are compressed, and the first ones of a connection are not. That is the first thing to look at then.

### 8.4 What came of it

Done are the checksum in assembler, CSLIP and the short way of the characters, received and sent. All other ideas of 8.3 are open: they wait for values from a real machine, or for the compiler.

| Measured | SLIP | CSLIP | Where |
|---|---|---|---|
| Characters on the line for 20 KB by TCP | 26866 | 22422 | Kernel objects under the emulator |
| Bytes a second at 9600 baud, ZEUS | about 800 | about 1000 | MAME |
| `ping` with 84 bytes, there and back | 145 to 200 ms | the same: not compressed | MAME |

The line sets the pace, as expected: 960 characters a second is the most at 9600 baud. That CSLIP comes out above it is a mark of MAME, which does not keep exactly to the real time; so its speeds are only a first hint. Not measured is a key in a telnet session, and all of it on a real machine.

**The short way of a received character.** The interrupt of the receiver goes first to `slfast.s`. It asks three things: is the line a SLIP line, is nobody else at work on it, is the character a part of a packet? Then it puts the character into the packet and is done.
Also the escapes of SLIP are done there. Everything else goes the usual way in C, with the character already fetched: the end of a packet, a packet that is too long, errors. The driver of the terminals stays in C as it was, but for a few lines under `INET`.

**The short way of a character to be sent.** The interrupt of the transmitter goes to `slfast.s` too. It takes the next character straight from the output queue and gives it to the SIO. The C code gets only what needs more: the last character of a block of the queue (24 characters), the moment when `netproc` must bring the next packet, and a line in a special state (stopped, waiting for the end of the output).

| | ZEUS | WEGA |
|---|---|---|
| Which lines | Those of the SIOs on the CPU board and the second serial board; not with an ICP kernel nor on the HPCPU, they keep the usual way | All: those of the 16 bit board (`tty4` on) by the interrupt, those of the 8 bit board (`tty0` to `tty3`) behind the coupling of the two boards |
| Characters that come while a finished packet is worked on | Wait in the queue the driver always had | Wait in a queue of our own (`slq`, 64 characters). Without it interrupts would be off while a packet is worked on, about too long for 19200 baud |

**How much of the CPU a line takes.** A program that only counts was run for 10 seconds, first alone, then while a file of 60000 bytes went over the line by ftp (CSLIP). What was left for it, in MAME, with the normal kernel; every file came back equal:

| The line | ZEUS before | ZEUS now | WEGA before | WEGA now |
|---|---|---|---|---|
| 9600 baud, receiving | 46 % | 83 % | 56 % (`tty2`), 46 % (`tty4`) | 72 % (`tty2`), 79 % (`tty4`) |
| 19200 baud, receiving | 8 % | 63 % | characters lost, ftp stands still for long or breaks off | 46 % (`tty2`), 62 % (`tty4`) |
| 9600 baud, sending | 51 % | 79 % | 45 % (`tty2`), 51 % (`tty4`) | 56 % (`tty2`), 72 % (`tty4`) |
| 19200 baud, sending | 8 % | 61 % | 9 % (`tty2`), 7 % (`tty4`) | 24 % (`tty2`), 44 to 66 % (`tty4`) |

So 19200 baud can be used now: on ZEUS and on `tty4` to `tty7` of WEGA without loss, on `tty0` to `tty3` of WEGA with some. At 9600 baud no loss was seen. At first characters were lost on all lines at 19200 baud, and TCP had to send packets again. With CSLIP one loss looks big in `netstat -s`: the heads of all packets on the way
do not fit any more, so some 16 of them (one window of TCP) are counted as bad checksums; with SLIP the same loss is two packets. `netstat -i` does not count it at all. Test kernels showed two reasons (issue #759):

| | ZEUS; WEGA `tty4` to `tty7` (16 bit board) | WEGA `tty0` to `tty3` (8 bit board) |
|---|---|---|
| Who takes the character from the SIO | The Z8000, by an interrupt; the SIO keeps 3 characters, 2 ms | The Z80, into a ring of 112 characters, 58 ms; from there it goes one by one over the coupling of the boards |
| What loses it | The `sync` of `/etc/update` every 30 seconds: `bflush` (WEGA: `bqflush`) searched the list of free buffers with interrupts off, from the start again for each buffer it writes. On WEGA all 24 overruns looked at had this call on the stack; on ZEUS all three losses fell into it | The way over the Z80 is a little too slow: it brings 91 % of what the line can carry. When characters come without a pause, the ring fills up |
| What is missing | Single characters, some dozen times in a row | Always exactly 112 characters: the firmware does not notice that the ring is full, and all that is in it is gone |
| Remedy | **Done:** the search runs with interrupts on (`bio.c`), as an interrupt only puts buffers into this list. No packet damaged since, in two files on each system | None in the kernel, the program is in the ROM of the 8 bit board: take `tty4` to `tty7` for 19200 baud, 9600 baud for the others |

In a flood of small packets the input queue is full before `netproc` gets the CPU, and the rest is dropped, as intended. The real machine may differ.

## 9 Source tree, test, state

### 9.1 Where it stands

| Directory | What | From |
|---|---|---|
| `src/common/uts/bsd/net`, `netinet`, `sys`, `h` | The network, with the names and directories it has in BSD | 2.11BSD; `slcompress.c`, `.h` from 4.4BSD |
| `src/common/uts/bsd/machine` | What fits it to our kernel (6.15), in the place of the files for the PDP-11 | ours |
| `src/common/uts/net` | `netproc`, `select`, signals, system calls, pseudo terminal, SLIP lines (4.6); the common rules of the Makefiles | ours |
| `src/common/uts/sys`, `src/zeus/uts`, `src/wega/uts` | The kernel as it was, with the places under `#ifdef INET` (4.5) | |
| `src/zeus/uts/inet`, `src/wega/uts/inet` | Here everything is compiled with `INET`: the modules for `sysgen`, and a whole kernel to look at (`zeus.net`, `wega.net`) | ours |
| `src/common/lib/libnet` | `libnet.a` and `slibnet.a`: the calls, names and addresses, signals, `syslog` | 2.11BSD and ours |
| `src/common/head/bsd` | The headers for the programs, installed as `/usr/include/bsd` | 2.11BSD and ours |
| `src/common/cmd/net` | The programs, their manual pages | 2.11BSD |
| `src/common/etc` | `netstart`, `netinst`, `inetd.conf`, `hosts` and the other tables | ours; `protocols`, `services` 2.11BSD |
| `src/wega/pkg`, `host/floppies/packages.csv` | The package; the list of its files for both systems | ours |
| `compare/uts/netstack`, `host/mame` | The tests (9.4) | ours |

### 9.2 From the source to the running system

![Block diagram: how a kernel with the network is made](network/build.svg)

- **Modules.** `make` compiles all files of the kernel twice, without and with `INET`. The kernel without the network comes out as before.
- **sysgen** links the modules on the machine itself: the settings of the administrator are compiled, the rest is ready. Its line for the linker says which part goes into which segment.
- **The options of the linker** (`-Mt` for code, `-Md` for data, `-Mb` for variables) take file names, and these must stand there in the order of the alphabet; otherwise `sld` mixes them up (issue #94). That is why the three modules are called `netinet`, `netmbuf`, `netsock`.

**Local help,** until the tools are improved after 3.3 (D35):

| Help | Why |
|---|---|
| `netcpp`: our `cpp`, built with a larger memory for names (`SBSIZE` 28000, not 16000) | The headers of BSD do not fit into the normal one |
| The `scc` of ZEUS 3.21 for the network and two files of the kernel | The other compilers of the tree have too small a symbol table |

### 9.3 How near it is to BSD, and how a patch comes in

The first commit of each part holds the files as they are in BSD, unchanged. Everything we did is a difference to it:

| Part | Unchanged in commit | Our changes since |
|---|---|---|
| Kernel | `e156992f6`, `682ba1d13` | 21 of 61 files, 304 lines added, 15 removed |
| CSLIP | `3eefea6b5` | 60 lines added, 9 removed |
| Programs and library | `5ec0846e7` | About 530 lines added in the programs, most of them in `telnetd` (128) and `slattach` (79); `telnet.c` is unchanged |

`git diff e156992f6 -- src/common/uts/bsd/netinet` shows them. A patch of 2.11BSD comes in like this:

1. Apply it to the files in `src/common/uts/bsd` (or `cmd/net`, `libnet`), in a commit of its own that names its number.
2. Does it touch `sys_generic.c`, `tty_pty.c` or `kern_sig2.c`? These we have written anew: carry it over by hand to `select.c`, `tty_pty.c`, `sigbsd.c`.
3. `host/tools/netlint.py` looks for calls whose arguments have another size than the function expects. This is the fault of the port: `int` and pointer have the same size on the PDP-11, not here, and the compiler says nothing.
4. New names: do they differ from all others in the first 7 characters? If not, a line in `names.h`.
5. The tests of 9.4.

Our own changes of BSD files stand under `#ifdef Z8000`; nothing is moved or renamed only for its looks.

### 9.4 How it is tested

From the small to the whole; each level finds what the one before cannot:

| Level | What runs | What it does not show |
|---|---|---|
| 1 `compare/uts/netstack` | The real objects of the network, linked into a program under the emulator: UDP, TCP, ICMP over loopback, SLIP and CSLIP; also with wrong characters on the line | Interrupts, scheduler, terminals, memory management: these are replaced by small stand-ins |
| 2 `z8k-emu` with `Z8K_NET=1` | The real programs and the library, on the sockets of the Linux host: `inetd`, `telnetd`, `ftpd`, `telnet`, `ftp` | Our network: here it is that of Linux |
| 3 MAME, loopback | The whole system: `ping`, telnet and ftp of the machine to itself | The serial line |
| 4 MAME with `slipnet.py` | The line to the TCP/IP of Linux. CSLIP is written there from the standard, not from the source of BSD, so that a fault in it is seen. Characters can be falsified or lost | The real time |
| 5 MAME with `linejoin.py` | ZEUS and WEGA joined by a line | The same |
| 6 The real machine | Everything, above all speed and interrupts | |

`host/mame/netdisk.py` makes the disk for 3 to 5. The Linux side needs no rights of the super-user and does not touch the network of the host.

What has run, 2026-12-26:

| Test | ZEUS | WEGA |
|---|---|---|
| Level 1: 20 to 40 KB in both directions, also with every 2503rd character wrong; no mbuf lost | yes | yes |
| Package installed, kernel made by `sysgen`, start with `netstart` | yes | yes |
| `ping` with Linux | both directions | from Linux |
| Login from Linux, with `who` and the type of the terminal | SLIP, CSLIP | SLIP, CSLIP |
| telnet to Linux | yes | not tried |
| ftp from Linux, files equal there and back | SLIP, CSLIP | SLIP, CSLIP |
| ftp to Linux | yes | not tried |
| 8 logins at once, a ninth is refused | yes | 8 yes, a ninth not tried |
| Passing on between two lines of 9600 baud | yes | not tried |
| 19200 baud | yes | not tried |
| CSLIP with one of 4001 characters wrong: files equal | yes | yes |
| The two joined by CSLIP: `ping`, ftp, telnet to the prompt | yes | yes |

### 9.5 What is still open

| | Open | Waits for |
|---|---|---|
| 1 | A real machine: does it run, how much of the CPU does a line take, how fast is a key | The machine |
| 2 | Not tried: disks other than SMD on ZEUS | Tests in MAME |
| 3 | The programs have no corpus yet, so no check runs by itself after a change | Work on the tests |
| 4 | `adb` on a kernel with the network (issue #758) | A later step of 4.0 |
| 5 | The scripts that make a release do not make 4.0 yet | 3.21 and 3.3, which still change them |
| 6 | The local help of 9.2 goes | The better compiler after 3.3 |
| 7 | The ideas of 8.3 | The values of 1 |
| 8 | The driver of the Ethernet card, and with it the first real use of ARP | The card, or one in MAME |
| 9 | Later, if wanted: sockets of the UNIX domain, a name server, terminals on an ICP card | A decision |
