# Test plan: Online Queries

30 tests, as recorded in the package's `problem.xml`. Time limit 1 s, memory 256 MB.

| # | Kind | Command | What it is for |
|---|------|---------|----------------|
| 01 | manual | statement sample | sample |
| 02 | manual | package manual test | one insert of `10^9`, 34 shifts, then a query for `10^9 * 2^34` - the exact huge-number path, answer `YES` |
| 03 | manual | package manual test | 25 shifts, then a hit, a near-miss (`+1`), an erase and a miss - separates "exact value" from "close enough" |
| 04-05 | generated | `gen_all 10 mixed 1`, `gen_all 100 mixed 2` | tiny query counts, for fast feedback and for the early-answer cases |
| 06-08 | generated | `gen_all 200000 mixed 1..3` | full-size random mix of all four query types |
| 09-13 | generated | `gen_all 200000 yes_heavy 1..5` | same, but 90% of generated lookups are values that really are in the multiset, so `YES` dominates |
| 14-18 | generated | `gen_all 200000 anti_hash 1..5` | lookups derived from real elements then mutated (digit changed, digit appended, digit removed) - near-misses that a weak hash or a sloppy normalization can confuse |
| 19-23 | generated | `gen_all 200000 huge 1..5` | up to 31000 consecutive type-4 queries, so the values grow to thousands of digits; attacks any solution that stores actual values |
| 24-28 | generated | `gen_all 200000 max_ops 1..5` | all four query types at equal weight, 30% of lookups valid - maximum operation count in every branch |
| 29-30 | generated | `gen_all 200000 manual1`, `manual2` | hand-built shapes: `manual1` inserts `1` and then doubles 33000 times, querying a 10^4-digit value repeatedly; `manual2` is `2^5000` queried, erased and queried again |

## What the modes mean in the generator

`gen_all` takes `(q, mode, seed)`. The mode changes the weights of the four query types and
the probability that a generated lookup is a real element:

| mode | weights (1/2/3/4) | valid lookup probability |
|------|-------------------|--------------------------|
| `mixed` | 20/10/30/20 | 50% |
| `yes_heavy` | 20/10/50/10 | 90% |
| `anti_hash` | 20/10/50/10 | 90%, then the value is mutated |
| `huge` | shifts dominate until 31000 shifts or 100000 queries | 100% afterwards |
| `max_ops` | 25/25/25/25 | 30% |

## Rebuilding the test set

```
g++ -O2 -std=c++17 -I path/to/testlib -o gen_all   generators/gen_all.cpp
g++ -O2 -std=c++17 -I path/to/testlib -o validator validator.cpp

./gen_all 200000 mixed 1 > tests/06
./validator < tests/06
```

## Validator tests

| file | verdict | why |
|------|---------|-----|
| 01 | valid | a single `1 1` query |
| 02 | invalid | `q = 2` but only one query follows |
| 03 | valid | `1 1`, `4`, `3 1` - the type-4 branch |
