# Changelog

One entry per release, seen from the release before it. Each program in short form; a fixed bug names its issue.

## 3.21

### New Features

- **libc** `tzset`: without TZ the zone, its names and the daylight flag come from `ftime` (the kernel); WEGA 3.1 took EST, EDT and 5 hours.
- **libc** `sys_errlist`: three messages more: "Deadlock imminent", "No such segment", "Profiling failed".

### Fixed Bugs

- **libc** `ulimit`: calls the system call 64 (ulimit) in libc.a and slibc.a; WEGA 3.1 called 54 (ioctl) and 65 (#203).

## WEGA 3.1 (2026-12-22)

WEGA 3.1 restored byte-identically from the sources (tag `v3.1-wega`).
