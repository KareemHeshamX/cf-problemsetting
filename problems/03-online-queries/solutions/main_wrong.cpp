#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static constexpr ll P1 = 1150439839LL;
static constexpr ll P2 = 1450873751LL;
static constexpr ll B1 = 1000000000LL % P1;
static constexpr ll B2 = 1000000000LL % P2;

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

struct Hash2 {
  size_t operator()(pair<ll, ll> p) const noexcept {
    return hash<ll>{}(p.first) ^ (hash<ll>{}(p.second) * 2654435761ULL);
  }
};

void testCase() {
  int q;
  cin >> q;
  unordered_map<pair<ll, ll>, int, Hash2> cnt;
  cnt.reserve(1 << 17);

  // BUG: inv2_pow is never applied ? shift is completely ignored in key
  // computation
  [[maybe_unused]] int shift_ignored = 0;

  while (q--) {
    int t;
    cin >> t;
    if (t == 1) {
      ll x;
      cin >> x;
      // Insert key WITHOUT normalizing by inv2^shift (correct when shift=0
      // only)
      pair<ll, ll> key = {x % P1, x % P2};
      cnt[key]++;
    } else if (t == 2) {
      string s;
      cin >> s;
      // Look up raw hash of s, NO shift adjustment
      pair<ll, ll> key = {mod_str(s, P1, B1), mod_str(s, P2, B2)};
      auto it = cnt.find(key);
      if (it != cnt.end() && --it->second == 0)
        cnt.erase(it);
    } else if (t == 3) {
      string s;
      cin >> s;
      // Look up raw hash of s, NO shift adjustment
      pair<ll, ll> key = {mod_str(s, P1, B1), mod_str(s, P2, B2)};
      auto it = cnt.find(key);
      cout << (it != cnt.end() && it->second > 0 ? "YES\n" : "NO\n");
    } else {
      shift_ignored++; // increments but has zero effect
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  testCase();
  return 0;
}
