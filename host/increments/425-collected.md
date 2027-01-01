# 425 ZEUS/WEGA 4.0: the issues that belong to no other increment

## Status

open; after 420 (owner 2027-01-01). On the branch `zeus40`.

## Goal

The issues with the label `version:4.0` that no other increment of 4.0 takes are mended, or put off to a later release by the owner.

## Done when

- Each issue under Steps is closed (ISS-3), with its line in `CHANGELOG.md` and its corpus, or has another label with the reason.
- `gh issue list --label version:4.0` shows nothing that is in no increment.

## Read first

- The issues themselves; `host/HOWTO_reconstruct.md`, chapters 6 (the compiler), 8 and 9.

## Known

- #758, #759, #906 and #909 belong to 440 (#906 also to 430).

## Steps

1. [ ] #895: `scodgen`, "expression causes compiler loop" for `?:` in an operand of `&`.
2. [ ] #898: `codgen`, `cc` runs out of registers for a few very large expressions with longs.
3. [ ] #868: `ls -l` reads `/etc/passwd` anew for every file (it shows in the times of 441).
4. [ ] #902: `model` to `src/common`; it tells what the machine has.
5. [ ] #834: names of the kernel that agree in their first 8 characters. Done for the kernels with the network, which are linked without `-Ns`; to be looked at: the others.
6. [ ] #908: `host/tools/wegafs.py` makes one free block too many in the super block; corpora depend on it.
7. [ ] `checkall.sh -b`, the corpora of the programs changed.

The compiler comes first: what it builds changes with it. A new issue for 4.0 that fits nowhere else gets its line here.

## Decisions

- 2027-01-01 (owner): an increment of its own for these issues.

## Not part of it

The speed (441), the network (420, 430, 440).

## Log
