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

There are eleven such places. They have the same numbers in the pictures and in the table (3.7).

### 3.2 The overview

```mermaid
flowchart TB
    subgraph B["2.11BSD: two programs"]
        direction TB
        BP["Programs"]
        BK["Kernel /unix<br/>kernel mode"]
        BN["Network /netnix<br/>supervisor mode<br/>own memory, own stack"]
        BH["Serial line, Ethernet card"]
        BP -->|"system calls"| BK
        BK <-->|"gates: KScall, SKcall"| BN
        BK -->|"software interrupt"| BN
        BK <-->|"serial line"| BH
        BN <-->|"Ethernet"| BH
    end
    subgraph Z["ZEUS and WEGA 4.0: one kernel"]
        direction TB
        ZP["Programs"]
        ZK["Kernel as it was<br/>system mode"]
        ZR["netproc<br/>process of the kernel"]
        ZN["Network of BSD<br/>system mode<br/>segments 10 to 13"]
        ZH["Serial line, Ethernet card"]
        ZP -->|"system calls"| ZK
        ZK <-->|"direct calls"| ZN
        ZK -->|"wakeup"| ZR
        ZR -->|"calls"| ZN
        ZK <-->|"serial line"| ZH
        ZN <-->|"Ethernet"| ZH
    end
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class BK,ZK kern
    class ZR own
    class BN,ZN bsd
    class BP,BH,ZP,ZH out
```

The colours in all pictures of this part:

| Colour | Meaning |
|---|---|
| white | outside of the kernel: programs, hardware |
| grey | the kernel, as it is |
| yellow | exists in our kernel and gets an extension |
| green | new in our kernel |
| blue | the network of BSD |

### 3.3 Who uses what

The same in 2.11BSD and in our system, only the colours are ours.

```mermaid
flowchart TB
    subgraph U["Programs"]
        C["telnet, ftp"]
        I["inetd<br/>waits for connections,<br/>starts the servers"]
        F["ftpd"]
        T["telnetd<br/>one for each user"]
        L["login, shell, vi ...<br/>of the user from outside"]
    end
    subgraph K["Kernel"]
        S["Sockets"]
        P["Pseudo terminal ⑪<br/>master ptyp0, slave ttyp0"]
    end
    N["TCP, UDP, IP and<br/>the interfaces"]
    C <--> S
    I <--> S
    F <--> S
    T <--> S
    T <-->|"master"| P
    P <-->|"slave: looks like<br/>a terminal"| L
    S <--> N
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class C,I,F,T,L out
    class S,N bsd
    class P own
```

The pseudo terminal has no tie to the network. The two meet in `telnetd` only: what comes from the socket it writes to the master, what the programs of the user print it reads there and sends to the socket.
It waits for both at the same time with `select`; so does `inetd` for all its services.

### 3.4 Where the network is joined to the kernel

Here the network is one box; its inside does not matter yet. Each arrow is one place where kernel and network meet, the numbers are those of the table in 3.7. An arrow points from the one who calls to the one who is called. ④ is drawn without an arrow, as there the network is the one that calls.

**2.11BSD**

```mermaid
flowchart LR
    subgraph K["Kernel /unix"]
        SC["System calls<br/>table sysent"]
        FI["Files: read, write, close<br/>table Fops"]
        SE["select"]
        SV["sleep, wakeup, signals"]
        IN["Start of the system"]
        TT["Terminal driver"]
        CK["Clock"]
        TR["Software interrupt"]
    end
    ETH["Ethernet card"]
    NET["Network /netnix"]
    SC -->|"①"| NET
    FI -->|"②"| NET
    SE -->|"③"| NET
    SV ---|"④ called by the network"| NET
    IN -->|"⑩"| NET
    TT <-->|"⑧ SLIP"| NET
    CK -->|"⑤ timers"| NET
    TR -->|"⑥ received packets"| NET
    ETH -->|"⑨"| NET
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class SC,FI,SE,SV,IN,TT,CK,TR kern
    class NET bsd
    class ETH out
```

**ZEUS and WEGA 4.0**

```mermaid
flowchart LR
    subgraph K["Kernel"]
        SC["System calls<br/>second table from 128 on"]
        FI["Files: read, write, close<br/>field f_type"]
        SE["select"]
        SV["sleep, wakeup, signals"]
        IN["Start of the system"]
        TT["Terminal driver"]
        CK["Clock"]
        NP["netproc<br/>process of the kernel"]
    end
    ETH["Ethernet card"]
    NET["Network"]
    SC -->|"①"| NET
    FI -->|"②"| NET
    SE -->|"③"| NET
    SV ---|"④ called by the network"| NET
    IN -->|"⑩"| NET
    TT <-->|"⑧ SLIP"| NET
    CK -->|"⑤ wakes"| NP
    ETH -->|"⑨ wakes"| NP
    NP -->|"⑤ timers<br/>⑥ received packets"| NET
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class SC,FI,SV,IN,TT,CK adapt
    class SE,NP own
    class NET bsd
    class ETH out
```

