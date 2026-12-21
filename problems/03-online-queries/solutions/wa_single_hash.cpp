#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Tagged: WRONG_ANSWER (collision-vulnerable)
// Bug: uses a single modulus P = 10^9 + 7.
// Fails deterministically on a trivial collision:
//   1 1
//   3 1000000008   -> outputs YES instead of NO (1000000008 == 1 mod 10^9+7).
// Also suffers ~20 expected birthday-paradox collisions on 2e5 random values.

static constexpr ll P = 1000000007LL;
static constexpr ll INV2 = (P + 1) / 2;
static constexpr ll B = 1000000000LL % P;

inline ll mod_str(const string &s) {
    ll res = 0;
    int n = (int)s.size(), i = 0;
    int head = n % 9;
    if (head == 0 && n > 0) head = 9;
    while (i < head) res = res * 10 + (s[i++] - '0');
    res %= P;
    while (i < n) {
        ll chunk = 0;
        for (int j = 0; j < 9; j++) chunk = chunk * 10 + (s[i++] - '0');
        res = (res * B + chunk) % P;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    ll ip = 1;
    unordered_map<ll, int> cnt;
    cnt.reserve(1 << 17);

    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            ll x;
            cin >> x;
            cnt[x % P * ip % P]++;
        } else if (t == 2) {
            string s;
            cin >> s;
            auto it = cnt.find(mod_str(s) * ip % P);
            if (it != cnt.end() && --it->second == 0) cnt.erase(it);
        } else if (t == 3) {
            string s;
            cin >> s;
            auto it = cnt.find(mod_str(s) * ip % P);
            cout << (it != cnt.end() && it->second > 0 ? "YES\n" : "NO\n");
        } else {
            ip = ip * INV2 % P;
        }
    }
    return 0;
}
