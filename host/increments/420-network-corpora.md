# 420 ZEUS/WEGA 4.0: corpora of the network programs

## Status

open; after 440 (owner 2026-12-27), on the branch `zeus40`.

## Goal

A change of the network, its library or its programs is checked by a run that needs nobody to look at it.

## Done when

- `arp`, `ftp`, `ftpd`, `ifconfig`, `inetd`, `netstat`, `ping`, `route`, `slattach`, `telnet`, `telnetd` have a corpus or a reason why not, with their line in `compare/CORPORA`.
- `compare/uts/netstack` runs in `checkall`.

## Read first

- `host/HOWTO_reconstruct.md`, chapter 7; `compare/README.md`; `host/z8k-emu/README.md`, "Network (ZEUS/WEGA 4.0)"; `concepts/network.md` 9.4.

## Known

- There is no original to compare with: the programs come from 2.11BSD. The run compares ZEUS with WEGA (Decisions). Both are made from one source: a fault of that source is the same on both sides and is not found here, only by 445.
- Under `z8k-emu` the sockets are those of the host. `ping` needs a right of the host; `ifconfig`, `route`, `netstat`, `slattach` do not find what they ask for there.

## Steps

1. [ ] How the runner compares ZEUS with WEGA instead of a program with its original; how ports and time do not disturb runs at the same time.
2. [ ] The servers and clients: `inetd`, `telnetd`, `ftpd`, `ftp`, `telnet`.
3. [ ] `netstack` as a corpus of the kernel's network, for both systems.
4. [ ] The programs that look into the kernel: against `netstack`, or left out with the reason.
5. [ ] The library: names, addresses, signals.

## Decisions

- 2026-12-27 (owner): the first version compares ZEUS with WEGA. Expectations kept in git, and both systems against them, are an increment of their own: 445.
- 2026-12-27 (owner): begun only when `checkall.sh -b` has passed on the merge of `zeus321update`.
- 2026-12-27 (owner): first 3.3, then 440, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.

## Not part of it

Tests in MAME (410), the corpora of 3.21 and 3.3; expectations kept in git (445).

## Log
