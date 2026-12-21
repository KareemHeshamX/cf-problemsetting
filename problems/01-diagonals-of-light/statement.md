# Diagonals of Light

**Contest:** Ramadan Marathon 2025 (ICPC Assiut Community group), problem F
**Link:** https://codeforces.com/group/MEqF8b6wBT/contest/592431/problem/F
**Limits:** 1 s, 256 MB, standard input/output

In the heart of an ancient city, during the blessed nights of Ramadan, a grand mosque
courtyard is lit by rows of beautiful lanterns "Fawanees" arranged in a grid. Each lantern
in the courtyard is either **lit** (represented by 1) or **unlit** (represented by 0).

One night, a young caretaker named Kareem was given a special task by Reda:

> "Ensure that every lantern that shares a **diagonal** with an initially lit one remains
> lit. But remember! Only the **original** lit lanterns should spread their light, not the
> newly illuminated ones."

Kareem, eager to fulfill his duty before the Taraweeh prayers, must carefully traverse the
courtyard, identifying which diagonals need to remain lit.

Can you help Kareem ensure that the light spreads correctly, preserving the original
pattern of brightness along the diagonals?

## Input

The first line contains `t` (1 <= t <= 10^5), the number of test cases.

Each test case starts with a line containing `n` and `m` (1 <= n, m <= 1000).

The next `n` lines each contain `m` characters, each `0` or `1`, describing the grid.

It is guaranteed that the sum of `n*m` over all test cases does not exceed 2*10^6.

## Output

Print the updated `n x m` grid: every lantern that lies on a diagonal of an initially lit
lantern must be lit. Print each row as a string of `m` characters.

## Example

Input:

```
2
3 3
010
010
000
1 2
01
```

Output:

```
111
111
101
01
```