The difference one sees at once: here clock and card do not call the network but wake `netproc`, and that does the work.

⑦ is not in the pictures, as it is no call but a rule: how data that two sides use at the same time are protected. ⑪, the pseudo terminal, is in 3.3.

### 3.5 A packet goes out

By SLIP, from the `write` of a program to the line. Boxes with round ends are queues or buffers, where data wait.

```mermaid
flowchart TB
    subgraph B["2.11BSD"]
        direction TB
        B0["Program: write"]
        B1["Files"]
        B2(["Send buffer of the socket"])
        B3["TCP and IP<br/>make packets"]
        B4(["Output queue of the interface<br/>if_snd, 15 packets"])
        B5["SLIP: slstart"]
        B6(["Output queue of the terminal"])
        B7["Terminal driver"]
        B8["Serial line"]
        B0 --> B1
        B1 -->|"② KScall"| B2
        B2 --> B3
        B3 --> B4
        B4 --> B5
        B5 -->|"⑧ SKcall"| B6
        B6 --> B7
        B7 --> B8
    end
    subgraph Z["ZEUS and WEGA 4.0"]
        direction TB
        Z0["Program: write"]
        Z1["Files"]
        Z2(["Send buffer of the socket"])
        Z3["TCP and IP<br/>make packets"]
        Z4(["Output queue of the interface<br/>if_snd, 15 packets"])
        Z5["SLIP: slstart"]
        Z6(["Output queue of the terminal"])
        Z7["Terminal driver"]
        Z8["Serial line"]
        Z0 --> Z1
        Z1 -->|"② call"| Z2
        Z2 --> Z3
        Z3 --> Z4
        Z4 --> Z5
        Z5 -->|"⑧ call"| Z6
        Z6 --> Z7
        Z7 --> Z8
    end
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class B0,B8 out
    class B1,B6,B7 kern
    class B2,B3,B4,B5 bsd
    class Z0,Z8 out
    class Z1,Z7 adapt
    class Z2,Z3,Z4,Z5 bsd
    class Z6 kern
```

- The way is the same; only the gates are gone.
- The program runs down to `slstart` itself, inside its `write`. When the line is busy the packet stays in the output queue, and `write` ends.
- When the queue of the terminal runs low, its driver calls `slstart` again (⑧), which fetches the next packet.
- The send buffer keeps the data until the other side has confirmed them: TCP takes them from there again when a packet got lost.
- With Ethernet, `if_snd` is there too; behind it comes the card instead of the terminal.

### 3.6 A packet comes in

By SLIP, from the line to the `read` of a program.

```mermaid
flowchart TB
    subgraph B["2.11BSD"]
        direction TB
        B0["Serial line"]
        B1["Terminal driver<br/>in the interrupt"]
        B2["SLIP: slinput<br/>collects a packet"]
        B3(["Input queue of IP<br/>ipintrq, 15 packets"])
        B4["netintr<br/>software interrupt"]
        B5["IP and TCP<br/>check, put in order"]
        B6(["Receive buffer of the socket"])
        B7["Program: read"]
        B0 -->|"each character"| B1
        B1 -->|"⑧ KScall"| B2
        B2 --> B3
        B3 -->|"⑥ fetches"| B4
        B4 --> B5
        B5 --> B6
        B6 -->|"④ wakeup"| B7
    end
    subgraph Z["ZEUS and WEGA 4.0"]
        direction TB
        Z0["Serial line"]
        Z1["Terminal driver<br/>in the interrupt"]
        Z2["SLIP: slinput<br/>collects a packet"]
        Z3(["Input queue of IP<br/>ipintrq, 15 packets"])
        Z4["netproc<br/>process of the kernel"]
        Z5["IP and TCP<br/>check, put in order"]
        Z6(["Receive buffer of the socket"])
        Z7["Program: read"]
        Z0 -->|"each character"| Z1
        Z1 -->|"⑧ call"| Z2
        Z2 --> Z3
        Z3 -->|"⑥ fetches"| Z4
        Z4 --> Z5
        Z5 --> Z6
        Z6 -->|"④ wakeup"| Z7
    end
    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class B0,B7 out
    class B1 kern
    class B2,B3,B4,B5,B6 bsd
    class Z0,Z7 out
    class Z1 adapt
    class Z2,Z3,Z5,Z6 bsd
    class Z4 own
```

