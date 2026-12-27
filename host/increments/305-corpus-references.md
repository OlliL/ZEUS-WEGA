# 305 ZEUS/WEGA 3.3: the expectations of the corpora in git

## Status

open; after 300, before 310 (owner 2026-12-27).

## Goal

The corpora take what they expect no more from a run of the original ZEUS 3.21 or WEGA 3.1: it stands in git. Then neither a test nor a build needs an original binary, and a repair (310) changes an
expectation where everybody can see it (V33-7).

## Done when

- A full checkall is green without `tmp/wega31_root`, `tmp/zeus321_root`, `tmp/zeus321update_root`.
- The root a corpus runs in is made from our `make install`.
- The expectations are in git, and their size does not hurt: an upper limit, decided before anything is recorded.
- A case that fails still shows what is different, not only that something is.

## Known

- Recorded as they are, the results are far too large for git: the store `.corpus` of a checkout holds 1.6 to 6 GB (inputs and results). Something clever is needed; that is the first step here, not the recording.
- `cases/`, `tests.txt` and the marks `differs.SYSTEM.json` are in git already (`compare/`: 17 MB).

## Steps

1. [ ] Measure: the results by program, kind (stdout, stderr, exit status, files left behind) and size; how much is the same in both systems and in many cases; how much each program would need as text, compressed, as a checksum.
2. [ ] The form, decided by the owner. To be weighed:
   - small results as text, large ones only as a checksum; one packed file per program instead of one per case;
   - each different result once, by its content; for ZEUS and WEGA only what differs between them;
   - for results with a checksum only: the text is made again when a case fails, by the last version that passed (a tag, the store), so that the difference can be shown;
   - the compiler corpora (the largest): host against native directly on the sources of the tree, only a small frozen set of inputs with recorded results (V33-5);
   - the recordings in a repository of their own (a submodule) or as a file of a release, only the list of the checksums here.
3. [ ] The root of the corpora from `make install`; what it still took from the original root (files, devices, modes) comes from the sources or from the case.
4. [ ] corpusrun.py: record, compare, change an expectation with its reason.
5. [ ] The recording, from the state of 300, step 3e, that passed against the originals.
6. [ ] The originals out of `paths.sh`, checkall and the documents.

## Decisions

- 2026-12-27 (owner): the expectations against ZEUS and WEGA 3.21 end; they are checked into git, in a form that does not make it huge.

## Log
