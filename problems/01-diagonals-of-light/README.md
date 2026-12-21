# F. Diagonals of Light

| | |
|---|---|
| Contest | Ramadan Marathon 2025, ICPC Assiut Community (`group/MEqF8b6wBT`), problem F |
| Problem link | https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/F |
| Polygon short name | `icpc-assiut-ramadan-marathon-2025-the-lantern-path` |
| Limits | 1 s / 256 MB |
| Tags (Polygon) | brute force, diagonals, frequency, matrices |
| Difficulty | ~800 (my estimate: warm-up problem of a 26-problem marathon) |
| Solvers (contest dashboard) | 127 |

## What this shows

The whole problem is one observation: a cell is lit iff one of its **two diagonals**
contains an originally lit cell. Two boolean arrays, one pass over the grid. It is also the
problem where the statement's own wording ("only the original lanterns spread their light")
is a trap that catches the natural iterative solution, which over-lights the grid.

## Files

```
statement.md / statement.tex   statement as published (md is a clean conversion of the tex)
solutions/main.cpp             model solution, O(n*m) per test with O(1) timestamp clear
solutions/wa_bfs.cpp           tagged WA: iterative BFS spread from newly lit lanterns
solutions/wa_only_main_diag.cpp tagged WA: forgets the anti-diagonal (i + j)
solutions/tle_bruteforce.cpp   tagged TLE: walks 4 diagonal rays per lit cell, O(n*m*max(n,m))
generators/                    five generators: random at three size scales, exhaustive
                               4x4 enumeration, and a "forced zero diagonal" case
validator.cpp                  input validator
checker.cpp                    stock testlib lcmp (token comparison) - nothing custom here
testplan.md                    the 23 tests, generator command per test, what each kills
samples/01.in, 01.out          the statement sample
validator-tests/               five inputs (valid/invalid/invalid/invalid/invalid)
editorial.md                   idea, proof, complexity, and the wrong solutions this set kills
```

## Honest gaps

- **Wrong/TLE solutions were added for this repo.** The original Polygon package shipped only
  `main`. `wa_bfs.cpp`, `wa_only_main_diag.cpp`, and `tle_bruteforce.cpp` were added to
  demonstrate and verify the traps documented in `editorial.md`.
- **No generated test data in the package.** Polygon exported only the manual tests
  (the sample and three 1000x1000 stress cases). `testplan.md` records the exact generator
  command for all 23 tests so the set can be rebuilt from `generators/`.
- The three 1000x1000 manual tests are ~2 MB each and are described in `testplan.md` rather
  than committed, to keep the repo small.
- `checker.cpp` is the standard `lcmp` checker that Polygon generates. Nothing problem-specific.

## Statement defect worth knowing about

The published input section says the grid rows are "m space-separated integers". They are
not: the validator reads characters with no separator, and the sample is `010`. A solver who
trusts the sentence and reads `m` integers gets a wrong answer. The fix is one sentence, and
it is exactly the kind of thing a reviewer checks a statement for.

## Verified

- `solutions/main.cpp` reproduces `samples/01.out`, matches `tle_bruteforce.cpp` on 200 random
  grids, and runs in 15.4 ms on a 1000x1000 all-ones grid (`g++ -O2`).
- `solutions/tle_bruteforce.cpp` hits a 2 s timeout on the same 1000x1000 all-ones grid.
- `solutions/wa_bfs.cpp` and `solutions/wa_only_main_diag.cpp` fail on `samples/01.in`.
- `validator.cpp` was hardened to use `long long` and `ensuref` for the `sum(N*M) <= 2e6` check.
- All five generators produce input that `validator.cpp` accepts (seed 1).
- The three validator tests give exactly the verdicts declared in the package
  (valid, invalid, invalid).
