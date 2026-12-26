# 410 ZEUS/WEGA 4.0: the network measured and tried hard in MAME

## Status

done 2026-12-26 on the branch `zeus40`, all in MAME; the word of the owner is still to come. The values stand in `concepts/network.md` (4.3, 6.3, 6.9, 6.10, 8.4, 9.4).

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

1. [x] **The depth of the stack.** A test kernel, not delivered, fills the stack of each process with a pattern when it is made and reports how much was used; load on it: telnet, ftp, `ping`, disk and terminal at the same time. Done: at most 1034 of 1878 bytes by a system call, 376 by interrupts alone; `USIZE` 14 stays.
2. [x] **Mbufs, characters, queue.** The counters of the network (`netstat -m`, `-s`, `-i`) and the free blocks for characters, idle and under load. Done: at most 51 of 170 mbufs, 57 of 200 blocks for characters; no request denied, none lost. The numbers stay.
3. [x] **8 users at once** by telnet, output on all of them; a ninth is refused as it should be. Done: it failed at first (7 of 8 logins on ZEUS, 2 of 8 on WEGA got no prompt): `telnetd` corrected. Now 8 of 8 on both; a ninth gets "All network ports in use" (tried on ZEUS).
4. [x] **A flood of packets:** do the programs still run (`NETQUOTA`)? Done: the programs still run, `NETQUOTA` stays 16. `ping -f` corrected.
5. [x] **Forwarding** between two SLIP lines. Done on ZEUS with two lines of 9600 baud, data equal.
6. [x] **19200 baud**, SLIP and CSLIP. Done on ZEUS: no loss on one line, but 3 to 8 % of the CPU left for programs; together with a second line characters are lost.
7. [x] The concept brought up to date. Done.

## The test kernel

Not in the tree. It fills the free part of the kernel stack with a pattern (`main`, before the first `newproc`: every process inherits it) and looks at the end of each system call, in `exit` and in `netproc` how much of it is left; a new depth is printed with
the addresses found on the stack. A program that only calculates shows the interrupts alone. Two things learned: it must not hold off interrupts for long (counting the free blocks for characters lost characters of the line), and it slows `netproc`: loads of the CPU are measured with the
normal kernel only.

## Decisions

- 2026-12-26 (owner): only the MAME processes started by the session itself are touched, by their process id; the owner runs a native build of 12 hours in another one.

## Not part of it

Speed on the real machine (430), corpora (420), Ethernet (450).

## Log

- 2026-12-26: all steps done. Found and corrected: `telnetd` threw away the prompt of `login` when `login` was faster than the process that calls it (BSD has the same race); `ping -f` never saw an answer (mask for `select` in an `int`), and its numbers came twice when printing took long.
- 2026-12-26: not tried: a ninth login and forwarding on WEGA.
- 2026-12-26 (owner): the short way of the received characters (concept 8.3) in assembler, now and not after the real machine; `src/common/uts/net/slfast.s`. All assembler of the network is PLZ/ASM (owner): `netasm.s` rewritten too, the same instructions as before. Measured on both systems, values in concept 8.4. The characters to be sent go the short way too (owner).
  Learned: at 19200 baud the old way loses characters on WEGA without a word
  (an overrun behind the first character of the SIO is not seen by the loop of `siorint`); one escape sent through C was enough to never catch up again, so the escapes and the queue of WEGA are in the assembler too. The network has an `event.o` (and on WEGA a `koppel.o`) of its own, made by `sed` from the usual source.
- 2026-12-26: the loss at 19200 baud on WEGA, asked for by the owner. `tty4` to `tty7`: `bqflush` in the `sync` of `/etc/update` (issue #759). ZEUS has the same loop in `bflush` and loses characters there too (measured). Changed in both under `INET` (owner): no loss since. `tty0` to `tty3`: the way over the Z80 brings 91 % of the line, its ring of 112 characters runs over unnoticed; no remedy in the kernel. The count of bad checksums misled: with CSLIP one loss gives about 16. Wrong guesses on the way, each refuted by a test kernel: the clock, our queue `slq`, the search in `mdstrat`, `bqflush` for `tty2`.
