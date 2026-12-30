# 319 ZEUS/WEGA 3.3: the clock module with the Epson RTC-72421

## Status

done 2026-12-30: tested by the owner on the real P8000 with both clock modules and without one. The full run (CHECK-4) is not made; it comes at the latest with 350.

## Goal

Kernel and `sa.timer` support both clock modules, U130 and RTC-72421, and find out which one is there (issue #899). Until now the driver of 2009 lay in `contrib/wega/standalone/sa.timer` and was put into the kernel by hand.

## Decisions

- Subdirectories (owner): `src/wega/uts/dev/clock` finds and reads (kernel, `sa.timer`), `src/wega/cmd/standalone/sa.timer` holds the dialogue and what sets the clocks. No copy of a source; the kernel holds nothing that sets a clock.
- `contrib/wega/standalone` is deleted (owner): its `make instkern` puts old modules into `LIB1`. The BSD licence of 2009 stays in the sources that come from it (owner).
- Of pull request #2 of OlliL/P8000 all is taken over but the write test of register F: a change of its 24/12 bit can destroy hour, day, month and year (Epson, RTC-72421/72423 Application Manual, page 15). Register E is tested. The upper four bits
  of a byte read are open, they are not looked at.
- The U130 is read by the code of 3.3 (#735), not by that of the pull request.
- No MAME (owner).

## Steps

1. [x] The driver; `compare/kern`: the cases `clock` (U130) and `rtc`.
2. [x] `sa.timer`. No corpus: it runs without a system. Tried by hand, linked with the libc and a model of the chip: date, time, leap year, 2000, day of the week, empty battery, no clock, a clock that stands; for the U130 the same key strokes as before.
3. [x] `checkall -b` (CHECK-1): green on 6d81b1d25; the 14 floppies and the start disk hold everything (`sa.timer` 4000 bytes, before 2682; the kernel 640 more).
4. [x] `datem` does not ask when the time came from the clock module: `iinit` sets bit 4 of `hwopt` (c_spare1 of `syscon`), only for a valid time; the years from 2000 on (#901). Corpus `datem`, `machine: board` with SPARE.
5. [x] The real P8000 (owner): with the RTC-72421, with the U130, without a clock; start, set, start again. Then #899 is closed.
6. [x] Pull request #2 of OlliL/P8000 is closed, with the commit.

## Log

- 2026-12-30: begun. Found in `sa.timer` and mended, as its output was written new: #900.
- 2026-12-30 (owner, on the real P8000): with the RTC-72421: `sa.timer`, the start of the kernel, `datem` without a question; the time is kept while the machine is off (registers read with `PR` of the monitor). Without a clock: `sa.timer` and `datem` as meant. Once the RTC had no valid time after the card had been taken out, with a battery of 2.9 V; the cause is open.
- 2026-12-30: `sa.timer` takes only a complete date and time (#903). Tried with the model of the chip.
- 2026-12-30 (owner, on the real P8000): the loss of the time of the RTC-72421 was a loose pin of its battery holder: all registers were 0, the driver was right to refuse it. The U130 without a battery starts at 1.1.2000 0:00 (seen twice): counts as not set. Both kernels say 3.3.
- 2026-12-30 (owner): DEL deletes the whole line at the prompt of the boot program and in the stand-alone programs, as in the original; a change of it was taken back (#904): a real terminal sends other keys.
- 2026-12-30 (owner): all tests on the real P8000 as meant. #899 and the pull request closed. 320 is not begun: the owner says when.
