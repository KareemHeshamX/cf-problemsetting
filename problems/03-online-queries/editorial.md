# Editorial: Online Queries

## The idea

Two separate difficulties, and the problem is about not confusing them.

**The global multiply.** Do not touch the elements. Keep a counter `S` of how many type-4
queries have happened. An element inserted when the counter was `S_ins` is, at any later
moment with counter `S_cur`, worth `x * 2^(S_cur - S_ins)`. So a query for `y` at `S_cur` is
the question

```
does some inserted x satisfy  x * 2^(S_cur - S_ins) == y  ?
```

which is equivalent, dividing both sides by the current power of two, to

```
x * 2^(-S_ins)  ==  y * 2^(-S_cur)
```

Both sides are now "normalized to level zero". Store `x * 2^(-S_ins)` at insert time and
compare `y * 2^(-S_cur)` at query time. With a prime `P`, `2^(-1) = (P+1)/2`, and the
normalizing factor is a single running multiplier that is updated once per type-4 query, in
`O(1)`.

**The huge numbers.** `x` in a type-2 or type-3 query can have 10^4 digits, and after 2*10^5
doublings an inserted value can be around 2^200000. There is no fixed-width type for that.
Two ways out:

1. **Hash.** Reduce everything modulo one or more large primes. Reading a 10^4-digit string
   costs `O(L)` (process 9 digits at a time so the intermediate stays inside 64 bits).
   Everything else is `O(1)` per query.
2. **Be exact.** Strip the trailing binary zeros: every value is `odd_core * 2^t`, and the
   pair `(odd_core, t - S)` is a complete invariant. Store the odd core in a binary trie (or
   as a string) and key on `(node, t - S)`. Exact, no collisions - but converting a
   10^4-digit decimal to binary means 33000 divisions by 2 over 10^4 digits, i.e. `O(L^2)`.

## Why the hashing version is the accepted one

The exact version is `O(sum of L^2)` and measured **7.3 s** on the `huge` test, against a
1-second limit: a factor of seven too slow, and not a constant-factor problem. The hash
version is `O(q + sum L)` and measured **28 ms**. So the intended solution is the hash.

The cost is that correctness becomes probabilistic. With a single prime near `10^9` and up to
2*10^5 distinct stored values, the birthday bound gives about

```
n^2 / (2p)  =  (2*10^5)^2 / (2*10^9)  ≈  20
```

expected collisions on *random* data, before anyone constructs an anti-hash test. That is why
one prime is not enough here and the accepted solutions use two or three. With three primes
of about 1.2*10^9 each, the joint modulus is around 2*10^27, the birthday bound drops to
roughly `10^-17`, and a collision stops being something that happens by accident.

A reviewer can reasonably ask "is a randomized solution acceptable here?" The honest answer
is: it is the only one that fits the limit, it is what the package ships, and the exact
solution is kept in the repo so the answer can be checked against it.

## Complexity

`O(q + sum L)` time, `O(q)` memory for the hash map, `O(1)` extra state for the shift.

## Traps, and the wrong solutions they kill

**1. Ignoring the shift.** The shipped `main_wrong.cpp` computes the hash of `x` and of `y`
with no normalizing factor at all. It is correct exactly while no type-4 query has happened.
The statement's own sample kills it: after `4`, the element inserted as `6` is `12`, and the
wrong solution still answers `YES` to `3 6`. On the generated tests it differs on 931 of 2417
answers (`mixed`), 452 of 1913 (`max_ops`) and 18 of 69 (`huge`).

**2. A single modulus.** See the birthday bound above: about 20 collisions on random data.
This is a wrong answer that no small test can find, and the `anti_hash` generator mode exists
to make it certain rather than likely.

**3. Reading huge `x` into a 64-bit integer.** `cin >> long long` on a 10^4-digit number
sets the fail bit and leaves the value at `LLONG_MAX`; every later read of the stream then
fails silently. The sample never has a number above `10^9`, so this passes the sample.

**4. Recomputing the power per query.** `pow(2, S, P)` per query is `O(log S)` with modular
exponentiation; with `q = 2*10^5` it is survivable but pointless. One running multiplier
updated on each type-4 query is `O(1)`.

**5. Erasing a value that is not there.** The statement says a type-2 query on an absent
value changes nothing. Decrementing a counter that does not exist, or inserting a `0`
count and then answering `YES` on `count >= 0`, are both easy ways to answer `YES` forever.

**6. Multiplicity.** This is a multiset: two insertions of `5` need two erasures. A `set`
instead of a counter map fails on `1 5`, `1 5`, `2 5`, `3 5` (answer `YES`).

**7. Output format.** The checker is `wcmp`, which compares tokens case-sensitively; the
statement does not promise case-insensitivity, so `yes` is wrong.

## What I would add to the test set

The `huge` mode reaches 31000 shifts but only ~70 type-3 answers, and the `anti_hash` mode
mutates digits rather than constructing genuine collisions. Two additions: (a) a test that
maximises the number of type-3 answers *after* a large shift (the current set has plenty of
shifts but few lookups at that depth), and (b) a test where the same value is inserted twice
and erased once, which the current generators reach only by luck.
