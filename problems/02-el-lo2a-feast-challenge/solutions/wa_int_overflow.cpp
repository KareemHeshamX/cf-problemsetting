#include <bits/stdc++.h>
using namespace std;

// Tagged: WRONG_ANSWER
// Bug: sums three 32-bit signed ints before taking % mod.
// Each term can be up to 1e9+6, so the sum reaches ~3e9+18 > INT_MAX (2,147,483,647).
// Passes sample 01 and all small cases; fails on large (N, K).

const int MAX_N = 1500, MAX_K = 10000 + 5, MOD = 1000000007;
int dp[MAX_N][MAX_K];

int fun(int idx, int rem) {
    if (rem < 0) return 0;
    if (idx == 0) return rem == 0;
    int &ret = dp[idx][rem];
    if (~ret) return ret;
    // INTENTIONAL BUG: 32-bit overflow before modulo!
    int sum = fun(idx - 1, rem) + fun(idx - 1, rem - 1) + fun(idx - 1, rem - 2);
    return ret = sum % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(dp, -1, sizeof dp);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        if (7 * n > k || k > 9 * n) cout << 0 << '\n';
        else cout << fun(n, k - 7 * n) << '\n';
    }
    return 0;
}
