# Online Queries

**Contest:** not recorded in the package (see the note in `README.md`)
**Polygon short name:** `cont26-online-queries`
**Limits:** 1 s, 256 MB, standard input/output

You are given a multiset of positive integers, initially empty. Process `q` queries. Each
query is one of four types:

- `1 x` - add the integer `x` to the multiset.
- `2 x` - erase exactly one occurrence of `x`. If `x` is not present, the multiset is unchanged.
- `3 x` - determine whether `x` is present in the multiset.
- `4` - multiply every element currently in the multiset by 2.

Answer every query of type 3.

## Input

The first line contains `q` (1 <= q <= 2*10^5).

Each of the next `q` lines is one query:

- `1 x` with 1 <= x <= 10^9;
- `2 x` or `3 x`, where `x` is a positive integer in decimal notation without leading zeros;
- `4`.

Guarantees:

- the decimal representation of `x` in a type-2 or type-3 query has at most 10^4 digits;
- the sum of the lengths of those representations over all type-2 and type-3 queries is at
  most 2*10^5.

## Output

For each type-3 query print `YES` if the queried integer is in the multiset and `NO`
otherwise, one per line.

## Example

Input:

```
8
1 3
1 6
3 3
4
3 3
3 6
2 6
3 6
```

Output:

```
YES
NO
YES
NO
```
