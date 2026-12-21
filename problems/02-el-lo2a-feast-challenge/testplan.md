# Test plan: El Lo2a Feast Challenge

21 tests, as recorded in the package's `problem.xml`. Time limit 1 s, memory 256 MB,
`tests-wellformed` set.

| # | Kind | Command | What it is for |
|---|------|---------|----------------|
| 01 | manual | statement sample | sample: `(2,16)` and `(1,9)` |
| 02-16 | generated | `generator <seed>`, seeds 1..15 | 10^5 test cases, `N` random in `[1,1500]`, `K` random in `[min(1e4,7N), min(1e4,9N)]` - so the answer is almost always nonzero, and `T` is at its maximum. This is the test that kills the per-test-case DP. |
| 17-21 | generated | `Gen2 <seed>`, seeds 1..5 | 10^3 test cases, `N` random in `[1,1e4]`, `K` random in `[1,1e4]`, chosen independently - so most answers are 0 and the large-`N` guard is exercised. |

Two generators in the package are not used by any test: `generator_max.cpp` (10 cases at
`N=1000, K=8000`, i.e. the dense middle of the table) and `generator_max_testcases.cpp`
(10^4 cases with `N=1`). They are kept because they document the shape of the worst case,
but the testset as recorded does not reference them.

## Rebuilding the test set

```
g++ -O2 -I path/to/testlib -o generator generators/generator.cpp
g++ -O2 -I path/to/testlib -o Gen2      generators/Gen2.cpp
g++ -O2 -I path/to/testlib -o validator validator.cpp

./generator 1 > tests/02        # seed 1
./generator 2 > tests/03
...
./Gen2 1 > tests/17
./validator < tests/02
```

The sample (`tests/01`) is manual and is in `samples/01.in`.

## Validator tests

| file | verdict | why |
|------|---------|-----|
| 01 | valid | one well-formed test case |
| 02 | invalid | truncated: `T=2` but only one test case follows |
| 03 | invalid | `2 3 5` on a test-case line: an extra token |
| 04 | invalid | three integers on one test-case line |

All four behave as declared when the validator is run.
