# 430 ZEUS/WEGA 4.0: the network on the real machine

## Status

open; after 440 (owner 2026-12-27): the machine gets the real 4.0, with 3.3 in it. Then it waits for time of the owner at the machine. On the branch `zeus40`.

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

## Steps

1. [ ] What the owner needs: disk or tape and floppies, a short list of the tests with their commands, the other end on Linux (`slattach`).
2. [ ] The tests, by the owner. Among them the transfer of K5JB again: about 100 KB from the P8000 by ftp, `tty4`, SLIP, 9600 baud.
3. [ ] The ideas of 8.3, one after the other, each measured before and after: 19200 baud on `tty0` to `tty3` of WEGA (concept 8.4: does the Z80 of the real 8 bit board keep up?), two output queues, more output at once from the pseudo terminal.

## Decisions

- 2026-12-26 (owner): the terminal driver stays in C.
- 2026-12-27 (owner): first 3.3, then 440, then the rest. The P8000 is set up anew only with the real 4.0, which needs 3.3.

## Not part of it

The network card (450).

## Log
