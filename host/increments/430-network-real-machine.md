# 430 ZEUS/WEGA 4.0: the network on the real machine

## Status

open; waits for time of the owner at the machine. On the branch `zeus40`.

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

## Steps

1. [ ] What the owner needs: disk or tape and floppies, a short list of the tests with their commands, the other end on Linux (`slattach`).
2. [ ] The tests, by the owner.
3. [ ] The ideas of 8.3, one after the other, each measured before and after: the short way of the characters to be sent on a SLIP line (the one for received characters is done, 410), `clokint` and the disk interrupt with interrupts on earlier (loss at 19200 baud), two output queues, more output at once from the pseudo terminal.

## Decisions

- 2026-12-26 (owner): the terminal driver stays in C.

## Not part of it

The network card (450).

## Log
