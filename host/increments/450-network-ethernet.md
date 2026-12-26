# 450 ZEUS/WEGA 4.0: Ethernet

## Status

open; later.

## Goal

The machine is on an Ethernet with a card compatible with the NE2000; first with one in MAME, then with the real card of the owner.

## Done when

- A card for the S8000 or P8000 is in the MAME of the owner, and `if_ne.c` runs with it: ARP, `ping`, telnet and ftp to Linux.
- The card and its driver agree on addresses, interrupt and the order of the bytes, written down for the building of the card.

## Read first

- `400-network.md`, "Ethernet"; `concepts/network.md` 6.9; `pdpif/if_de.c` of 2.11BSD as the pattern.

## Known

- ARP is compiled into the kernel but has never run. Segment 11 has about 33000 bytes free for the driver.
- What is said there about the DP8390 is from general knowledge: to be checked with the data sheet.

## Steps

1. [ ] The data sheet; addresses, vector and byte order on the bus of the S8000 and of the P8000.
2. [ ] The card in MAME (on the base of `machine/dp8390.cpp`).
3. [ ] The driver, `ifconfig`, `netstart`.
4. [ ] The number of clusters (1514 bytes take one and about 5 mbufs).
5. [ ] The real card.

## Decisions

- 2026-12-26 (owner): the aim is a card of their own, compatible with the NE2000.

## Not part of it

Other cards.

## Log
