# Changelog

One entry per release, seen from the release before it. Each program in short form; a fixed bug names its issue.

## 3.21

### New Features

- **libc** `tzset` (ZEUS only): without TZ the zone, its names and the daylight flag come from `ftime` (the kernel); WEGA 3.1 took EST, EDT and 5 hours, and WEGA still does.
- **libc**, **include** `stdio.h`: stdio takes 40 open files (`_NFILE`); WEGA 3.1 took 20.
- **include** `termio.h`: `EXTB`; `EXTA` is 016 (on the P8000 both 19200 baud as before).
- **libc** `dial`, `undial` (new): a line to a remote through L-devices, the ACU described by the acucap data base (libacu).
- **libc** `crypt`: makes the key schedule itself; `setkey` is gone, `encrypt` only encrypts (one argument).
- **libc** `sys_errlist`: three messages more: "Deadlock imminent", "No such segment", "Profiling failed".
- **cpp**: names are significant to 64 characters (WEGA 3.1: 8).
- **popt**, **spopt**: no byte shift by 8 is rewritten in front of a jump; a call through a register (`@rN`) counts as a use of it; spopt writes the entries of a switch table as `.addr` (WEGA 3.1: `.long`).

### Fixed Bugs

- **libc** `ulimit`: calls the system call 64 (ulimit) in libc.a and slibc.a; WEGA 3.1 called 54 (ioctl) and 65 (#203).
- **include** `segio.h`: complete again; WEGA 3.1's ended in the middle of a comment after `CREAT`.
- **cpp**: the hexadecimal digits a to f (A to F) in `#if` have the values 10 to 15; WEGA 3.1 took 0 to 5.
- **popt**, **spopt**: a location name of more than 19 characters no longer overwrites the counters of `-d` (#78).

## WEGA 3.1 (2026-12-22)

WEGA 3.1 restored byte-identically from the sources (tag `v3.1-wega`).
