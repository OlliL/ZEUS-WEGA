# 446 ZEUS/WEGA 4.0: the speed of the whole system

## Status

open; after 440, begins when the owner says so. On the branch `zeus40`. So far only talked over, and read in the sources: nothing measured by us, nothing changed.

## Goal

Programs start, compile and read files faster on the same machine. It is measured first where the time goes; then one thing at a time is changed and measured again.

## Done when

- It is known by measurement where the time goes when a file is read and when a program is compiled, on both systems.
- Every measure below is either in, with its gain in the log, or rejected with the reason.
- A part of the Ingres build has run on the real P8000 before and after.

## Read first

- `concepts/network.md`, 8.1 (the rules: measure, C stays C, assembler only for few small functions); `410-network-measure.md` (how was measured in MAME)
- `src/common/uts/sys/{rdwri,slp,trap}.c`, `src/{wega,zeus}/uts/dev/bio.c`, `src/wega/uts/dev/{md.c,disk.s,rd.c}`, `src/common/cmd/timex.c`
- Issues #393 (`timex`: disk0 to disk3 are never counted), #739 (idle and kernel time were exchanged in WEGA 3.1)

## Known

### The Ingres build (github.com/OlliL/P8000_Ingres, README)

By the owner on the real P8000, about 2007: 1 MB, the standard kernel, the original WDC. real 6:20:26, user 3:13:18, sys 1:10:47.

**WEGA of that time exchanged idle and kernel time (#739).** Read the right way round:

| `timex` printed | It is | Share | Time |
|---|---|---|---|
| cpu user 51 % | the programs, most of it the passes of the compiler | 51 % | 3:13 |
| cpu idle 28 % | the **kernel** | 28 % | about 1:47 |
| cpu sys 22 % | **idle** | 22 % | about 1:24 |
| wait bio 5 % | kernel at work while a process waits for the disk; says nothing about idle time | | |

- 564333 blocks read from the disk (289 MB), 83648 written; 1295490 reads asked of the buffers, 56 % found there. `read` of the programs brought only 56 MB, directories 130609 blocks, inodes at most 160551:
  most of the rest is probably the loading of programs, again and again (a guess).
- 334 times swapped in, 259 out: next to nothing, with 1 MB.
- About 4 ms of kernel time for each block asked of the buffers, read or written.

### The disks (www.pofo.de/P8000/wdcemu.php)

Measured by the owner in WEGA on the real machine, `dd` with 4 KB; milliseconds for a block of 512 bytes, in brackets KB/s:

| | WDC, MR-535 | WDC emulator, PATA | WDC emulator, SD card | RAM disk |
|---|---|---|---|---|
| a file in /z | 10.6 (47.16) | 6.8 (73.25) | 6.7 (74.53) | 5.4 (93.09) |
| /dev/z, by the buffers | 8.6 (58.34) | 5.0 (99.48) | 5.0 (100.91) | 3.9 (128.00) |
| /dev/rz, without them | 4.4 (113.69) | 2.2 (224.11) | 2.8 (179.89) | 3.8 (132.35) |

- With the emulator the CPU is the limit: a disk that takes no time at all would bring only about 20 % more. With the original WDC half of the time is the disk.
- Copying is about 1.2 ms of the 5.4 of the RAM disk (counted: twice `ldir`, 4 MHz). Where the other 4 ms go is not known.
- Eight blocks at once (raw) are about twice as fast as single ones.

### The sources

- The searches for buffers, inodes and sleeping processes go by hash tables already; large pieces are copied with `ldir`.
- WEGA has 100 buffers by default (50 KB, `sysparm.h`), 5 pools of at most 127 are possible.
- `md.c` puts up to 8 neighbouring blocks into one command, but `breada()` reads only one block ahead.
- No DMA: the CPU fetches every byte with `inirb` (about 1.3 ms a block, counted) and waits in a loop until the WDC takes a command and the data to be written (`disk.s`).
- `fork` copies the whole process, also when `exec` follows at once.

## Steps

1. [ ] **Is MAME right?** The `dd` with the RAM disk (`rd.c`) in MAME against the 93 and 128 KB/s of the real machine. Only when they agree are profiles from MAME worth anything. The times of a disk are not taken from MAME.
2. [ ] **A profile of the kernel:** the program counter read at intervals by a script of MAME, summed up by function (`nm`); the kernel stays as it is. With the `dd`, and with the compilation of a program; WEGA and ZEUS.
3. [ ] **Count the disk:** the drivers count their commands, blocks and the ticks the disk is at work; `timex` shows them (#393).
4. [ ] **A yardstick:** fixed tasks with `timex` (compile a program, start `ls` 100 times, copy a large file, `find` over /usr) and a part of the Ingres build of 10 to 20 minutes.
5. [ ] **The measures,** one at a time, each measured before and after:
   - the expensive places of the read path that step 2 shows
   - read several blocks ahead when a file is read in order
   - more buffers (200, 300), with a look at swapping with several users on 1 MB
   - keep programs in memory (sticky bit: `sh`, `make`, the passes of `cc`); it takes the same memory as the buffers
   - `vfork` of BSD for `sh`, `csh`, `make`, `cc`
   - the waiting loops of `disk.s` when writing
6. [ ] **The compiler,** last: the code it makes at the hot places; 10 % better code is about 5 % of the Ingres build for the programs, and some for the kernel.
7. [ ] The owner runs the yardstick on the real P8000, with the WDC emulator and, when possible, the original WDC. `CHANGELOG.md`.

Not planned: blocks of 1 KB (another format of the disks, `fsck`, `dump`, boot). Low: the order of the blocks on the disk, it helps only with the original WDC.

## Decisions

- 2026-12-29 (owner): an increment of its own, 446; first measure, the changes after that.

## Log

- 2026-12-29: talked over with the owner; the measurements above are the owner's.
