# P. El Lo2a Feast Challenge

| | |
|---|---|
| Contest | Ramadan Marathon 2025, ICPC Assiut Community (`group/MEqF8b6wBT`), problem P |
| Problem link | https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/P |
| Polygon short name | `icpc-assiut-ramadan-marathon-2025-iftar-slices-challenge` |
| Limits | 1 s / 256 MB |
| Tags (Polygon) | counting, dp |
| Difficulty | ~1200 (my estimate: a counting DP with a nasty constraints detail) |
| Solvers (contest dashboard) | 29 |

## What this shows

A counting DP whose state space is bounded by `K` (10^4), not by `T` (10^5), so one global
memo table answers every test case. The package also contains the solution that does the
obvious thing, rebuilds the table per test case, and dies: it is here as the tagged
time-limit-exceeded solution, and I measured how far it gets.

## Files

```
statement.md / statement.tex   statement as published (md is a clean conversion of the tex)
solutions/Sol2OPT.cpp          main solution, memo over (pieces, slices) shared by all tests
solutions/Saad.cpp             second accepted solution (author: cgmoreda), different state
                               reduction, and the one that gets the overflow right
solutions/solution.cpp         tagged TIME_LIMIT_EXCEEDED - the naive per-test-case DP
solutions/wa_int_overflow.cpp  tagged WA: sums three 32-bit ints before taking % mod
solutions/wa_unordered_multiset.cpp tagged WA: counts unordered multisets instead of sequences
generators/                    four generators: random with N in range, random with K in range,
                               max-N cases, max-T cases
validator.cpp                  input validator
checker.cpp                    stock testlib lcmp - nothing custom here
testplan.md                    the 21 tests and the generator command per test
samples/01.in, 01.out          the statement sample
validator-tests/               six inputs (valid + 5 invalid)
editorial.md                   idea, proof, complexity, traps
```

## Verified

- Both accepted solutions reproduce `samples/01.out`, agree on `(3, 24) -> 7` and `(1000, 8000) -> 573222681`.
- `wa_int_overflow.cpp` passes `samples/01.in` and fails `(1000, 8000)` (`685404906` vs `573222681`).
- `wa_unordered_multiset.cpp` fails `samples/01.in` (`2` vs `3` on `(2, 16)`) and `(3, 24)` (`2` vs `7`).
- On the `generator` output (10^5 test cases, ~900 KB) `Sol2OPT` runs in 126 ms and `Saad` in
  91 ms, and they agree on all 100000 answers.
- The tagged TLE solution processes 879 of those 100000 test cases in 20 s before being
  killed: the tag is real, and the test that kills it is the first generated test.
- All four generators produce input the validator accepts; the four validator tests give
  their declared verdicts (valid, invalid, invalid, invalid).
