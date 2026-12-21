#include <bits/stdc++.h>
using namespace std;

// Tagged: TIME_LIMIT_EXCEEDED
// Correct logic (only spreads from originally lit cells), but walks all four
// diagonal rays for every initially lit cell: O(n * m * max(n, m)) per test case.
// Passes sample 01 and small tests; TLE on a 1000x1000 all-ones grid (~2e9 steps).

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    vector<string> ans = grid;
    const int dr[4] = {-1, -1, 1, 1};
    const int dc[4] = {-1, 1, -1, 1};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '1') {
                for (int d = 0; d < 4; d++) {
                    int nr = i + dr[d], nc = j + dc[d];
                    while (nr >= 0 && nr < n && nc >= 0 && nc < m) {
                        ans[nr][nc] = '1';
                        nr += dr[d];
                        nc += dc[d];
                    }
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << ans[i] << '\n';
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
