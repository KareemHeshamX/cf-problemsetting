# Editorial: Diagonals of Light

## The idea

Each cell `(i, j)` lies on exactly two diagonals:

- the anti-diagonal `i + j` (cells going down-left / up-right),
- the main diagonal `i - j` (cells going down-right / up-left).

A cell must be lit at the end if and only if at least one of its two diagonals contains an
originally lit cell. So we do not need to touch cells one at a time at all. We mark
diagonals:

```
for every cell (i, j) with grid[i][j] == '1':
    markA[i + j] = true
    markB[i - j + m] = true          // shift by m so the index is never negative

for every cell (i, j):
    print (markA[i + j] || markB[i - j + m]) ? '1' : '0'
```

Index ranges: `i + j` is in `[0, n+m-2]` and `i - j + m` is in `[1, n+m-1]`, so both arrays
need `n + m` entries, not `n` or `m`.

## Why it is correct

Define the "light set" of an originally lit cell `c` as every cell sharing a diagonal with
`c`. The required output is exactly the union of those light sets (the statement says so:
only original lanterns spread their light). For a cell `(i, j)`, "shares a diagonal with `c`"
is equivalent to "`i + j` equals the anti-diagonal of `c`, or `i - j` equals the main
diagonal of `c`". Marking those two indices for every lit cell therefore marks a diagonal
exactly when it belongs to some lit cell, and the output test is the definition of the union.
No cell is missed and no cell is added.

## Complexity

`O(n*m)` time per test case and `O(n + m)` extra memory, so `O(sum(n*m)) <= 2*10^6` overall
plus the cost of reading input. This matters: `t` can be `10^5`, so anything that costs
`O(n + m)` *per test case* beyond reading is already `2*10^8` operations at the limit.

## Traps, and the wrong solutions they kill

**1. Spreading iteratively from newly lit cells.** The statement's phrasing invites a BFS:
light a cell, then light its diagonal neighbours, then their neighbours. That is wrong, and
the counterexample is tiny. Take a 3x3 grid with a single `1` at `(0, 0)`:

```
100
000
000
```

The correct output lights `(1,1)` and `(2,2)` (same main diagonal), and nothing else:

```
100
010
001
```

An iterative spread lights `(1,1)`, then treats `(1,1)` as a source, and its anti-diagonal
`i + j = 2` adds `(0,2)` and `(2,0)`:

```
101
010
101
```

So a 3x3 test with one lantern kills the BFS solution. This is the trap the problem is built
around, and it is why the sentence "only the original lit lanterns should spread their light"
exists.

**2. Negative diagonal index.** `i - j` runs from `-(m-1)` to `n-1`. Without the `+ m` shift
the array is indexed out of bounds, which on most judges shows up as a crash on some tests
and a wrong answer on others, not as a clean failure.

**3. Arrays of size `1000`.** `i + j` reaches `1998` at the maximum. A `bool mark[1000]`
passes every sample and dies on the first 1000x1000 test.

**4. Clearing the arrays per test case.** With `t = 10^5` and two arrays of `n + m` entries,
`memset`-ing 2000 bytes per test case is `2*10^8` writes: enough to lose the 1-second limit
on an older machine. The clean fix is to clear only the indices actually touched, or to use a
timestamp array.

**5. Reading the grid as integers.** The statement says "m space-separated integers"; the
validator and the sample use an unbroken string of digits. Reading `int` in a loop gives a
wrong answer on every test.

**6. Output format.** The checker is token-based (`lcmp`), so `0 1 0` does not match the
answer `010`: tokens are compared, and `010` is one token. Print the digits concatenated.
