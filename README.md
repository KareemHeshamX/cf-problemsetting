# Competitive programming problems, written and judged

**Author:** [KareemHesham](https://codeforces.com/profile/KareemHesham) on Codeforces (current rating: 1636, max: 1746)

Three problems I authored for the ICPC Assiut community's Ramadan Marathon 2025, with the
full Polygon package for each: statement, validator, generators, checker, model solution,
the wrong solutions where the package kept them, and the test plan. Two of them ran in the contest; the third was
written for a contest whose link I do not have.

The point of this repo is not "I can solve problems". It is that I can **set** one: write a
statement a stranger can implement from, build tests that kill the wrong solutions, and know
which solutions are wrong and why.

## The problems

| | Problem | Contest | Tags | Est. difficulty | What it shows |
|---|---|---|---|---|---|
| 1 | [Diagonals of Light](problems/01-diagonals-of-light/) | Ramadan Marathon 2025, problem **F** ([link](https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/F)) | brute force, matrices | ~800 | One observation turns an `O(n*m*8)` flood fill into two boolean arrays - and the statement's wording is built to catch the flood fill. |
| 2 | [El Lo2a Feast Challenge](problems/02-el-lo2a-feast-challenge/) | Ramadan Marathon 2025, problem **P** ([link](https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/P)) | counting, dp | ~1200 | A counting DP where the state space is bounded by `K`, not by `T`; the package keeps the per-test-case version that times out. |
| 3 | [Online Queries](problems/03-online-queries/) | not recorded in the package | data structures, hashing, math | ~2000 | Global "multiply by 2" as a shift counter, 10^4-digit numbers as strings, triple hashing, plus an exact solution that misses the limit by 7x. |

Contest dashboard for the 2025 marathon: 26 problems, A through Z, 127 solvers on F and 29
on P.

## What is in every problem folder

```
statement.md / statement.tex   the statement (md is a clean conversion; tex is the Polygon source)
editorial.md                   idea, key observation, proof sketch, complexity, and the traps
testplan.md                    every test, the generator command that makes it, what it kills
validator.cpp                  input validator (testlib)
checker.cpp                    the checker the package uses (stock testlib in all three cases)
generators/                    the generators, as submitted
solutions/                     the model solution, accepted alternatives, and tagged the
                               WA / TLE solutions demonstrating the traps
samples/                       the statement sample, plus any manual edge tests in the package
validator-tests/               inputs with their declared valid/invalid verdicts
```

## What is deliberately not here

- **Compiled binaries.** The Polygon packages carry `.exe` files for every generator and
  solution; they are Windows binaries and are not useful to anyone reading this.
- **`testlib.h`.** Every package has its own 200 KB copy. Get it from
  [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib); `verify.sh` will
  download it for you.
- **Full test data.** Polygon exported only the manual tests. `testplan.md` records the exact
  generator command for every test in the set, so the set can be rebuilt; the three 1000x1000
  stress tests in problem 1 are ~2 MB each and are described rather than committed.

## Verify it

```
./verify.sh
```

It compiles the validators, generators and solutions, runs the validator tests against their
declared verdicts, and runs the solutions against the samples. It needs `g++` and `curl` (for
`testlib.h`), and prints one line per check.

## Honest summary of the state of each package

| | Wrong / TLE solutions | Full tests in package | Statement issues found |
|---|---|---|---|
| Diagonals of Light | 2 WA, 1 TLE (added to repo) | no | published `.tex` says "space-separated integers"; grid is an unbroken string |
| El Lo2a Feast Challenge | 2 WA (added to repo), 1 TLE | no | published legend omits "exactly N pieces"; sample does not disambiguate |
| Online Queries | 3 WA (2 added to repo), 1 TLE | no | none found |

Each problem's `README.md` states the same thing in more detail, including what I measured
and what I could not verify.
