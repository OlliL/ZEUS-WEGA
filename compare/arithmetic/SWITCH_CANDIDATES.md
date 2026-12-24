# arithmetic (ZEUS 3.21): candidates for the compiler

Measured 2026-12-24 on ccv0p -O with single switches of its codgen taken out (in copies, no pass changed). The best set, ccv0p without D16A, D3AW and D3KC, leaves
two blocks and 8 bytes of data; craps, quiz, fortune, wump stay byte-identical with it (their objects do not change).

| | Behaviour | Mechanism, pass | Witnesses | Status |
|---|---|---|---|---|
| K1 | `++k%20`: `inc` in the frame, not ld, inc, ld | no D16A (codgen) | main, 0x278 | measured: gone without D16A |
| K2 | skrand: one load of the parameter less | no D3AW and no D3KC, both needed (codgen) | skrand, 0x3a8 of the build | measured: gone without both |
| K3 | `left[range] = left[i]; right[range++] = right[j]` over r1, though r0 is free | unknown (codgen, getreg); none of the 55 switches of v0p taken out one at a time gives r1 (D3J, D3K, D3KR: the pass does not build without; D6T: no object) | main, 0x21e, 0x232 | candidate; V7, System III, Plexus, System V and the BSDs have the same two lines |
| K4 | two double constants 0.0 at the start of the data, ours has one (data 1032, 1024) | guess: the constant of `rights + wrongs == 0.` is written although the compare does not use it; D12K writes the constants at their statements | data, offset 92 | candidate |

Not the reason: a mixture of the passes (cparse of v0, v0p, v1 with codgen of v0, v0a, v0p, v0z, v1, v1c, v1j, v1l; popt of v0p).
