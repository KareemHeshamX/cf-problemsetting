#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Tagged: WRONG_ANSWER
// Bug: uses unordered_set instead of a frequency map, ignoring multiplicity.
// Passes all three samples (01, 02, 03), but fails on:
//   1 5
//   1 5
//   2 5
//   3 5   -> outputs NO instead of YES.

static constexpr ll P1 = 1150439839LL;
static constexpr ll P2 = 1450873751LL;
static constexpr ll P3 = 1464507013LL;
static constexpr ll INV2_P1 = (P1 + 1) / 2;
static constexpr ll INV2_P2 = (P2 + 1) / 2;
static constexpr ll INV2_P3 = (P3 + 1) / 2;
static constexpr ll B1 = 1000000000LL % P1;
static constexpr ll B2 = 1000000000LL % P2;
static constexpr ll B3 = 1000000000LL % P3;

inline ll mod_str(const string &s, ll P, ll B) {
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

struct Hash3 {
    size_t operator()(const array<ll, 3> &a) const noexcept {
        size_t h = 0;
        for (ll v : a) h ^= hash<ll>{}(v) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        return h;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    ll ip1 = 1, ip2 = 1, ip3 = 1;
    unordered_set<array<ll, 3>, Hash3> st;
    st.reserve(1 << 17);

    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            ll x;
            cin >> x;
            st.insert({x % P1 * ip1 % P1, x % P2 * ip2 % P2, x % P3 * ip3 % P3});
        } else if (t == 2) {
            string s;
            cin >> s;
            st.erase({mod_str(s, P1, B1) * ip1 % P1, mod_str(s, P2, B2) * ip2 % P2, mod_str(s, P3, B3) * ip3 % P3});
        } else if (t == 3) {
            string s;
            cin >> s;
            array<ll, 3> key = {mod_str(s, P1, B1) * ip1 % P1, mod_str(s, P2, B2) * ip2 % P2, mod_str(s, P3, B3) * ip3 % P3};
            cout << (st.count(key) ? "YES\n" : "NO\n");
        } else {
            ip1 = ip1 * INV2_P1 % P1;
            ip2 = ip2 * INV2_P2 % P2;
            ip3 = ip3 * INV2_P3 % P3;
        }
    }
    return 0;
}
