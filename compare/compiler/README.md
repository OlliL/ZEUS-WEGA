The inputs of the corpora of the compiler passes and assemblers (increment 301): cpp, cparse, scparse, gopt, codgen, scodgen, popt, spopt, cas, as, plzsys, plzcg. No source of the tree in it.

| here | what |
|---|---|
| PASS/ | sources, each kept because it reaches a branch of the pass no other one reaches (random and changed programs, and some written by hand); `runs`: further runs of a file, `FILE PASS ARGS`; `skip`: runs left out: what they print holds addresses of the program (codgen `-eee`, the debug output of gopt) or an argument the option does not take (as `-f`) |
| include/ | the headers in place of usr/include |
| passes.py | makes the cases of them; the native passes before the one under test prepare its input |
| tools/ | how the files were found: `covset.py` (branches reached, by gcov, of the host passes built with `--coverage` in `build/`, not in git), `gen.py`, `genplz.py`, `base/` (intermediate code the generator changes); what they were chosen from: `cas/`, `as/`, `plzsys/` (the generators and tables of the corpora up to 3.21; `as/mk*.py` measured them on the originals). No corpus runs any of it |

Branches reached: `host/increments/315-corpora-again.md` (first round: 301).
