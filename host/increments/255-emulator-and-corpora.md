# 255 Extensions of the emulator and of the corpora, collected

## Status

open (after 250; planned 2026-12-24, owner). **Entries are added all the time**, by every increment that meets one; the work is done here in one go.

## Goal

One list of what a corpus cannot test today because the emulator (`host/z8k-emu`), the runner (`host/recon/corpusrun.py`), a model or a tool lacks a function. They are built together: every change
of the emulator or the runner makes the store `.corpus` cold (all corpora run again, about 2 hours), so not one by one between other work.

## Rules

- An entry names: what is missing, the program and the branch of its source (or the case) that waits for it, and how it was found. No entry without a witness; a guess is marked as one.
- The reason why a branch of a program is not reached stays in the program's `findings.json`; it names "increment 255" when it waits for an entry here.
- What stops the current work, or makes a result wrong (not only missing), is not collected but repaired at once.
- A decision against an entry (as for the devices in 176) stays here with its reason.

## Emulator (`host/z8k-emu`)

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| the core file of a process that dies by a signal | not named yet: to collect from the findings (adb works on a core made for the case) | README "Not modelled", 120 |
| the search permission of the directories along a path, for the user of the machine | no witness yet | README, "Users" |
| the limit of all the memory of a process (umemory); the traps of the MMU for other reasons | no witness yet | README |
| EDEADLOCK: two processes that wait for each other's locks do so for ever | no witness yet | README |
| ".." above a mounted directory; writing to a mounted file system | no witness yet | README |
| formatting a floppy (the format program of the 8-bit part) | tar: its format of a disk | 176 |

## Runner, models and tools

| What is missing | Who waits for it | Source of the entry |
|---|---|---|
| `mkmachine.py` for the kernel of ZEUS: the memory of the machine (process table and the rest) | whodo, mandbmgr: run on WEGA only; later every program that reads /dev/kmem on ZEUS (ps, pstat) | 235 |
| an answering peer for talk (`machine: line ttyN SCRIPT` could play it) | talk | 176 |
| going back over the start of a disk ("insert previous disk") | tar: backarchiv | 176; whether a case or the floppy model is missing is not measured |

## Decided against

- The devices mt, rd, cpu2 and usr1..6: no program has code of its own for them (owner 2026-12-21, table in `176-missing-devices.md`).

## Steps

1. Go through the reasons of the unreached branches in `compare/*/findings.json` (`coverage`) and complete the tables; sort by the number of branches an entry opens.
2. The owner decides what is built.
3. Build all of the emulator and the runner first, then write the cases, then one cold run of all corpora.

## Done when

- Every entry is built with its cases, or stands under "Decided against" with the reason; checkall is green.
