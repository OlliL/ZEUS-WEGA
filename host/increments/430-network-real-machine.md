# 430 ZEUS/WEGA 4.0: the network on the real machine

## Status

begun 2026-12-30 by the owner, before 415 is done: the P8000 runs SLIP and CSLIP at 9600 baud with telnet and ftp (values under Known). The rest after 415 (owner 2026-12-27), with the real 4.0. On the branch `zeus40`.

## Goal

The network runs on an S8000 and a P8000, and its speed there is known. Then the ideas of `concepts/network.md` 8.3 are decided by values.

## Done when

- Both machines have run SLIP and CSLIP with telnet and ftp, or what hinders it is known.
- `concepts/network.md` 8.4 has the values: bytes a second and load of the CPU at 9600 and 19200 baud, the time of a key in telnet.
- For each idea of 8.3 it is decided: built, with the values before and after, or not, with the reason.

## Read first

- `concepts/network.md`, part 8; `400-network.md`, "Where the time goes".

## Known

- Measured in MAME (concept 8.4): what is left of the CPU at 9600 and 19200 baud, receiving and sending.
- A value from the real P8000 to compare with: K5JB (TCP/IP as a program, not in the kernel) of the owner over SLIP sent the kernel `wega`, 98723 bytes, by ftp in 185 s: 534 bytes a second (2008-04-30, www.pofo.de/blog, "K5JB"; the source: repository P8000, `WEGA/contrib/K5JB`).
  The line was `tty4`, most likely with 9600 baud: so say `config/startup.net` and `config/slip.sh` (committed 2009-02-14). That is 56 % of the 960 characters a second, 61 % of what SLIP with 512 bytes in a packet can carry (about 880).
  The line was not full, so K5JB was the limit, not the baud rate; the reason was not looked for.
- The same in MAME (2026-12-29, at the speed of the real machine): K5JB compiled with our `scc`, on WEGA with the kernel of 4.0 (22177905a), against our SLIP; `tty4`, 9600 baud, ftp to Linux, one run each, all files equal.

  | | K5JB, 2008, real P8000 | K5JB, MAME | Our SLIP, MAME |
  |---|---|---|---|
  | The P8000 sends 98723 bytes | 185 s, 534 bytes/s | 154 s, 640 bytes/s | 134 s, 737 bytes/s |
  | The P8000 receives 30000 bytes | | 62 s, 485 bytes/s | 38 s, 794 bytes/s |
  | CPU idle while sending (`timex sleep 15`) | | 40 % | 44 % |
  | `ping`, 84 bytes, there and back | | 223 ms | 200 to 220 ms |

  K5JB had 512 bytes in a packet, ours 256 (mtu 296): the most the line can carry is about 880 and 825 bytes a second. The CPU figure is that of `timex`, not that of the counting program of the concept, 8.4.
