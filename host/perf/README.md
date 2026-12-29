# host/perf: how fast is the system, and where does the time go?

A fixed row of tests, run in MAME on the kernel and the programs of a build (increment 446). It shows whether a change made something slower, and which function of the kernel is the reason. The kernel is not changed for it.

    P=/tmp/wega_check.z40                                                   # a build of checkall.sh -b, kept
    python3 host/perf/perf.py disk wega --built $P --out WORK               # the disk; ZEUS: --tape TAPE.tap (host/tapes/mktape.py)
    python3 host/perf/perf.py run wega WORK                                 # about 2 minutes, ZEUS 10 to 12; or only some: run wega WORK read exec
    python3 host/perf/perf.py compare host/perf/results/wega.csv WORK/result.csv
    python3 host/perf/perf.py top WORK read                                 # the functions of the kernel, in the test read

`--kernel FILE` takes another kernel than that of the build, to try a change. WORK is any directory outside of the repository. Only one MAME at a time.

## What is measured

- **Time**: that of the machine, not of the host. A test writes `@@B NAME` and `@@E NAME` to the console; `perf.lua` reads them at the port of the console and takes the time of the emulated machine.
- **Profile**: every 0.997 ms `perf.lua` reads the program counter of the CPU and whether it is in the kernel or in a program. `top` sums it up by the names of `nm`; a static function counts for the one before it.
- **Figures of the kernel**: `timex` prints them after each test (blocks read and written, swapping, changes of the process, system calls). They say why a time has changed.
- **The disk**: `disk0 I/O` are the commands to the drive, `disk0 blocks` the blocks they moved, swapping and the raw device included (`block reads` counts only what went through the buffers), `disk0 busy` the share of the time a command was at work. Blocks divided by commands shows how many go in one command.

`WORK/result.csv` has it all, `WORK/console.txt` what the machine printed, `WORK/prof` the samples.

`compare` marks a test that has become slower by more than 2 % (`comp3`: 6 %, `--limit`) and then ends with exit status 1. Two runs of the same kernel differ by up to 1.6 % on WEGA and 0.6 % on ZEUS, `comp3` by up to 4.2 %, as it swaps.
`results/` holds the state to compare with: 2026-12-29, the kernels without the network of 4.0 (`22177905a`), the MAME with the right clocks (below), 1 MB on WEGA, the standard number of buffers. A new one goes in only with a change that is meant, with its reason in the commit.

## The tests (`guest/run`)

| Test | What it does | It shows |
|---|---|---|
| cpu | loops with characters, `int` and `long` | the compiler, the libraries |
| sysc | 5000 times `getpid` and `lseek` | the way into the kernel and back |
| ping | a character to and fro through two pipes, 1000 times | pipes, changes of the process |
| fork, exec | 100 processes, without and with a small program | the start of programs |
| read | a file of 1 MB once | the way of a block from the disk |
| raw | 2 MB of /dev/rz | the driver alone |
| again | 16 KB, 60 times: they stay in the buffers | the search for a buffer |
| write, copy | a file of 1 MB, from /dev/rz and from a file | the way of a block to the disk |
| find, ls | all of /usr | directories, inodes |
| comp | `cc -O -c` of `comp.c` | what one does all day |
| comp3 | the same three times at once | memory, swapping |

`update` and `cron` are stopped, as they would come at another moment in each run. `comp.c` is a copy of `sort.c` that stays as it is (2026-12-29): the task must be the same in every run.

## How far can it be trusted?

- **The CPU**: on WEGA with a RAM disk (test `ramdisk`: a kernel with `dev/rd.c`, `--ram 4m`), against what the owner measured on the real P8000 with the same `dd` (www.pofo.de/P8000/wdcemu.php), in KB/s:

  | | MAME before | MAME now | the real machine |
  |---|---|---|---|
  | a file on the RAM disk | 95 | 100 | 93 |
  | /dev/rd0 | 121 | 135 | 128 |
  | /dev/z | 80 | 104 | 99 to 101 (WDC emulator) |
  | /dev/rz | 139 | 237 | 180 to 224 (WDC emulator) |

  So MAME is now 3 to 8 % faster than the real machine (/dev/rz: than with an IDE disk in the WDC emulator; the 180 are with an SD card). A likely reason, not proven: it does not add the clocks of segmented addresses.
- **The MAME it needs**: that of the owner, branch `p8k-clean` from d78b66724c4 on (`PULL_REQUEST_z8000_cycles.md` there). "MAME before" counted the 11 clocks of overhead of a repeating block instruction for every element (`inirb`: 21 clocks a byte instead of 10),
  so the transfer from and to the WDC took twice its real share. Figures of the two cannot be compared: `raw` takes 41 % less time now, `read`, `write` and `copy` 19 to 26 %, the others up to 5 %.
- **The disk** of MAME answers at once: no heads, no turning. It is like the WDC emulator, not like the old WDC. What saves accesses to the disk brings more on the real machine than here; the figures of the kernel show it.
- /dev/rrd0 is not in the table: its first opening tests all of the RAM, 38 of the 44 seconds.
