# Editorial: El Lo2a Feast Challenge

## The idea

We are counting ordered sequences: `N` pieces, each contributing 7, 8 or 9 slices, summing
to exactly `K`. Order matters (`{7,9}` and `{9,7}` are different), so this is a sequence
count, not a subset count.

Let `f(n, k)` be the number of sequences of exactly `n` pieces with `k` slices. Then

```
f(0, 0) = 1
f(0, k) = 0                for k > 0
f(n, k) = f(n-1, k-7) + f(n-1, k-8) + f(n-1, k-9)
```

with `f(n, k) = 0` whenever `k < 7n` or `k > 9n`.

The answer for one test case is `f(N, K) mod 1e9+7`.

## The key observation

The state space is bounded by `K`, not by `T`: `N` never needs to exceed `K/7`, and `K` is at
most 10^4, so there are at most about `1429 * 10001` states in total, for every test case
combined. With `T` up to 10^5 the difference between "one shared table" and "a fresh table
per test" is the whole problem.

The second accepted solution reaches the same table by a different route: subtract `7` from
each piece first, so a piece contributes 0, 1 or 2 extra slices, and the recurrence becomes

```
g(n, r) = g(n-1, r) + g(n-1, r-1) + g(n-1, r-2),    r = k - 7n
```

Same table size, slightly less arithmetic per state.

## Complexity

`O(min(N, K/7) * K)` states computed once, `O(1)` per test case after that, `O(K/7 * K)`
memory (~60 MB with 32-bit ints, which fits 256 MB). Time for the full table: about 1.5*10^7
states with three transitions each, so well under a second.

## Traps, and the wrong solutions they kill

**1. Rebuilding the DP per test case.** The shipped `solution.cpp` allocates
`(n+1) * (k+2)` and memoises inside `solve` for each test case. With `T = 10^5` that is
`10^5` allocations and up to `1.5*10^7` work *per test*. Measured: it answers 879 of the
100000 cases in the first generated test before the 20-second wall. This is the intended
kill, and one generated test is enough.

**2. Integer overflow in the recurrence.** Each term is below `1e9+7`, so the sum of three
terms is up to `3*(1e9+6)`, which does not fit in a signed 32-bit integer. `Saad.cpp` takes
`% mod` after each addition; `Sol2OPT.cpp` sums in `long long`. A version that adds three
`int`s and then takes the modulus is wrong on large answers and right on every small test,
which is the worst kind of wrong.

**3. Forgetting the `7n > k` guard.** With `N` up to 10^4 and a 1500-row table, `f(N, K)`
indexes past the end for `N > 1499`. It happens to be harmless in `Sol2OPT.cpp` only because
the guard returns 0 first. Remove the guard and it becomes an out-of-bounds read.

**4. Treating it as a combination (order-free) count.** Sample 01 already catches this:
for `N=2, K=16`, ordered sequences give 3 (`{7,9}`, `{9,7}`, `{8,8}`) while unordered
multisets give only 2 (`{7,9}`, `{8,8}`). On `N=3, K=24` the gap is even wider: 7 vs 2.

**5. Reading it as "at most N pieces".** Same sample, same blind spot: the sample's answers
are identical under both readings. Any test where the minimum number of pieces needed is
below `N` separates them, e.g. `N=1, K=16` must be 0.

**6. Output flushing.** With `T = 10^5`, `endl` instead of `'\n'` is enough to lose the
second on a slow judge; both accepted solutions avoid it.

## What I would add to the test set

The generated tests pick `(N, K)` at random, which leaves the answer 0 most of the time for
small `N`. Two cheap additions: (a) tests where `K` is exactly `7N`, `8N`, `9N` and `7N+1`,
i.e. the boundary of the feasibility window, and (b) tests with `N` in the thousands where
the answer is nonzero, which is the only place where the shared table and the per-test table
differ in cost.
