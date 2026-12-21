#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;

// Two primes coprime to each other, both > 1e9
static constexpr ll PA = 998244353LL;  // a well-known NTT prime
static constexpr ll PB = 1000000007LL; // classic competitive-programming prime

static constexpr ll INV2_A = (PA + 1) / 2;
static constexpr ll INV2_B = (PB + 1) / 2;

// 10^9 mod each prime
static constexpr ll BA = 1000000000LL % PA; // = 755805311
static constexpr ll BB = 1000000000LL % PB; // = 1000000000
inline ll mod_str_ll(const string &s, ll P, ll B) {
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

struct PairHash {
  u64 operator()(pair<ll, ll> p) const noexcept {
    u64 a = (u64)p.first, b = (u64)p.second;
    // Combine with splitmix64-style mixing
    a += 0x9e3779b97f4a7c15ULL;
    a = (a ^ (a >> 30)) * 0xbf58476d1ce4e5b9ULL;
    a ^= a >> 27;
    b += 0x9e3779b97f4a7c15ULL;
    b = (b ^ (b >> 30)) * 0xbf58476d1ce4e5b9ULL;
    b ^= b >> 27;
    return a ^ (b * 2654435761ULL);
  }
};

static ll g_ipa, g_ipb;

inline void do_shift_alt() {
  g_ipa = g_ipa * INV2_A % PA;
  g_ipb = g_ipb * INV2_B % PB;
}

inline pair<ll, ll> key_ll(ll x) {
  return {x % PA * g_ipa % PA, x % PB * g_ipb % PB};
}

inline pair<ll, ll> key_str(const string &s) {
  return {mod_str_ll(s, PA, BA) * g_ipa % PA,
          mod_str_ll(s, PB, BB) * g_ipb % PB};
}

void testCase() {
  int q;
  cin >> q;
  unordered_map<pair<ll, ll>, int, PairHash> cnt;
  cnt.reserve(1 << 17);
  cnt.max_load_factor(0.25f);

  while (q--) {
    int t;
    cin >> t;
    if (t == 1) {
      ll x;
      cin >> x;
      cnt[key_ll(x)]++;
    } else if (t == 2) {
      string s;
      cin >> s;
      auto it = cnt.find(key_str(s));
      if (it != cnt.end() && --it->second == 0)
        cnt.erase(it);
    } else if (t == 3) {
      string s;
      cin >> s;
      auto it = cnt.find(key_str(s));
      cout << (it != cnt.end() && it->second > 0 ? "YES\n" : "NO\n");
    } else {
      do_shift_alt();
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  g_ipa = 1;
  g_ipb = 1;
  testCase();
  return 0;
}
