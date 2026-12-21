# El Lo2a Feast Challenge

**Contest:** Ramadan Marathon 2025 (ICPC Assiut Community group), problem P
**Link:** https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/P
**Limits:** 1 s, 256 MB, standard input/output

In the heart of Assiut, during the lively nights of Ramadan, Kareem faces a delicious yet
serious challenge. Every Iftar, his mother prepares a grand feast, but before he can enjoy
dates and soup, he must complete a tradition: eating exactly `K` slices of El Lo2a.

Each piece of El Lo2a is cut into `7`, `8` or `9` slices. Kareem, being both strategic and
hungry, wonders: in how many different ways can he eat exactly `K` slices by choosing a
sequence of El Lo2a?

But there is a catch: he must eat them in order, just as they are served. Help Kareem count
the number of ways.

## Input

The first line contains a single integer `T`, the number of test cases (1 <= T <= 10^5).

Each test case consists of a single line with two space-separated integers `N` and `K`:

- `N` is the number of El Lo2a pieces (1 <= N <= 10^4),
- `K` is the exact number of slices Kareem wants to eat (1 <= K <= 10^4).

## Output

For each test case, print the answer modulo 10^9 + 7 on a separate line.

## Example

Input:

```
2
2 16
1 9
```

Output:

```
3
1
```

## Note

Explanation of the first test: the ways are `{7,9}`, `{9,7}` and `{8,8}`, so the answer is 3.
