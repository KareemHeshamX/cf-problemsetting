# Online Queries

| | |
|---|---|
| Contest | **not recorded in the package** - see below |
| Polygon short name | `cont26-online-queries` |
| Limits | 1 s / 256 MB |
| Tags (Polygon) | data structures, div2-e, hashing, math |
| Difficulty | ~2000 (my estimate; the package itself tags it `div2-e`) |

## What this shows

The strongest of the three. A global "multiply everything by 2" operation is turned into a
shift counter, huge decimal numbers are handled as strings, and the resulting membership test
is done with triple modular hashing. The package ships five solutions: two accepted (one in
Java), one wrong, one too slow, plus the problem's own tutorial. This is the one that shows
judging discipline rather than just a correct program.

## Contest

The package records the Polygon short name `cont26-online-queries` and nothing about where it
ran. I could not find a public contest that contains it, so **this repo does not claim one**.
If it ran in a group contest, the link belongs in the row above; the honest state right now is
"written for a contest, contest not recorded".

## Files

```
statement.md / statement.tex      statement (md is a clean conversion of the tex)
polygon-tutorial.tex              the editorial shipped inside the package, as written
solutions/main_correct.cpp        main solution: triple hashing over three ~1.2e9 primes
solutions/main_alt.cpp            accepted: two-prime variant, different primes and hash
solutions/Main.java               accepted: same idea in Java, BigInteger for the modulo
solutions/main_wrong.cpp          tagged WRONG_ANSWER: forgets to apply the shift at all
solutions/main_tle.cpp            tagged TIME_LIMIT_EXCEEDED: exact binary-trie solution
solutions/wa_set_instead_of_multiset.cpp tagged WA: uses unordered_set (ignores multiplicity)
solutions/wa_single_hash.cpp      tagged WA: single modulus (10^9+7), collision-vulnerable
generators/gen_all.cpp            one generator, six modes (see testplan.md)
validator.cpp                     input validator
checker.cpp                       stock testlib wcmp (token comparison)
testplan.md                       the 30 tests, mode and seed per test
samples/01.in .out                the statement sample
samples/02.in .out, 03.in .out    the two manual edge tests that came with the package
validator-tests/                  three inputs, verdicts valid/invalid/valid
editorial.md                      idea, proof, complexity, traps, and the exact-vs-hash tradeoff
```

The `.out` files for samples 02 and 03 were produced by running `main_correct.cpp` on the
package's manual inputs; the package does not store their answers.

## Honest gaps

- **No contest link.** See above.
- **The intended solution is randomized.** Triple hashing is not a proof of correctness; it
  makes a collision negligible rather than impossible. The exact alternative is in the repo
  (`main_tle.cpp`) and is genuinely too slow, which is the honest reason the hashing solution
  is the accepted one. `editorial.md` quantifies both.
- **No generated test data.** The package carries the sample and two manual tests.
  `testplan.md` has the generator command for every one of the 30 tests.
- The 10000-digit maximum is only reached by the `manual1` and `huge` modes; the random modes
  stay short. Worth knowing when judging what the set actually covers.

## Verified

- `main_correct.cpp` and `main_alt.cpp` reproduce all 3 samples (`01`, `02`, `03`); `main_wrong.cpp` does not
  (all 5 hash moduli verified prime and overflow-safe for `p*p < 2^63-1`).
- `wa_set_instead_of_multiset.cpp` passes all 3 samples and fails duplicate-insert + single-erase (`NO` vs `YES`).
- `wa_single_hash.cpp` passes all 3 samples and fails deterministically on `1 1; 3 1000000008` (`YES` vs `NO`).
  (it answers `YES` to `3 6` after the shift, where the answer is `NO`).
- On the `huge` mode (200000 queries, 1.4 MB) `main_correct` runs in 28 ms and `main_tle`
  takes 7.3 s, which is 7x the limit: the TLE tag is real.
- `main_tle.cpp` and `main_correct.cpp` produce identical answers on that test (69 answers),
  so the slow solution is a usable exact reference for checking the hash solution.
- On `mixed`, `max_ops` and `huge` the wrong solution differs from the correct one on 931,
  452 and 18 answers respectively; on `anti_hash` seed 1 it agrees on all 3203 answers.
  That mode targets hash collisions, not the missing shift, so it does not catch this bug.
- All generator modes produce input the validator accepts; the three validator tests give
  their declared verdicts (valid, invalid, valid).
