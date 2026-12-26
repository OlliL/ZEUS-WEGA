# 410 ZEUS/WEGA 4.0: the network measured and tried hard in MAME

## Status

active on the branch `zeus40` (owner, 2026-12-26).

## Goal

The numbers of the network that are estimated or simply those of BSD are measured, and what has not been tried yet is tried: many users, forwarding, a faster line. What turns out wrong is corrected.

## Done when

- The depth of the kernel stack is measured on ZEUS and WEGA under load, and `USIZE` 14 has a margin that is known, or is changed.
- The use of the mbufs, of the blocks for characters and of the input queue is known for 8 sessions; `NMBUFS`, `NMBCLUSTERS`, `NCLIST` and `NETQUOTA` are confirmed or changed.
- 8 users at once, forwarding between two lines and 19200 baud have run, or their limit is known.
- `concepts/network.md` (2.5, 4.2, 4.3, 6.3, 6.10, 6.11, 8.4, 9.4, 9.5) says the measured values.

## Read first

- `concepts/network.md` 4.2, 4.3, 6.3, 6.10, 6.11, 9.4, 9.5; `400-network.md`, "Interrupts, time and the kernel stack", "What has run in MAME"; `host/mame/README.md`.

## Known

- Estimated: system call `sendto` about 980 bytes, interrupts about 560, 340 to spare of 3584 (with `struct user`). Mbufs 170, clusters 12 (BSD); `NETQUOTA` 16 (a guess); `NCLIST` 200.
- MAME does not keep exactly to the real time: what depends on it (load of the CPU, speed) belongs to 430.

## Steps

1. [ ] **The depth of the stack.** A test kernel, not delivered, fills the stack of each process with a pattern when it is made and reports how much was used; load on it: telnet, ftp, `ping`, disk and terminal at the same time.
2. [ ] **Mbufs, characters, queue.** The counters of the network (`netstat -m`, `-s`, `-i`) and the free blocks for characters, idle and under load.
3. [ ] **8 users at once** by telnet, output on all of them; a ninth is refused as it should be.
4. [ ] **A flood of packets:** do the programs still run (`NETQUOTA`)?
5. [ ] **Forwarding** between two SLIP lines.
6. [ ] **19200 baud**, SLIP and CSLIP.
7. [ ] The concept brought up to date.

## Decisions

- 2026-12-26 (owner): only the MAME processes started by the session itself are touched, by their process id; the owner runs a native build of 12 hours in another one.

## Not part of it

Speed on the real machine (430), corpora (420), Ethernet (450).

## Log
