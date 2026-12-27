# 450 ZEUS/WEGA 4.0: Ethernet

## Status

open; what needs the real P8000 (steps 2 and 6) after 440 (owner 2026-12-27).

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

## Steps

1. [ ] The data sheet; addresses, vector and byte order on the bus of the P8000 (done on paper: the requirements).
2. [ ] The real module on a breadboard card, early: memory, registers, interrupt, with a small program without the kernel of the network.
3. [ ] The card in MAME, written from the data sheet.
4. [ ] The driver, `ifconfig`, `netstart`.
5. [ ] The number of clusters (1514 bytes take one and about 5 mbufs).
6. [ ] The real card.

## Decisions

- 2026-12-26 (owner): the aim is a card of their own, compatible with the NE2000.
- 2026-12-27 (owner): a card for the P8000 only, none for the S8000 for now. It is a project of its own in the repository P8000; from here come the requirements of the software.
- 2026-12-27 (owner): not bound to the NE2000 any more, as its chips are hardly to be had or need BUS WAIT-; a driver of our own for the ENC624J600.
- 2026-12-27 (owner): first 3.3, then 440, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.

## Not part of it

Other cards.

## Log
