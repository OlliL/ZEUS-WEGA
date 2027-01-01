# 420 ZEUS/WEGA 4.0: corpora of the network programs

## Status

open; after 415 (owner 2026-12-27), on the branch `zeus40`.

## Goal

A change of the network, its library or its programs is checked by a run that needs nobody to look at it.

## Done when

- `arp`, `ftp`, `ftpd`, `ifconfig`, `inetd`, `netstat`, `ping`, `route`, `slattach`, `telnet`, `telnetd` have a corpus or a reason why not, with their line in `compare/CORPORA`.
- `compare/uts/netstack` runs in `checkall`.
- The expected results stand in git (`compare/NAME/expected.txt`) and both systems run against them; each was checked once with the man page, as a recorded result holds the faults of its day.

## Read first

- `host/HOWTO_reconstruct.md`, chapter 7; `compare/README.md`; `host/z8k-emu/README.md`, "Network (ZEUS/WEGA 4.0)"; `concepts/network.md` 9.4.

## Known

- There is no original to compare with: the programs come from 2.11BSD. Both systems are made from one source, so comparing them with each other does not find a fault of that source: the expectations do.
- Under `z8k-emu` the sockets are those of the host. `ping` needs a right of the host; `ifconfig`, `route`, `netstat`, `slattach` do not find what they ask for there.

## Steps

1. [ ] The way of 3.3 (`host/tools/corpus.sh`, `expected.txt`; `compare/README.md`) for programs of the network; how ports and time do not disturb runs at the same time.
2. [ ] The servers and clients: `inetd`, `telnetd`, `ftpd`, `ftp`, `telnet`.
3. [ ] `netstack` as a corpus of the kernel's network, for both systems.
4. [ ] The programs that look into the kernel: against `netstack`, or left out with the reason.
5. [ ] The library: names, addresses, signals.
6. [ ] Every recorded result checked with the man page (from the former 445).

## Decisions

- 2027-01-01 (owner): the expectations in git are part of this increment, as 3.3 has the way for them; the increment for them (the old 445) is deleted. Before (2026-12-27) the first version was to compare ZEUS with WEGA only.
- 2026-12-27 (owner): begun only when `checkall.sh -b` has passed on the merge of `zeus321update`.
- 2026-12-27 (owner): first 3.3, then 415, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.

## Not part of it

Tests in MAME (410), the corpora of 3.21 and 3.3.

## Log
