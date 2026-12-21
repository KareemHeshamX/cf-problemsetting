#include <bits/stdc++.h>
using namespace std;

// Tagged: WRONG_ANSWER
// Bug: only marks the main diagonal (i - j), forgetting the anti-diagonal (i + j).
// Fails on sample 01.

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    vector<int> main_diag(n + m + 2, 0);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '1') {
                main_diag[i - j + m] = 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << (main_diag[i - j + m] ? '1' : '0');
        }
        cout << '\n';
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
