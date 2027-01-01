# host/recon: the corpora, and the notes on the sources

- `compare/NAME/corpus.py`: the corpus of a program, run by `host/tools/corpus.sh NAME`;
- `compare/NAME/findings.json`: per function file, status and a note for an odd source form, a guessed name, dead code; `FINDINGS.md` is generated from it
  (`findings.py NAME`; `findings.py -w`: of all programs);
- `compare/NAME/progcfg.py`: the settings of the reconstruction (NAME, ORIG, MODULES ...);
- `compare/NAME/SYSIII.md` (where it exists): what the source has that System III has not.

| Script | Purpose |
|---|---|
| `corpusref.py` | the corpora (through `host/tools/corpus.sh`): recorded results `compare/NAME/expected.txt`, record and check; the host program against the native one |
| `corpusrun.py` | one run of a case (head comment: the case format, the fields of `corpus.py`) |
| `casefile.py` | the cases of a `tests.txt` |
| `dospre.py`, `dumppre.py` | inputs of the corpora: the dos programs, dump and its relatives |
| `corpusc.py` | runs a program of the root for the generators of `compare/objects` |
| `findings.py PROG` | `FINDINGS.md` from `findings.json` |
| `progcfg.py` | loads the settings of a program |
| `basecmp.py rank/diff/merge` | every function against the function of the same name in System III, V7, BSD, Plexus, System V (increment 171) |
| `basetry.py`, `baserec.py`, `bases.json` | the base of every function and the places that differ from it (`baserec.py groups -w`: into `host/ODD_FORMS.md`) |
| `oddscan.py [-v] [-b] [PREFIX ...]` | the functions with a form that looks bent for the bytes; with the three above the start of increment 306 |

## Reconstructing a program

The way: `host/HOWTO_reconstruct.md`, chapters 3 and 5. The original lies below `ORIG_ROOT` (`host/tools/paths.sh`, or the field of `progcfg.py`); the compiler is that of `WEGA_ROOT`, the system built here. `RECON_PROG=NAME` names the program.

| Script | Purpose |
|---|---|
| `setup.py NAME [ORIG]` | the start: SCCS lines, the source of System III, `progcfg.py`, the inventory, the first `findings.json` |
| `inventory.py`, `own_table.py`, `own_table_seg2.py` | function starts and call graph of an original, the first `findings.json` (seg2: several code segments) |
| `odis.py NAME` or `LO HI`, `odisc.py` | the original code of a function; `odisc.py`: of a program with several code segments (gopt), compact (calls, strings, size) |
| `fnc.py FILE.c FUNC ...`, `fncheck.py DRAFT LO HI` | our function against the original, masked: a line per function, the diff in a file; a draft against a range |
| `formtry.py`, `srctry.py`, `vt.py` (`vtspec_*.py`) | many source forms of one function tried at once |
| `strictcmp.py [-m] [-c] [-v NAME]`, `segcmp.py`, `seglstcmp.py`, `modcheck.py` | every function of the linked program (segmented: with several code segments, with one; one module alone) against the original |
| `framemap.py`, `blockmap.py`, `callcmp.py`, `regdiff.py`, `idiff.py`, `paramreload.py`, `reloaddiff.py` | frame offsets, blocks, call traces, registers, reloads of parameters: what kind of difference it is |
| `modmap.py`, `dataname.py`, `datastr.py`, `srcorder.py` | the module of every function, the data address of every global, the strings, the order of the functions |
| `rename.py OLD NEW` | a name everywhere: sources, tables, notes |
| `zcode.py` | instruction lists and the two normal forms (masked, strict) |
| `plzdec.py SYM ...`, `plzcmp.py`, `plzdata.py`, `plzcat.py`, `plzinv.py` | PLZ/SYS programs: decompiler, comparison, data, the patterns of plzcg, the inventory |
| `../tools/bincmp.py`, `cmpmod.py`, `swcmp.py`, `casmap.py`, `casyacc.py`, `cmpyacc.py` | a whole program; a segmented module; switch statements; the modules of a segmented program; the grammar out of the tables of yacc |

Gone in increment 302, with the old compilers and the old versions of libc: the dating, the switch matrix, libc.py, coverage.py (`git show 99343be5c:host/recon/README.md`).