- Up to the input queue all happens in the interrupt, so it must be short. The queue cuts the way in two: behind it the work goes on with interrupts allowed.
- The one difference is who does this work: in BSD a software interrupt, here `netproc`.
- There is one input queue for IP, shared by all interfaces, but an output queue for each interface: received packets all go to the same place, packets to send go to different ones.
- When the queue is full the packet is dropped. TCP on the other side sends it again.
- With Ethernet and our system `netproc` also fetches the packet from the card (⑨).

### 3.7 The eleven places

| | Place | 2.11BSD | Ours | Why different |
|---|---|---|---|---|
| ① | System calls | Entries in the one table `sysent`; `uipc_syscalls.c` belongs to the kernel and calls the network through `KScall` | A second table from number 128 on; one argument, the address of the argument list. `uipc_syscalls.c` stays | Our calls take at most 6 words, `sendto` needs 9. The old numbers stay free for ZEUS |
| ② | A socket as a file | `Fops`, a table of functions for each kind of file | A field `f_type` in `struct file`, and a test for a socket at the few places that use a file | With two kinds a test is smaller, and the way of normal files stays as it is |
| ③ | `select` | In the kernel, asks files through `Fops`, devices through `cdevsw` | The code of BSD; asks sockets directly, devices through a new column in `cdevsw` | ZEUS has no `select` |
| ④ | Services of the kernel | Macros in `net_mac.h` make a `SKcall` of each | The same macros, now a direct call | One address space. As the macros keep their names, the BSD files do not change |
| ⑤ | Timers | `softclock` calls the function in the network through `KScall`, at low priority | The clock only notes it and wakes `netproc`, which calls the function | Our `timeout` runs with interrupts off; TCP may send from a timer, and serial characters would be lost |
| ⑥ | Received packets | Software interrupt: at the end of an interrupt `netintr` runs, on the stack of the network | The kernel process `netproc` runs the same loop | The Z8001 has no software interrupt, and our C compiler allows no second stack |
| ⑦ | Protection of shared data | Priority levels: `splnet` holds off the network, `splimp` the devices too | `splnet` does nothing, `splimp` turns the interrupts off | Only two levels here: on and off. `splnet` is not needed, as our kernel takes the CPU from no process inside the kernel |
| ⑧ | SLIP | Line discipline 4 of the terminal driver | Line discipline 1, with a small file of ours between the two | Nearly the same; arguments and the names of the states differ |
| ⑨ | Ethernet | The interrupt of the card goes straight into the network, which fetches the packet at once | The interrupt only wakes `netproc`, which fetches the packet | A long copy inside the interrupt would lose serial characters |
| ⑩ | Start | The kernel loads the file `/netnix` and calls `netstart` in it; without the file it runs without a network | Linked into the kernel; `main` calls `netstart` and makes `netproc` | One kernel, one file |
| ⑪ | Pseudo terminals | A driver of the kernel, used by `telnetd` and the programs of its user; no tie to the network | The same: written anew on our terminal code, with the names of BSD | The terminal code of ZEUS is that of System III |

### 3.8 The three great differences

**One kernel instead of two (④, ⑩).** There are no gates and no copies between two address spaces. The price is that a fault in the network can hit any part of the kernel; in BSD the two modes keep them apart to some degree.

**A process instead of a software interrupt (⑤, ⑥, ⑨).** All work on received packets and all timers of the protocols happen in `netproc`. It goes before every program, but it does not interrupt a system call: a packet waits until
the running call ends or sleeps. In return the interrupts stay on meanwhile, so terminals and disks go on. In a flood of packets `netproc` steps back after a certain number and lets a program run.

**No levels (⑦).** In BSD `splnet` keeps the network's input away while a system call changes the same data. Here that holds by itself: `netproc` can only run when the call has ended or sleeps, and there BSD opens the way too. Only
the data an interrupt touches itself, queues and mbufs, still need `splimp`.

### 3.9 What stays the same

- The protocols and the sockets: files, names and logic are those of BSD, so that later patches fit.
- The interface to the programs: the calls, their arguments and structures. The programs of BSD are compiled with few changes.
- The way of a packet: interface, input queue, IP, TCP or UDP, socket.
- The macros at the edge (`net_mac.h`): what is behind them is ours, their names are not.

Not taken are the sockets of the UNIX domain, and the protocols NS (Xerox) and IMP.