- **Measured on the real P8000** (2026-12-30, by the owner; WEGA with the kernel of 21a285bc1, the disk of mkdisk.py (K5504), `tty4`, 9600 baud, mtu 296, ftp to and from Linux, one run each).
  All values of ftp together, bytes a second; the real P8000 with 196328 bytes (`/wega`), K5JB of 2008 and MAME sending with 98723, MAME receiving with 30000:

  | | K5JB, real, 2008 | K5JB, MAME | SLIP, MAME | SLIP, real | CSLIP, real |
  |---|---|---|---|---|---|
  | The P8000 sends (`get`) | 534 (185 s) | 640 (154 s) | 737 (134 s) | **730** (269 s) | **839** (234 s) |
  | The P8000 receives (`put`) | | 485 (62 s) | 794 (38 s) | **818** (240 s) | **930** (211 s) |
  | The most the line carries (calculated) | 880 | 880 | 825 | 825 | about 930 |
  | `sl0`, sending: Ierrs / Oerrs | | | | 0 / 1 | 0 / 1 |
  | `sl0`, receiving: Ierrs / Oerrs | | | | 0 / 0 | 0 / 0 |
  | Sending, part of it | 61 % | 73 % | 89 % | 88 % | about 90 % |

  - The real machine is as fast as MAME at the speed of the real machine: 1 % less sending, 3 % more receiving. Ours sends 37 % (SLIP) and 57 % (CSLIP) faster than K5JB of 2008; CSLIP 15 % faster than SLIP sending, 14 % receiving. Receiving, both fill the line.
  - 19200 baud, CSLIP, the same file, the same day (calculated maximum about 1860):

    | | Time | Bytes/s | Part of the maximum | Ierrs / Oerrs | Ipkts / Opkts |
    |---|---|---|---|---|---|
    | The P8000 sends (`get`) | 118 s | 1664 | 89 % | 1 / 1 | |
    | The P8000 receives (`put`) | 135 s | 1454 | 78 % | 0 / 0 | 834 / 664 (the file is 767 packets) |

    Sending is twice as fast as at 9600. Receiving does not fill the line any more; with SLIP at 9600 the same file took 783 packets, here 834: a guess is lost characters, so packets sent again.
  - `netstat -s -p tcp` after all of these (read from two photos; counted since the start of the system, so with the transfers at 9600 baud and with those to 127.0.0.1):

        tcp:
            5193 packets sent
                2597 data packets (595802 bytes)
                8 data packets (816 bytes) retransmitted
                1864 ack-only packets (1830 delayed)
                1 URG only packet
                4 window probe packets
                710 window update packets
                12 control packets
            5167 packets received
                2620 acks (for 595818 bytes)
                12 duplicate acks
                0 acks for unsent data
                1329 packets (294357 bytes) received in-sequence
                5 completely duplicate packets (1280 bytes)
                0 packets with some dup. data (0 bytes duped)
                1169 out-of-order packets (297168 bytes)
                0 packets (0 bytes) of data after window
                0 window probes
                0 window update packets
                0 packets received after close
                54 discarded for bad checksums
                0 discarded for bad header offset fields
                0 discarded because packet too short
            2 connection requests
            13 connection accepts
            15 connections established (including accepts)
            22 connections closed (including 0 drops)
            1 embryonic connection dropped
            456 segments updated rtt (of 464 attempts)
            8 retransmit timeouts
                0 connections dropped by rexmit timeout
            0 persist timeouts
            0 keepalive timeouts
                0 keepalive probes sent
                0 connections dropped by keepalive

    54 packets came damaged. How many of them at 19200 baud is not known, as the counter was not read between the transfers; most of them, going by the time and the 834 packets. In MAME `tty4` lost nothing at 19200 baud.
    Then the same `put` at 19200 baud, CSLIP, twice more, the counter read before and after each (one run each):

    | `put`, 196328 bytes | Time | Bytes/s | Bad checksums |
    |---|---|---|---|
    | into a file on `/z` | 127 s | 1546 | 47 (54 to 101) |
    | to `/dev/null` | 117 s | 1678 | 28 (101 to 129) |

    So the disk is only a part of it: without writing the file more than half of the losses stay. At 9600 baud hardly any (at most a few of the first 54). The SIO holds 3 characters, about 1.5 ms at 19200 baud.
    Open: what else keeps the interrupts off that long on the real machine, or whether it is the line (cable, levels); MAME shows none of it. Issue #906.
  - The file sent out with `get` and back with `put` over SLIP is the same (`cmp`).
  - `netstat -i`, `sl0`, SLIP: after the `get` Ipkts 848, Ierrs 0, Opkts 809, Oerrs 1; after the `put` Ipkts 1631, Ierrs 0, Opkts 1707, Oerrs 1. Ierrs does not count a packet with a lost character (only broken frames and heads of CSLIP): TCP and IP throw it away by its checksum, `netstat -s` counts it; that was not read at 9600 baud.
    The one Oerrs is a packet the kernel dropped as the queue of `sl0` was full (`sloutput`, the only place that counts it). Most likely the reason: `IFQ_MAXLEN` is 15 (2.11BSD), `tcp_sendspace` of 4096 bytes is 16 packets of 256.
  - `ping` from Linux over the line (SLIP, 9600 baud, 84 bytes there and back): 206 to 207 ms, no loss of 4 (MAME: 200 to 220 ms). With CSLIP at 19200 baud: 111 to 113 ms, no loss of 4.
    The line alone takes about 179 and 90 ms of it (2 times 86 characters; CSLIP does not compress ICMP), so 20 to 30 ms are left for both machines.
  - `ping` to 127.0.0.1, 56 bytes: 16 to 33 ms, one or two ticks of the clock, no loss. telnet and ftp to 127.0.0.1 work; telnet to itself feels slow (both ends on one CPU, the owner at a serial line).
  - Not measured: the load of the CPU.

