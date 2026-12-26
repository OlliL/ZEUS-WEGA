# The network of 2.11BSD in the kernel of ZEUS and WEGA

How the network part of the 2.11BSD kernel is joined to our kernel, and why it is done this way. For people and for AI.

**State:** a concept. Nothing of it is built yet; what is said about our side is the plan. It is written for ZEUS 4.0 first, WEGA follows. The base is 2.11BSD, patch level 500.
Measurements and the way to each decision are in `host/increments/400-network.md`.

| Part | Question | State |
|---|---|---|
| 1 Introduction | What is the goal, what is left out, which words are needed? | to be written |
| 2 Black box | What can the system do, seen from outside? | to be written |
| [3 BSD and ours](#3-bsd-and-ours) | Where is the network joined to the kernel, there and here? | in review |
| 4 Grey box | Which building blocks are there, and where do they touch the old kernel? | to be written |
| 5 Sequences | What happens, in which order? | to be written |
| 6 White box | What does each block look like inside? | to be written |
| 7 Decisions | Why this way, and what was rejected? | to be written |
| 8 Test, source tree, implementation | How is it tested, where does it stand, in which steps is it built? | to be written |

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
