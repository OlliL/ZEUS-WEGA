# 450 ZEUS/WEGA 4.0: Ethernet

## Status

open; later.

## Goal

The machine is on an Ethernet with a card compatible with the NE2000; first with one in MAME, then with the real card of the owner.

## Done when

- A card for the P8000 is in the MAME of the owner, and `if_ne.c` runs with it: ARP, `ping`, telnet and ftp to Linux.
- The card and its driver agree on addresses, interrupt and the order of the bytes, written down for the building of the card.

## Read first

- `400-network.md`, "Ethernet"; `concepts/network.md` 6.9; `pdpif/if_de.c` of 2.11BSD as the pattern.

## Known

- What the software needs of the card stands in the repository P8000, `CircuitDiagrams/P8000_Ethernet/REQUIREMENTS.md` (draft); the card itself is made there, by another session. It replaces the wishes in 400.
- Reading a port where no device is does not hang on the P8000: WEGA does it at each start (`hwprobe.c`).
- ARP is compiled into the kernel but has never run. Segment 11 has about 33000 bytes free for the driver.
- What is said there about the DP8390 is from general knowledge: to be checked with the data sheet.

## Steps

1. [ ] The data sheet; addresses, vector and byte order on the bus of the P8000 (begun: the requirements).
2. [ ] The card in MAME (on the base of `machine/dp8390.cpp`).
3. [ ] The driver, `ifconfig`, `netstart`.
4. [ ] The number of clusters (1514 bytes take one and about 5 mbufs).
5. [ ] The real card.

## Decisions

- 2026-12-26 (owner): the aim is a card of their own, compatible with the NE2000.
- 2026-12-27 (owner): a card for the P8000 only, none for the S8000 for now. It is a project of its own in the repository P8000; from here come the requirements of the software.

## Not part of it

Other cards.

## Log
