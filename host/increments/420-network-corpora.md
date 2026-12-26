# 420 ZEUS/WEGA 4.0: corpora of the network programs

## Status

open (after 410), on the branch `zeus40`.

## Goal

A change of the network, its library or its programs is checked by a run that needs nobody to look at it.

## Done when

- `arp`, `ftp`, `ftpd`, `ifconfig`, `inetd`, `netstat`, `ping`, `route`, `slattach`, `telnet`, `telnetd` have a corpus or a reason why not, with their line in `compare/CORPORA`.
- `compare/uts/netstack` runs in `checkall`.

## Read first

- `host/HOWTO_reconstruct.md`, chapter 7; `compare/README.md`; `host/z8k-emu/README.md`, "Network (ZEUS/WEGA 4.0)"; `concepts/network.md` 9.4.

## Known

- There is no original to compare with: the programs come from 2.11BSD. What the runner compares, and with what expectation, is the first question.
- Under `z8k-emu` the sockets are those of the host. `ping` needs a right of the host; `ifconfig`, `route`, `netstat`, `slattach` do not find what they ask for there.

## Steps

1. [ ] How a corpus without an original is run and judged (expectation from the man page; ZEUS against WEGA); how ports and time do not disturb runs at the same time.
2. [ ] The servers and clients: `inetd`, `telnetd`, `ftpd`, `ftp`, `telnet`.
3. [ ] `netstack` as a corpus of the kernel's network, for both systems.
4. [ ] The programs that look into the kernel: against `netstack`, or left out with the reason.
5. [ ] The library: names, addresses, signals.

## Decisions

## Not part of it

Tests in MAME (410), the corpora of 3.21 and 3.3.

## Log
