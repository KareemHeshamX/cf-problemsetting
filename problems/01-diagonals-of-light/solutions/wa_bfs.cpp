#include <bits/stdc++.h>
using namespace std;

// Tagged: WRONG_ANSWER
// Bug: treats newly illuminated lanterns as new light sources (BFS flood fill).
// Violates "only the original lit lanterns should spread their light".
// Fails immediately on sample 01 (lights cell (2, 1) which should remain '0').

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    queue<pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '1') {
                q.push({i, j});
            }
        }
    }

    const int dr[4] = {-1, -1, 1, 1};
    const int dc[4] = {-1, 1, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            while (nr >= 0 && nr < n && nc >= 0 && nc < m) {
                if (grid[nr][nc] == '0') {
                    grid[nr][nc] = '1';
                    q.push({nr, nc});
                }
                nr += dr[d];
                nc += dc[d];
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << grid[i] << '\n';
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
