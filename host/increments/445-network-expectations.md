# 445 ZEUS/WEGA 4.0: the corpora of the network against expectations

## Status

open; waits for the way 3.3 keeps the results of the corpora (an idea of the owner, not designed yet, no increment of its own). On the branch `zeus40`.

## Goal

ZEUS and WEGA are each compared with an expectation that stands in git, no longer with each other: a fault both have is found too.

## Done when

- Every corpus of 420 has its expectations in git, and both systems run against them.

## Read first

- `420-network-corpora.md`; `host/HOWTO_reconstruct.md`, chapter 7; what 3.3 has decided about the kept results.

## Known

- The plan for 3.3: the results of the corpora are kept and checked in, later runs compare only with them. The network takes the same way, not one of its own.
- A result that is only recorded holds the faults of the day it was made: it must be checked with the man page once before it counts as the expectation.

## Steps

1. [ ] Take over the way of 3.3 (it comes by the merge, GIT-2).
2. [ ] Make the expectations of the network programs, check them with the man pages, check them in.
3. [ ] Run ZEUS and WEGA against them; the comparison of the two with each other goes.

## Decisions

- 2026-12-27 (owner): an increment after 420, as the way of 3.3 is not designed yet.

## Log
