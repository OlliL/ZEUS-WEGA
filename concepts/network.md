# The network of 2.11BSD in the kernel of ZEUS and WEGA

How the network part of the 2.11BSD kernel is joined to our kernel, and why it is done this way. For people and for AI.

**State:** a concept. Nothing of it is built yet; what is said about our side is the plan. It is written for ZEUS 4.0 first, WEGA follows. The base is 2.11BSD, patch level 500.
Measurements and the way to each decision are in `host/increments/400-network.md`.

| Part | Question | State |
|---|---|---|
| [1 Introduction](#1-introduction) | What is the goal, what is left out, which words are needed? | accepted 2026-12-26 |
| [2 Black box](#2-black-box) | What can the system do, seen from outside? | accepted 2026-12-26 |
| [3 BSD and ours](#3-bsd-and-ours) | Where is the network joined to the kernel, there and here? | accepted 2026-12-26 |
| [4 Grey box](#4-grey-box) | Which building blocks are there, and where do they touch the old kernel? | accepted 2026-12-26 |
| [5 Sequences](#5-sequences) | What happens, in which order? | in review |
| 6 White box | What does each block look like inside? | to be written |
| 7 Decisions | Why this way, and what was rejected? | to be written |
| [8 Performance](#8-performance) | Where does the time go, what is made faster, and what not? | in review; results after the implementation |
| 9 Test, source tree, implementation | How is it tested, where does it stand, in which steps is it built? | to be written |

## 1 Introduction

### 1.1 The goal

ZEUS and WEGA 4.0 can talk to other machines: with the TCP/IP network of 2.11BSD, in the kernel, and the programs that belong to it. The machine is a client (it goes to others) and a server (others come to it).

Four things decide how it is built:

- **Near to 2.11BSD.** The sources stay as they are where that is possible. A later repair or extension of BSD can then be taken over with little work.
- **It fits into 1 MB of memory.** That is the size of the usual machine.
- **The first way out is a serial line** (SLIP), as every machine has one. An Ethernet card, compatible with the NE2000, comes later; the network is ready for it from the start.
- **The system as it was goes on.** Old programs run without a change. What the network adds to the kernel stands under `#ifdef INET`.

### 1.2 What is not part of it

| Left out | Why, and what there is instead |
|---|---|
| Sockets between programs of one machine (UNIX domain) | Not needed for telnet and ftp; may come later. Pipes do this work |
| Name server (DNS) | Names and addresses stand in the file `/etc/hosts` |
| `rlogin`, `rsh`, `rcp`, NFS, mail over TCP | Not planned; telnet and ftp do the first tasks |
| `syslogd` and log files | The disks are small and slow. Errors go to the console, the rest is dropped |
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

All of these are new. A user from outside works as one at a terminal of the machine, with `vi` and `^C`; `who` shows them under a terminal such as `ttyp0`. The system knows the size of their window, but `vi` does not ask for it yet.

### 2.3 What the administrator does

| Task | With |
|---|---|
| Turn a serial line into a network line | `slattach`; the line must have no `getty` |
| Choose SLIP or CSLIP for this line | `slattach` without an option: SLIP; with `-c`: CSLIP. Both ends of the line must use the same |
| Give the machine its address | `ifconfig` |
| Say where packets go | `route` |
| Look at connections, lines and errors | `netstat`; with Ethernet also `arp` |
| Say which services there are | `/etc/inetd.conf`. `inetd` waits for all of them and starts the program when somebody comes |
| Name other machines | `/etc/hosts` |
| Keep users away from ftp | `/etc/ftpusers` |

### 2.4 What a program gets

The calls of 2.11BSD, with its names, arguments and headers, so that programs written for it can be compiled:

- **Sockets:** `socket`, `bind`, `listen`, `accept`, `connect`, `shutdown`, `send`, `recv` and their relatives, `setsockopt`, `getsockname` ...; `read`, `write`, `close` and `ioctl` as for a file.
- **Waiting for several files at once:** `select`, for sockets, terminals, pipes and pseudo terminals.
- **The signals of BSD:** `sigvec`, `sigblock`, `sigpause` ... `signal` keeps the meaning it has today.
- **The library:** `gethostbyname`, `getservbyname`, `inet_addr` ...

Segmented and nonsegmented programs can use them. Only `sendmsg`, `recvmsg` and the list of interfaces (`SIOCGIFCONF`) need a segmented program.

### 2.5 Limits

| What | Limit |
|---|---|
| Memory of the machine | 1 MB; with 512 KB there would hardly be room for programs |
| Logins from outside at the same time | 8 |
| Speed of a line with SLIP | 19200 baud at most, about 1900 characters a second; 9600 is the safe start |
| Size of a packet with SLIP | 296 bytes sent, up to 1006 received |
| Files and sockets of one process | 40, as today |
| Lines on an ICP card | No SLIP and no `select`: the source of their driver is missing |

What the memory leaves for connections and how much of the CPU a line takes is not known yet; both are measured with the first kernel.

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
  the calls go straight through. (Only the tables of the pseudo terminals lie in segment 12 too, their code does not.)
- **Who handles received packets.** In BSD `netintr`, started at the end of an interrupt. Here `netproc`, a process of the kernel. Clock and Ethernet card only wake it.
  `netproc` itself is not part of the network: its small loop stands in the kernel as it was, which also makes it and gives it the CPU. From there it calls the functions of the network in segments 10 and 11. As every process it has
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

In 2.11BSD the way is the same; there `sosend`, the characters for the terminal driver and `slstart` from its interrupt go through the gates, and the confirmation is handled by `netintr`.

The program itself does the work down to the output queue, inside its `write`. It does not wait until the packet is sent, only when the send buffer is full. The data stay in the send buffer until the other side has confirmed them.
With Ethernet the card takes the place of terminal driver and serial line.

### 3.5 A socket is a file

A program reads and writes a socket as a file, by its number. So the kernel must know behind each number what is there.

![Class diagram: struct file and the socket](network/file_socket.svg)

BSD finds the functions for a kind of file in a table (`Fops`). Here the few functions that use a file test `f_type`: with two kinds that is smaller, and the way of normal files stays as it is.

### 3.6 All places where network and kernel meet

| Block | 2.11BSD | Ours | Why different |
|---|---|---|---|
| System calls: `socket`, `connect` ... | Entries in the one table `sysent`; `uipc_syscalls.c` belongs to the kernel and calls the network through `KScall` | A second table from number 128 on; one argument, the address of the argument list. `uipc_syscalls.c` stays | Our calls take at most 6 words, `sendto` needs 9. The old numbers stay free for ZEUS |
| System calls: files | `Fops`, a table of functions for each kind of file | A field `f_type` in `struct file`, and a test at the few places that use a file | See 3.5 |
| System calls: `select` | Asks files through `Fops`, devices through `cdevsw` | The code of BSD; asks sockets directly, devices through a new column in `cdevsw` | ZEUS has no `select` |
| Services of the kernel | Macros in `net_mac.h` make a `SKcall` of each | The same macros, now a direct call | One address space. As the macros keep their names, the BSD files do not change |
| Clock | Calls the timers of the network through `KScall`, at low priority | Only notes the call and wakes `netproc`, which runs the timer | Our `timeout` runs with interrupts off; TCP may send from a timer, and serial characters would be lost |
| `netintr`, `netproc` | Software interrupt at the end of an interrupt, on the stack of the network | A process of the kernel | The Z8001 has no software interrupt, and our C compiler allows no second stack |
| Terminal driver, SLIP | Line discipline 4 | Line discipline 1, with a small file of ours between the two | Nearly the same; arguments and the names of the states differ |
| Ethernet card | Its interrupt goes straight into the network, which fetches the packet at once | Its interrupt only wakes `netproc`, which fetches the packet | A long copy inside the interrupt would lose serial characters |
| Pseudo terminal | A driver of the kernel | The same, written anew on our terminal code, with the names of BSD | The terminal code of ZEUS is that of System III |

Two more things are no blocks:

- **The start.** BSD loads the file `/netnix` and calls `netstart` in it; without the file it runs without a network. Here the network is linked into the kernel; `main` calls `netstart` and makes `netproc`.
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
| In a flood of packets | The programs hardly run | After a certain number of packets `netproc` lets a program run |
| **3. How shared data are protected** | **Priority levels** of the CPU | **Interrupts on or off**, nothing between |
| Against the network's input: `splnet` | Raises the level, so `netintr` waits | Does nothing: `netproc` can only run when the system call has ended or sleeps, and there BSD opens the way too |
| Against the devices: `splimp` | Raises the level further | Turns the interrupts off, for the short work on queues and mbufs |

### 3.8 What stays the same

- The protocols and the sockets: files, names and logic are those of BSD, so that later patches fit.
- The interface to the programs: the calls, their arguments and structures. The programs of BSD are compiled with few changes.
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
| Sockets, mbufs | The part all protocols share: connections with their buffers; the memory for all data | BSD; `mbuf.h` changed for segmented addresses | 19448 |
| TCP | Safe connections: numbers the data, confirms, repeats, slows down | BSD | 14392 |
| IP, ICMP, raw IP | Way of single packets, messages of the network, direct access for `ping` | BSD | 16370 |
| UDP | Single packets for programs | BSD | 2268 |
| Routes, interfaces, loopback | Table of ways, list of interfaces, the way to the machine itself | BSD | 5900 |
| SLIP | Packets on a serial line | BSD, with a small file of ours to the terminal driver | 3178 |
| ARP and Ethernet | Hardware address for an IP address; the driver of the card comes later | BSD, the driver is ours | 2746 |
| `netproc` | Handles received packets and timers | ours | small |
| Pseudo terminal | Terminal for users from outside | written by us after BSD | not known yet |

The sizes are those of the BSD code, compiled for segmented mode; together 64302 bytes.

### 4.2 Where it lies in memory

The kernel is one program in several segments. The network gets segments of its own, so the segments of today do not become too small.

![Memory map: segments of the kernel](network/segments.svg)

The sizes of 11 and 12 are estimated. Free are 5 to F, for the kernel, and 14 to 1F, for the network. The mbufs have segment 13 for themselves, so the way from a piece of data to its mbuf stays a simple rounding of the address, as in BSD.

What this means for a machine with 1 MB:

| | bytes |
|---|---|
| Kernel of today, with the first process | 253184 |
| Network | 112640 |
| Left for programs | about 682000 (today 795392) |

To this come 512 bytes for each process (4.3), about 14 KB with 20 processes.

### 4.3 Who runs the code

The code of the network has no life of its own; there are three occasions on which it runs:

| | In a system call | In `netproc` | In an interrupt |
|---|---|---|---|
| Who | The process of the program | The process of the kernel | Whatever process runs just then |
| Does | Connects, sends down to the output queue, fetches received data | Handles received packets, confirms, sends again; timers | SLIP: collects characters, puts a packet into the input queue, starts the next one. Ethernet: only wakes `netproc` |
| May sleep | Yes, to wait for data or room | Only when there is nothing to do | Never |
| Is interrupted by | Devices | Devices | Other devices |

System call and `netproc` never run at the same time, as the kernel takes the CPU from no process inside the kernel. So only the interrupts need protection (`splimp`): input queue, output queues and the list of free mbufs.

All three use the kernel stack of the process that runs. It lies behind `struct user` in the same piece of memory, and this piece grows by 512 bytes for each process:

![Memory map: struct user and kernel stack, today and with the network](network/stack.svg)

- `struct user` grows by the signals of BSD, about 200 bytes.
- The deepest system call needs more than twice as much stack, as `sendto` goes through all blocks down to the line.
- Interrupts need as much as today: the handling of packets is not on top of them, it is in `netproc`.

Without the 512 bytes more, about 170 bytes would be missing.

### 4.4 How the blocks talk to each other

These are the functions of BSD; only the places marked with a star are ours.

| From | To | Through |
|---|---|---|
| System calls | Sockets | `socreate`, `soconnect`, `soaccept` ..., `sosend`, `soreceive`, `soo_ioctl`, `soo_select`, `soclose` |
| Sockets | TCP, UDP, raw IP | `pr_usrreq`, one function for each protocol, with a number for what is wanted (connect, send, close ...) |
| TCP, UDP, raw IP, ICMP | IP | `ip_output` |
| IP | Interfaces | `if_output` of the interface: `sloutput`, `looutput`, later that of the card |
| Terminal driver | SLIP | `l_input` (a character has come), `l_start` (room for the next packet) \* |
| SLIP | Terminal driver | The output queue of the terminal |
| Interfaces | Input queue | `IF_ENQUEUE`, then `schednetisr`, which wakes `netproc` \* |
| `netproc` | IP, raw IP | `ipintr`, `rawintr` \* |
| `netproc` | TCP, interfaces, ARP | `pfslowtimo` (twice a second), `pffasttimo` (five times), `if_slowtimo` (each second), `arptimer` (each minute) \* |
| IP | TCP, UDP, raw IP, ICMP | `pr_input` of the protocol |
| TCP, UDP | Sockets | `sbappend` (data have come), `soisconnected`, `sorwakeup`, `sowwakeup` |
| Sockets | Kernel | `sleep`, `wakeup`, `selwakeup`, `psignal`, through the macros of `net_mac.h` \* |

### 4.5 What changes in the kernel as it was

All of it stands under `#ifdef INET`. The numbers of lines are estimated.

| Files | Change | Lines |
|---|---|---|
| `trap.c`, `machdep.c` | System calls from 128 on, with a table of their own that also says which words are pointers | |
| `file.h`, `fio.c`, `sys2.c`, `sys3.c`, `lock.c` | `f_type`; a test for a socket in `read`, `write`, `seek`, `close`, `fstat`, `ioctl`, `fcntl` and the locks | 60 |
| `conf.h`, `conf1.c` | Column `d_select` for all devices, two devices for the pseudo terminal, SLIP as line discipline 1 | |
| `tty.c`, `tt0.c`, `sio.c`, `tty.h` | `select`, reading and writing without waiting, size of the window, changing the line discipline, `l_start` | |
| `pipe.c`, `rdwri.c` | `select` for pipes | |
| `slp.c`, `subr.c` | `selwakeup` wakes one process only; `untimeout` takes back a timer | |
| | Together with `select` itself | 250 |
| `sig.c`, `user.h`, `proc.h`; the places in `fork` and `exec` that pass signals on | Signals of BSD: masks, handlers that stay, 32 instead of 20 | |
| `main.c` | Starts the network, makes `netproc` | |
| `param.h`, `mch.s` | Kernel stack larger: `USIZE` 14, `_u` from F200 on | 6 |
| `sysparm.h` | Numbers of mbufs, pseudo terminals and buffers for characters | |

Not touched are the file system on the disks, the drivers of disks and tapes, swapping, and the way of an interrupt (`event.s`).
Four programs read tables of the kernel and are compiled anew: `ps`, `pstat`, `adb`, `crash`.

### 4.6 What is written anew

| What | Why not from BSD | Lines |
|---|---|---|
| Pseudo terminal | Our terminal code is that of System III | 400 |
| `netproc`, `splnet`, `splimp`, `splx`, timers, time | No software interrupt and no levels here | 150 |
| The macros of `net_mac.h` and the start of the network | There the gates between two programs, here direct calls | |
| The checksum of IP (`in_cksum`) | Assembler of the PDP-11 | |
| A header with short names | Our linker tells names apart by 7 characters only; 12 groups of names in BSD clash | |
| The piece between SLIP and terminal driver | Other order of the arguments, other names of the states | |
| `login`: `-h`, entry in `utmp` | The terminal of a user from outside is not in the list of `init` | 40 |

## 5 Sequences

How the blocks work together, in the order of time. How a single packet comes in and goes out is in 3.3 and 3.4; here these ways are drawn short ("IP and SLIP"). On the left of each picture stands which process does the work.

### 5.1 The start of the system

![Sequence diagram: the start of the system](network/start.svg)

- The kernel prepares the network, but no line is in use yet: only the start files give the machine its addresses. Without these lines in them the system runs as it does today.
- `init` stays process 1. `netproc` is process 2; it is never moved to the disk and does not end.
- The program `slattach` turns a serial line into a SLIP line and stays in memory, as the line would fall back to a normal terminal when it ends.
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
- `login` learns by `-h` that the user comes from outside, and by `-p` which terminal they have.
- When all 8 pseudo terminals are in use, `telnetd` says so and ends the connection.
- When the line breaks instead, `telnetd` ends, and the programs of the session get `SIGHUP`, as at a line that loses its carrier.

### 5.6 One key in this session

![Sequence diagram: one key](network/key.svg)

This is the most frequent case, and the most expensive for its size: for one character two packets go over the line, and the CPU changes between `netproc` and `telnetd`. With SLIP and 9600 baud both packets
together take about a tenth of a second on the line (40 bytes of heads and 1 byte of data each). How fast it feels on the real machine must be measured.
What can be done about it is in part 8.

## 8 Performance

The machine is slow for a network: some 4 MHz, and each character of a serial line costs an interrupt. This part says where the time goes, what we do about it, and what we do not. The numbers are counted from compiled code and the clocks of
the instructions, for 4 MHz, not measured. When the network is built, the measured values and the reasons for what was left out come in here (8.4).

### 8.1 The rules

1. First it runs, as near to BSD as possible. Then it is measured. Only then something is made faster, and what it brought is measured again.
2. The code stays in C. Assembler only for few small functions with one clear task, which are called often and hardly ever change. The terminal driver stays in C.
3. What makes the files of BSD different from BSD must bring much.

### 8.2 Where the time goes

| Work | Time | How often |
|---|---|---|
| One received character with SLIP, from the interrupt to the packet | about 0.6 ms | 960 times a second at 9600 baud: more than half of the CPU while the line is full |
| Checksum of a packet of 296 bytes | 1.3 ms in C, 0.4 ms in assembler | about 3 times a second at 9600 baud |
| The same packet on the line | 300 ms at 9600 baud | |
| One key in a telnet session, there and back | 90 ms on the line; two packets, two or three changes of the process | each key |

So with SLIP the line and the single characters count, and the checksum hardly. With Ethernet it is the other way round: a packet of 1500 bytes is there in about a millisecond, and then checksum and copying count.

### 8.3 What can be done

| Idea | What it brings | Plan |
|---|---|---|
| Checksum (`in_cksum`) in assembler | Three times as fast; matters with Ethernet | **Yes, from the start.** One small function; BSD has it in assembler too |
| CSLIP: compressed heads (RFC 1144) | One key: 90 ms on the line become about 15. Fewer characters are less work for the CPU too | **Yet to come, after SLIP runs.** The administrator chooses it for each line, SLIP stays the normal case. The source comes from a later BSD; about 4 KB of memory for each line |
| A shorter way for the characters of a SLIP line, in C | A test at the beginning of the receiver interrupt gives them to SLIP directly, without the buffer all terminals share. Saves perhaps a third | **After measuring.** A few lines in `sio.c` |
| Better code from the compiler | Everything a little faster, without a change of the sources | **Later**, with the work on the compilers after 3.3 |
| More characters of output at once from the pseudo terminal | Fewer packets and changes of the process for long output | **After measuring.** Only a number |
| The terminal driver in assembler | The characters four times as fast | **No.** Hard to maintain, and every terminal depends on it |
| Joining socket and pseudo terminal in the kernel, without `telnetd` between | Saves the changes of the process for each key | **No.** Far from BSD; the line counts more |
| Copying (`bcopy`) | Uses the block instructions of the CPU already | Nothing to do |

**SLIP or CSLIP.** Both are the same line discipline and the same file; a flag of the interface says whether the heads are compressed, as in the later BSDs. `slattach -c` sets it, `ifconfig` shows it. Each line has its own, so one line can use SLIP and another
CSLIP. On Linux the other end is `slattach -p slip` or `slattach -p cslip`. If the two ends do not agree, `ping` works, but telnet and ftp hang as soon as
the connection is made: only packets of TCP are compressed, and the first ones of a connection are not. That is the first thing to look at then.

### 8.4 What came of it

To be written with the implementation: for each line of 8.3 the measured values before and after, and the reason when it was not done.
