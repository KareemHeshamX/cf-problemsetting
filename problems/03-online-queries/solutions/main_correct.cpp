#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Three large primes (all > 10^9 to avoid wrap-around for single type-1 inputs)
static constexpr ll P1 = 1150439839LL;
static constexpr ll P2 = 1450873751LL;
static constexpr ll P3 = 1464507013LL;
static constexpr ll INV2_P1 =
    (P1 + 1) / 2; // 2 * INV2_P1 ? 1 (mod P1), P1 odd prime
static constexpr ll INV2_P2 = (P2 + 1) / 2;
static constexpr ll INV2_P3 = (P3 + 1) / 2;
// 10^9 mod each prime (used for fast 9-digit chunk processing)
static constexpr ll B1 = 1000000000LL % P1;
static constexpr ll B2 = 1000000000LL % P2;
static constexpr ll B3 = 1000000000LL % P3;

// Parse a large decimal string and return x mod P.
// Processes 9 digits at a time to avoid overflow.
inline ll mod_str(const string &s, ll P, ll B) {
  ll res = 0;
  int n = (int)s.size(), i = 0;
  int head = n % 9;
  if (head == 0 && n > 0)
    head = 9;
  while (i < head)
    res = res * 10 + (s[i++] - '0');
  res %= P;
  while (i < n) {
    ll chunk = 0;
    for (int j = 0; j < 9; j++)
      chunk = chunk * 10 + (s[i++] - '0');
    res = (res * B + chunk) % P;
  }
  return res;
}

// Custom hasher for array<ll,3>
struct Hash3 {
  size_t operator()(const array<ll, 3> &a) const noexcept {
    size_t h = 0;
    for (ll v : a) {
      h ^= hash<ll>{}(v) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
    }
    return h;
  }
};

// Global shift state (reset per test-case)
static ll g_shifts, g_ip1, g_ip2, g_ip3;

inline void do_shift() {
  g_shifts++;
  g_ip1 = g_ip1 * INV2_P1 % P1;
  g_ip2 = g_ip2 * INV2_P2 % P2;
  g_ip3 = g_ip3 * INV2_P3 % P3;
}

inline array<ll, 3> key_from_ll(ll x) {
  return {x % P1 * g_ip1 % P1, x % P2 * g_ip2 % P2, x % P3 * g_ip3 % P3};
}

inline array<ll, 3> key_from_str(const string &s) {
  return {mod_str(s, P1, B1) * g_ip1 % P1, mod_str(s, P2, B2) * g_ip2 % P2,
          mod_str(s, P3, B3) * g_ip3 % P3};
}

void testCase() {
  int q;
  cin >> q;

  unordered_map<array<ll, 3>, int, Hash3> cnt;
  cnt.reserve(1 << 17);
  cnt.max_load_factor(0.25f);

  while (q--) {
    int t;
    cin >> t;
    if (t == 1) {
      ll x;
      cin >> x;
      cnt[key_from_ll(x)]++;
    } else if (t == 2) {
      string s;
      cin >> s;
      auto it = cnt.find(key_from_str(s));
      if (it != cnt.end() && --it->second == 0)
        cnt.erase(it);
    } else if (t == 3) {
      string s;
      cin >> s;
      auto it = cnt.find(key_from_str(s));
      cout << (it != cnt.end() && it->second > 0 ? "YES\n" : "NO\n");
    } else {
      do_shift();
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  g_shifts = 0;
  g_ip1 = 1;
  g_ip2 = 1;
  g_ip3 = 1;
  testCase();
  return 0;
}