## Steps

1. [ ] What the owner needs: disk or tape and floppies, a short list of the tests with their commands, the other end on Linux (`slattach`).
   - [x] P8000 (2026-12-30): disk image, `/etc/netstart`, the commands of both ends.
   - [ ] S8000.
2. [ ] The tests, by the owner.
   - [x] P8000 (2026-12-30, 2026-12-31), `tty4`: SLIP at 9600 baud, CSLIP at 9600 and 19200, `ping`, telnet and ftp, the transfer of K5JB again (values under Known).
   - [ ] P8000: the load of the CPU at 9600 and 19200 baud, the time of a key in telnet; sending (`get`) at 19200 baud with the final kernel of step 4 (before it: 1664 bytes/s).
   - [ ] S8000: the same tests.
3. [ ] The ideas of 8.3 that are open, each measured before and after, or the reason why not: two output queues, more output at once from the pseudo terminal. And 19200 baud on `tty0` to `tty3` of WEGA (concept 8.4: does the Z80 of the real 8 bit board keep up?).
4. [ ] Issue #906: the characters lost at 19200 baud on `tty4`: done for WEGA, open for ZEUS (last point).
   - [x] 2026-12-31: the counters (`siok.c`, `sioerr`; `slqlost`: no room in the queue of `slkinput`), told on the console 180 s after the first error. The kernel boots in MAME with `lo0` and `sl0`; no error was made there, so no message was seen yet.
   - [x] 2026-12-31 (owner, real P8000, the kernel of 3519148d9, CSLIP, 19200 baud, `put` of 197052 bytes to `/dev/null`): the message comes. No framing error and no full queue of SLIP, so it is not the cable: the kernel fetches characters too late.

     | | Silo overflows of `tty4` | Bad checksums | Time |
     |---|---|---|---|
     | `netstat` called meanwhile (file or `/dev/null`: not noted) | 15 | about 65 (since the start) | |
     | nothing else at work | 6 | 36 (65 to 101) | 116 s, 1699 bytes/s |
     | the same, `/etc/update` killed | 8 | 39 (101 to 140) | 119 s, 1656 bytes/s |

     So `/etc/update` (its `sync`) is not the cause. One overflow costs about 5 to 6 packets. Most likely CSLIP: the sequence number of a compressed head is counted on from the length of the packet before, so after one short packet the next ones are wrong too, until a full head comes.
   - [x] 2026-12-31 (owner): a `put` of 197362 bytes into a file on `/z`, the same line: 128 overflows, 29 characters lost as the queue of SLIP was full, 79 bad checksums (140 to 219), 141 s, 1400 bytes/s. So writing to the disk is a cause of its own, and the larger one.
   - [x] 2026-12-31 (owner): a kernel for the search only (not in git): `siosint` notes the address it came back to, the interrupt served before and the counter of the clock (CTC1, channel 3: 80 down to 1 in a tick, 0.21 ms each). `put` to `/dev/null`: 7 overflows, 26 bad checksums, 118 s:

         8000:2E7C 8000:241A D860 i1 c73
         8000:2354 0200:6400 D800 i1 c74
         8000:555E 0300:E4B4 D840 i1 c73
         8000:0910 8000:54D2 D808 i1 c73
         8000:2354 0200:6400 D800 i1 c73
         8000:2354 3E00:FFD6 D800 i1 c74
         8000:C474 0039:D820 D808 i1 c74

     All 7 come 1.2 to 1.5 ms after a tick, the clock (i1) was the interrupt before, the places are different ones: **the interrupt of the clock is the cause without the disk.** `clokint` (`uts/sys/trap.c`) works with the interrupts off, the calls of `timeout` too;
     it lets them in (`evi`) only in the part that comes once a second. That is nearly as long as the 3 characters the SIO holds.
   - [x] 2026-12-31 (owner): the same kernel with a `put` into a file: 139 overflows, 81 bad checksums (26 to 107), 142 s. Of the 12 noted places six are the same, `evi` called at the end of `mdstrategy` (0000:094E from 0200:5C64), several in a row without another interrupt between them;
     the others are the clock again. `mdstrategy` looks for the place of a block in the queue of the disk from its front, with the interrupts off: with a long queue (a `sync`) that takes milliseconds.
   - [x] 2026-12-31: both changed (`#ifdef INET`): `clokint` lets the interrupts in before its accounting, `mdstrategy` looks from the end of the queue, where most blocks belong. In MAME: boot, files copied side by side and compared, `fsck` without a fault. ZEUS has the change of `clokint` too, not built yet.
   - [x] 2026-12-31 (owner), 197052 bytes, CSLIP, 19200 baud, with a9e9cda27:

     | `put` | Overflows | Characters lost, queue of SLIP full | Bad checksums | Time |
     |---|---|---|---|---|
     | to `/dev/null` | 0 (before: 7) | 0 | 0 (before: 26) | 109 s, 1808 bytes/s, 97 % of the line (before: 118 s) |
     | into a file | 35 (before: 139) | 112 | 13 (before: 81) | 126 s, 1564 bytes/s (before: 142 s) |

     The clock is mended. With the disk 9 of the 12 noted places are `mdstart`, called at the end of `mdint` (8200:6916 from 8200:5DBA, i11), the other 3 still `mdstrategy`.
   - [x] 2026-12-31: `mdint` lets the interrupts in before it gives back its buffers (up to 8), `bqflush` before `bwrite`; the queue of SLIP (`slq`) holds 256 characters instead of 64. In MAME as before: files compared, `fsck` without a fault.
   - [x] 2026-12-31 (owner), the same `put` into a file with 2fd0ffa50: 6 overflows (first: 139), none lost in the queue of SLIP, 10 bad checksums (first: 81), 111 s, 1775 bytes/s, 95 % of the line (first: 142 s, 1388 bytes/s).
     5 of the 6 are still the search of `mdstrategy`, when a block belongs far in front of the end of the queue. Left as it is: it costs next to nothing.
   - [x] 2026-12-31 (owner), both once more with one kernel, the final one without the notes of addresses (sources of 2fd0ffa50), the same start of the system: `/dev/null` 0 bad checksums, 109 s, 1808 bytes/s (97 %); into a file 17 bad checksums, 116 s, 1699 bytes/s (91 %).
     Into a file it varies from run to run: 111 and 116 s, 10 and 17 bad checksums. The run into a file had 10 overflows and no message of a full queue of SLIP was seen.
     All values of 2026-12-30 and 2026-12-31 are with the WDC emulator of the owner in place of WDC and drive: no seeks. With a real drive the queue of the kernel gets longer, so more may be lost; not measured.
   - [ ] For ZEUS: build it with the change of `clokint`; whether its disk drivers have such a search too.
5. [ ] The values into `concepts/network.md`: 8.4, and the places that still say "not yet on a real machine" (head, table of the parts, 8.4: no loss on `tty4` at 19200 baud, `slq` with 64 characters).

## Decisions

- 2026-12-26 (owner): the terminal driver stays in C.
- 2026-12-27 (owner): first 3.3, then 415, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.

## Not part of it

The network card (450, release 4.1).

## Log
