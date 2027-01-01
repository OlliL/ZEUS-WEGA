# 450 ZEUS/WEGA 4.1: Ethernet

## Status

open, for the release 4.1, after 445 (owner 2027-01-01). What needs the real P8000: steps 2 and 6.

## Goal

The machine is on an Ethernet with a card of the owner's own, on it the module Olimex MOD-ENC624J600 (controller ENC624J600); first with one in MAME, then with the real card of the owner.

## Done when

- A card for the P8000 is in the MAME of the owner, and `if_enc.c` runs with it: ARP, `ping`, telnet and ftp to Linux.
- The card and its driver agree on addresses, interrupt and the order of the bytes, written down for the building of the card.

## Read first

- `400-network.md`, "Ethernet"; `concepts/network.md` 6.9; `pdpif/if_de.c` of 2.11BSD as the pattern.

## Known

- What the software needs of the card stands in the repository P8000, `CircuitDiagrams/P8000_Ethernet/REQUIREMENTS.md` (draft); the card itself is made there, by another session. It replaces the wishes in 400.
- Reading a port where no device is does not hang on the P8000: WEGA does it at each start (`hwprobe.c`).
- ARP is compiled into the kernel but has never run. Segment 11 has about 33000 bytes free for the driver.
- The card has three ports (address, data, control): counters on it give the chip its address. The interrupt routine only touches the control port. What 400 and the concept say about a NE2000 (`if_ne.c`, its ring, the PROM) is out of date; the way through `netproc` stays.
- MAME has no model of the chip; the driver of Linux (`encx24j600.c`) is the second source beside the data sheet.

## Forecast: what an ftp transfer costs (2026-12-29)

Calculated and estimated, nothing measured. P8000 at 4 MHz, the planned card (16 bits), the WDC emulator (no turning disk), binary, 1460 bytes of data in a packet. The absolute values may be wrong by 30 %, the differences between the columns are more reliable.

| 1 MB | As planned | With the checksum by the chip | With that and DMA (fly-by) |
|---|---|---|---|
| Received, to the disk | 36 ms a packet, 40 KB/s, 26 s | 34 ms, 42 KB/s, 25 s | 33 ms, 44 KB/s, 24 s |
| Sent, from the disk | 32 ms, 46 KB/s, 23 s | 30 ms, 48 KB/s, 22 s | 29 ms, 50 KB/s, 21 s |
| Received, to /dev/null | 14 ms, 105 KB/s, 10 s | 12.3 ms, 120 KB/s, 9 s | 11 ms, 130 KB/s, 8 s |

| Received, to the disk: one packet | As planned | With both |
|---|---|---|
| Write to the disk (from `write` and `copy` of `host/perf`) | 22 ms | 22 ms |
| Checksum | 1.9 ms | 0.2 ms |
| From the card into memory | 1.9 ms | 0.7 ms |
| TCP and IP, the copy to the program, changes of the process, system calls (estimate) | 10 ms | 10 ms |

- **Checksum by the chip:** the driver lets the chip add up the packet in its own memory and hands on the result; for a packet to send it puts the sum in before it goes out. Only TCP and UDP; no change of the card, a few places in the part of BSD under `#ifdef`.
  A fault on the way from the chip into memory is not seen then, so it must be possible to turn it off. The errata of the chip (DS80000477B, 2019) name six faults, none in the checksum or in the DMA inside the chip that calculates it.
- **DMA** brings 3 to 4 % for ftp with the disk, and only together with the checksum by the chip, as the CPU reads each byte otherwise. Patterns: the tape card of the P8000 (counters, a register for the segment), the WDC of the S8000 (Z80 DMA with a latch, bursts of 64 words; that way, without fly-by, saves only some 0.7 ms a packet).
- **The disk** is about 60 % of the time: writing faster by a third saves some 7 ms a packet, more than twice as much as both together (441).

## Steps

1. [ ] The data sheet; addresses, vector and byte order on the bus of the P8000 (done on paper: the requirements).
2. [ ] The real module on a breadboard card, early: memory, registers, interrupt, with a small program without the kernel of the network.
3. [ ] The card in MAME, written from the data sheet.
4. [ ] The driver, `ifconfig`, `netstart`.
5. [ ] The number of clusters (1514 bytes take one and about 5 mbufs).
6. [ ] The real card.
7. [ ] The checksum of TCP and UDP by the chip, only when the driver runs with our own checksum: that one also proves the way from the chip into memory.
   - The chip does nothing by itself: the driver starts the calculation for each packet and reads the result.
   - Receiving: the driver adds the addresses and the length from the head of IP, drops a wrong packet and counts it; `tcp_input` and `udp_input` do not calculate again. Sending: the driver puts the sum in before the packet goes out; `tcp_output` and `udp_output` leave it out when the packet goes over this interface.
   - 2.11BSD has nothing for it, and its mbuf has no field for a mark at the packet (later BSDs have both). A flag of the interface may do; to be looked at then.
   - A switch for each interface in `ifconfig`, as `rxcsum` and `txcsum` of the later BSDs.
   - The CPU still calculates for SLIP, `lo0`, packets in fragments and the head of IP. Estimate: under 100 lines, most of them in the driver.

## Decisions

- 2026-12-26 (owner): the aim is a card of their own, compatible with the NE2000.
- 2026-12-27 (owner): a card for the P8000 only, none for the S8000 for now. It is a project of its own in the repository P8000; from here come the requirements of the software.
- 2026-12-27 (owner): not bound to the NE2000 any more, as its chips are hardly to be had or need BUS WAIT-; a driver of our own for the ENC624J600.
- 2026-12-27 (owner): first 3.3, then 440, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.
- 2027-01-01 (owner): not in 4.0 but in the release after it, as the card takes one or two months more. The number stays.
- 2026-12-29 (owner): no DMA for now. The checksum by the chip is wanted, as a step of its own after the driver (step 7).

## Not part of it

Other cards. DMA into the main memory.

## Log
