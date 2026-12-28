# host/recon: the corpora, and the notes on the sources

- `compare/NAME/corpus.py`: the corpus of a program, run by `host/tools/corpus.sh NAME`;
- `compare/NAME/findings.json`: per function file, status and a note for an odd source form, a guessed name, dead code; `FINDINGS.md` is generated from it
  (`findings.py NAME`; `findings.py -w`: of all programs);
- `compare/NAME/progcfg.py`: the settings of the reconstruction (NAME, ORIG, MODULES ...); `basecmp.py`, `baserec.py` read it;
- `compare/NAME/SYSIII.md` (where it exists): what the source has that System III has not.

| Script | Purpose |
|---|---|
| `corpusref.py` | the corpora (through `host/tools/corpus.sh`): recorded results `compare/NAME/expected.txt`, record and check; the host program against the native one |
| `corpusrun.py` | one run of a case (head comment: the case format, the fields of `corpus.py`) |
| `casefile.py` | the cases of a `tests.txt` |
| `corpusc.py`, `dospre.py`, `dumppre.py` | inputs of the corpora: the compiler passes, the dos programs, dump and its relatives |
| `findings.py PROG` | `FINDINGS.md` from `findings.json` |
| `progcfg.py` | loads the settings of a program |
| `basecmp.py rank/diff/merge` | every function against the function of the same name in System III, V7, BSD, Plexus, System V (increment 171) |
| `basetry.py`, `baserec.py`, `bases.json` | the base of every function and the places that differ from it (`baserec.py groups -w`: into `host/ODD_FORMS.md`) |
| `oddscan.py [-v] [-b] [PREFIX ...]` | the functions with a form that looks bent for the bytes; with the three above the start of increment 306 |

The tools of the reconstruction (setup.py, libc.py, strictcmp.py, fnc.py, odis.py, framemap.py, plzdec.py, the switch matrix ...) and the old compilers went in increment 302. They stand in the
branch `zeus321` and in the history: `git show 99343be5c:host/recon/README.md`.
