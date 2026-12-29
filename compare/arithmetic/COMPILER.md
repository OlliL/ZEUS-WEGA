# arithmetic: the compiler v0y

/usr/games/arithmetic of ZEUS 3.21 (08/81) is byte-identical with `ccv0y -O -:a-H` and libc-v25 (`src/common/cmd/games/Makefile`; `codesz` sets the code size of the header).
v0y is v0z with four changes; the mechanism: old/OLDCC.md, "v0y (08/81, arithmetic only)"; the measurements: old/OLDCC_LOG.md, 2026-12-24.

| Switch | Pass | What it does | Witness |
|---|---|---|---|
| `OLD_D22` | cparse, codgen | a double argument in rq4 | score |
| `OLD_D12M` | cparse | equal double constants are not merged | data: 0. of score and of delete |
| `OLD_D2A1` | codgen | the scratch word of an assignment memory to memory from rr0 is r1 | main, twice |
| `OLD_CASY` | cas | an EPU instruction with two float registers carries the size field | score, `fdiv f0,f1` |

Fitted (owner's exception): the last three have no witness outside arithmetic. Not possible in v0z: adventure and nplz have r0 for `OLD_D2A1`.
