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

There are eleven such places. They have the same numbers in the pictures in detail (3.3) and in the table (3.4).

### 3.2 The overview

Grey: the kernel. Blue: the network of BSD. Green: new.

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

### 3.3 The two pictures in detail

From top to bottom: programs, kernel, network, hardware. Solid arrows are calls, dotted arrows lead from or to the hardware. The numbers are those of the table in 3.4.

**2.11BSD.** Grey: the kernel of BSD. Blue: the network of BSD.

```mermaid
flowchart TB
    P1["Programs: telnet, ftp, inetd, telnetd, ftpd"]
    subgraph K1["Kernel /unix"]
        TT1["Terminal driver<br/>line discipline 4"]
        SC1["System calls<br/>one table: sysent"]
        PT1["Pseudo terminals"]
        FI1["Files: read, write ...<br/>table Fops"]
        SE1["select"]
        SV1["Services: sleep,<br/>wakeup, signals"]
        IN1["Start<br/>loads /netnix"]
        CK1["Clock<br/>timeout"]
        TR1["Software interrupt"]
    end
    subgraph N1["Network /netnix"]
        Q1["Input queue, netintr"]
        SO1["Sockets and mbufs"]
        PR1["TCP, UDP, IP, ICMP"]
        SL1["SLIP<br/>if_sl.c"]
        ET1["ARP and Ethernet<br/>if_ether.c, if_de.c ..."]
    end
    SER1["Serial line"]
    ETH1["Ethernet card"]
    P1 --> SC1
    SC1 -->|"⑪"| PT1
    SC1 --> FI1
    SC1 --> SE1
    SC1 -->|"① KScall"| SO1
    FI1 -->|"② KScall"| SO1
    SE1 -->|"③ KScall"| SO1
    SO1 -->|"④ SKcall"| SV1
    IN1 -->|"⑩ netstart"| SO1
    CK1 -->|"⑤ timers: KScall"| PR1
    TR1 -->|"⑥ received packets"| Q1
    Q1 --> PR1
    SO1 <--> PR1
    PR1 --> SL1
    PR1 --> ET1
    TT1 <-->|"⑧ characters"| SL1
    SL1 --> Q1
    ET1 --> Q1
    TT1 <-.-> SER1
    ET1 <-.->|"⑨ packets, interrupt"| ETH1

    classDef kern fill:#d9d9d9,stroke:#555555,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    class TT1,SC1,PT1,FI1,SE1,SV1,IN1,CK1,TR1 kern
    class Q1,SO1,PR1,SL1,ET1 bsd
    class P1,SER1,ETH1 out
```

**ZEUS and WEGA 4.0.** Yellow: exists in our kernel and gets an extension. Green: new in our kernel. Blue: the code of BSD, changed only where it does not work otherwise.

```mermaid
flowchart TB
    P2["Programs: telnet, ftp, inetd, telnetd, ftpd"]
    subgraph K2["Kernel as it was"]
        TT2["Terminal driver<br/>line discipline 1"]
        SC2["System calls<br/>second table from 128 on"]
        PT2["Pseudo terminals"]
        FI2["Files: read, write ...<br/>field f_type"]
        SE2["select"]
        SV2["Services: sleep,<br/>wakeup, signals"]
        IN2["Start<br/>main"]
        CK2["Clock<br/>timeout"]
        TR2["Kernel process<br/>netproc"]
    end
    subgraph N2["Network"]
        Q2["Input queue"]
        SO2["Sockets and mbufs"]
        PR2["TCP, UDP, IP, ICMP"]
        SL2["SLIP<br/>if_sl.c"]
        ET2["ARP and Ethernet<br/>if_ether.c, later if_ne.c"]
    end
    SER2["Serial line"]
    ETH2["Ethernet card, later"]
    P2 --> SC2
    SC2 -->|"⑪"| PT2
    SC2 --> FI2
    SC2 --> SE2
    SC2 -->|"① call"| SO2
    FI2 -->|"② call"| SO2
    SE2 -->|"③ call"| SO2
    SO2 -->|"④ call"| SV2
    IN2 -->|"⑩ netstart"| SO2
    CK2 -->|"⑤ timers: wakeup"| TR2
    TR2 -->|"⑥ received packets"| Q2
    TR2 -->|"⑤ timers"| PR2
    Q2 --> PR2
    SO2 <--> PR2
    PR2 --> SL2
    PR2 --> ET2
    TT2 <-->|"⑧ characters"| SL2
    SL2 --> Q2
    ET2 --> Q2
    TT2 <-.-> SER2
    ET2 <-.->|"packets"| ETH2
    ETH2 -.->|"⑨ interrupt: wakeup"| TR2

    classDef own fill:#c8ecc8,stroke:#2e7d32,color:#000000
    classDef bsd fill:#cfe2ff,stroke:#2f5fa8,color:#000000
    classDef out fill:#ffffff,stroke:#555555,color:#000000
    classDef adapt fill:#ffe8a3,stroke:#a87b00,color:#000000
    class TT2,SC2,FI2,SV2,IN2,CK2 adapt
    class PT2,SE2,TR2 own
    class Q2,SO2,PR2,SL2,ET2 bsd
    class P2,SER2,ETH2 out
```

Number ⑦ is not in the pictures, as it is no call but a rule: how data that two sides use at the same time are protected.

### 3.4 The eleven places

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
| ⑪ | Pseudo terminals | A driver of the kernel, no tie to the network | The same: written anew on our terminal code, with the names of BSD | The terminal code of ZEUS is that of System III |

Pseudo terminals and network meet only in a program: `telnetd` holds the socket in one hand and the pseudo terminal in the other.

### 3.5 The three great differences

**One kernel instead of two (④, ⑩).** There are no gates and no copies between two address spaces. The price is that a fault in the network can hit any part of the kernel; in BSD the two modes keep them apart to some degree.

**A process instead of a software interrupt (⑤, ⑥, ⑨).** All work on received packets and all timers of the protocols happen in `netproc`. It goes before every program, but it does not interrupt a system call: a packet waits until
the running call ends or sleeps. In return the interrupts stay on meanwhile, so terminals and disks go on. In a flood of packets `netproc` steps back after a certain number and lets a program run.

**No levels (⑦).** In BSD `splnet` keeps the network's input away while a system call changes the same data. Here that holds by itself: `netproc` can only run when the call has ended or sleeps, and there BSD opens the way too. Only
the data an interrupt touches itself, queues and mbufs, still need `splimp`.

### 3.6 What stays the same

- The protocols and the sockets: files, names and logic are those of BSD, so that later patches fit.
- The interface to the programs: the calls, their arguments and structures. The programs of BSD are compiled with few changes.
- The way of a packet: interface, input queue, IP, TCP or UDP, socket.
- The macros at the edge (`net_mac.h`): what is behind them is ours, their names are not.

Not taken are the sockets of the UNIX domain, and the protocols NS (Xerox) and IMP.
