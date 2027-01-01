# 441 ZEUS/WEGA 4.0: the speed of the whole system

## Status

the tool and the row of tests are there (`host/perf`, 2026-12-29, brought forward by the owner), with the state to compare with; the measures of step 5 come after 440, when the owner says so. On the branch `zeus40`.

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

1. [x] (2026-12-29: 3 to 8 % faster than the real machine, with the RAM disk and with the disk; the table: `host/perf/README.md`) **Is MAME right?** The `dd` with the RAM disk (`rd.c`) in MAME against the 93 and 128 KB/s of the real machine. Only when they agree are profiles from MAME worth anything. The times of a disk are not taken from MAME.
2. [x] (2026-12-29, `host/perf/perf.py top`) **A profile of the kernel:** the program counter read at intervals by a script of MAME, summed up by function (`nm`); the kernel stays as it is. With the `dd`, and with the compilation of a program; WEGA and ZEUS.
3. [x] (2026-12-29, #393, by 3.3) **Count the disk:** the drivers count their commands, blocks and the ticks the disk is at work; `timex` shows them (#393).
4. [ ] (2026-12-29: the row of tests for MAME is there, `host/perf/guest/run`; the part of the Ingres build is not) **A yardstick:** fixed tasks with `timex` (compile a program, start `ls` 100 times, copy a large file, `find` over /usr) and a part of the Ingres build of 10 to 20 minutes.
5. [ ] **The measures,** one at a time, each measured before and after:
   - the expensive places of the read path that step 2 shows
   - read several blocks ahead when a file is read in order: only together with the order of the blocks on the disk (below)
   - more buffers (200, 300), with a look at swapping with several users on 1 MB
   - keep programs in memory (sticky bit: `sh`, `make`, the passes of `cc`); it takes the same memory as the buffers
   - `ls -l`: a name looked up once, not for every file (#868; owner 2026-12-29: with 4.0, not 3.3)
   - `vfork` of BSD for `sh`, `csh`, `make`, `cc`
   - the waiting loops of `disk.s` when writing
6. [ ] **The compiler,** last: the code it makes at the hot places; 10 % better code is about 5 % of the Ingres build for the programs, and some for the kernel.
7. [ ] The owner runs the yardstick on the real P8000, with the WDC emulator and, when possible, the original WDC. `CHANGELOG.md`.

Not planned: blocks of 1 KB (another format of the disks, `fsck`, `dump`, boot).

## First results (2026-12-29, MAME with the right clocks, seconds; `host/perf/results`)

| | WEGA, 4 MHz | ZEUS, 5.56 MHz | Where the kernel spends it |
|---|---|---|---|
| read a file of 1 MB | 13.2 | 8.4 | WEGA: 21 % `_mdin`, then `_getblk` and `_incore`, the search for a buffer: 20 %, on ZEUS 26 %; copying to the program 10 and 11 % |
| `ls -lR /usr` | 104 | 72 | `_namei` alone 22 and 21 % |
| 100 programs started | 9.1 | 7.4 | spread over `_exece`, `_copyseg`, `_newproc`, `_exit`; ZEUS: 17 % in `_fubyte` and `_subyte`, the arguments byte by byte |
| compile a program | 157 | 110 | the kernel has only 16 and 14 %: here the code of the passes counts |
| the same three times at once | 481 | 328 | it swaps with 1 MB, the kernel stays below 20 % |

- The disk of MAME answers at once, so nothing is idle here; on the real machine the waiting for the disk comes on top.
- `getblk` and `incore` (called by `breada` for every block) go through the chain of the same hash value, 17 chains for 100 buffers (`NHBUF`). With more buffers the chains get longer: `NHBUF` must grow with them.

## The order of the blocks on the disk (2026-12-29, calculated, not measured)

From the theory of operation of the WDC of the S8000 (github.com/OlliL/S8000, `CircuitDiagrams/S8000_WDC/THEORY_OF_OPERATION.md`) and the sources. It holds for that WDC; the SMD controller and the original WDC of the P8000 were not looked at.

- A track has 24 sectors, a revolution takes 16.7 ms, a sector 0.67 ms. The WDC looks for the sector before the wanted one, so a command for the very next sector comes too late and waits nearly a revolution.
- `mkfs` therefore puts the next block of a file 9 sectors further (`f_m` 9, `f_n` 72): about 6 ms for a block, at most some 80 KB/s.
- So the blocks of a file do not lie side by side, and several of them cannot be read with one command. Reading ahead in one command needs the distance 1.

| 8 blocks of a file, the disk alone | Time |
|---|---|
| now: distance 9, 8 commands | about 50 ms |
| distance 1, one command | about 14 ms |

- Both changes belong together: distance 1 with single commands costs nearly a revolution for each block, much slower than now.
- Then the CPU is the limit, on ZEUS with about 4 ms a block (`read` of `host/perf`): at best files read in order 1.5 times as fast.
- The buffers of the kernel do not lie side by side in memory, and a command of the WDC takes one address: one command for several blocks needs a piece of memory in one part, or a copy. The driver of WEGA (`md.c`) puts neighbouring blocks into one command already.
- The P8000 with the WDC emulator: nothing turns, so the distance is of no use; it only keeps `md.c` from putting blocks together.
- MAME hardly shows the gain, as its disk answers at once: count the commands and blocks (#393), and measure on the real machine.
- A disk that exists keeps its order: only a new file system, or its free list made anew, gets the other one.

## Decisions

- 2027-01-01 (owner): the number is 441 now (was 446), as the release 4.0 takes 445.
- 2026-12-29 (owner): an increment of its own; first measure, the changes after that.

## Log

- 2026-12-29: talked over with the owner; the measurements above are the owner's.
- 2026-12-29: `host/perf` made and tried on both systems, two full runs each.
- 2026-12-29: the clocks of the repeating block instructions put right in the MAME of the owner (branch `p8k-clean`), with the draft of a pull request. Next, when no MAME of the owner runs: build it, boot WEGA and ZEUS, repeat the calibration, record `host/perf/results` again, put the measured values into the draft.
- 2026-12-29: the counts of the disk (#393) are in the kernel, `host/perf` reads them. The whole row ran on both systems (MAME with the old clocks, so against `results/`):
  - `raw`: 4143 blocks in 559 commands on WEGA, 4121 in 537 on ZEUS, 8 blocks in most commands. `read`, `copy`, `find`, `comp`: one block in each command, on both. So reading ahead several blocks in one command has something to gain.
  - `write` (reads `/dev/rz`, writes a file): 4207 blocks in 2415 commands on WEGA. `comp3`: 14977 blocks in 6512 commands, most of it swapping.
  - Counting costs time: 1 to 1.5 % everywhere, 2 to 3 % in `read`, `write`, `copy`. Most of it is `clokint`, which looks at all 8 entries at each tick, also when no disk is at work: 1.8 % -> 3.2 % of the time on WEGA, 1.2 % -> 2.3 % on ZEUS. The rest is in the start of the command (`mdstart`, `smdstart`), about 0.07 to 0.09 ms each. Not mended yet; the source is that of 3.3.
- 2026-12-29: the MAME with the right clocks is built; WEGA and ZEUS boot in it and the whole row runs. The calibration is repeated (`host/perf/README.md`): all four `dd` are 3 to 8 % faster than on the real machine (`/dev/rz` against the IDE disk), before /dev/rz was 38 % and /dev/z 20 % slower. With the same kernel `raw` takes 41 % less
  time on WEGA, `read`, `write`, `copy` 19 to 26 %, everything else on both systems up to 7 %.
- 2026-12-29: `clokint` mended by 3.3 (#393), measured in the new MAME before and after: 3.2 % -> 1.7 % of the time of `cpu` on WEGA, 2.3 % -> 1.3 % on ZEUS; most tests take 1 to 2 % less, the counts of commands and blocks are the same in `raw`.
  `ls` is 1 % slower on both, by the program, not by the kernel: since step 6 of 310 it does not keep `/etc/passwd` open, and it opens it for every file (#868; to be mended, it shows in `namei`). `results/` recorded again with this kernel and these programs.
- 2026-12-29: the order of the blocks is no longer "low": it is the condition for reading ahead (owner; the chapter above).
