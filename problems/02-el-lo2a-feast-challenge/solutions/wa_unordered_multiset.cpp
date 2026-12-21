#include <bits/stdc++.h>
using namespace std;

// Tagged: WRONG_ANSWER
// Bug: treats the problem as counting unordered multisets (combinations) rather
// than ordered sequences. Fails immediately on sample 01: for (2,16) it outputs
// 2 ({7,9} and {8,8}) instead of 3, and on (3,24) it outputs 2 instead of 7.

const int MAX_N = 1500, MAX_K = 10000 + 5, MOD = 1000000007;
int dp[MAX_N][MAX_K][3];

int fun(int idx, int rem, int last) {
    if (rem < 0) return 0;
    if (idx == 0) return rem == 0;
    int &ret = dp[idx][rem][last];
    if (~ret) return ret;
    long long ways = 0;
    for (int d = last; d <= 2; d++) {
        ways += fun(idx - 1, rem - d, d);
    }
    return ret = ways % MOD;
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
        else cout << fun(n, k - 7 * n, 0) << '\n';
    }
    return 0;
}
