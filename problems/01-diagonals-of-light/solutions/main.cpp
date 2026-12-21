#include <bits/stdc++.h>
using namespace std;

const int MAX_DIM = 1000 + 5;
int vis1[2 * MAX_DIM], vis2[2 * MAX_DIM];
int timer_id = 0;

void solve() {
    int n, m;
    cin >> n >> m;
    ++timer_id;

    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '1') {
                vis1[i + j] = timer_id;
                vis2[i - j + m] = timer_id;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        string out(m, '0');
        for (int j = 0; j < m; j++) {
            if (vis1[i + j] == timer_id || vis2[i - j + m] == timer_id) {
                out[j] = '1';
            }
        }
        cout << out << '\n';
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
