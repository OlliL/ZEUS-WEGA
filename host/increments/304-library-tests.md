# 304 ZEUS/WEGA 3.3: tests for what no corpus reaches

## Status

open; after 302.

## Goal

The functions of the libraries no program uses get small test programs with a corpus (V33-6), `taper` gets a corpus.

## Done when

- Every function of the libraries of `/lib` and `/usr/lib` is used by a program with a corpus or by a test program.
- `taper` has a corpus. Both are recorded (`expected.txt`) and stand in `compare/CORPORA`.

## Steps

1. [ ] The list: the functions of every library no program links.
2. [ ] The test programs, their sources beside their corpus, compiled in the case with the compiler and the libraries of the system.
3. [ ] The corpus of taper.

## Decisions

- 2026-12-28 (owner): an increment of its own, until then the rest of step 3f of 300.

## Log
