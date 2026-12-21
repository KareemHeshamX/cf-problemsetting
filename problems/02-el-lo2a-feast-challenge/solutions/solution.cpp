#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int md = 1e9 + 7;

int n, k;
vector<vector<int>>dp;

ll solve(int i, int sum) {
	if(sum > k) return 0;
	if(i == n) {
		return sum == k;
	}
	int &ret = dp[i][sum];
	if(~ret) return ret % md;
	return ret = ((solve(i + 1, sum + 7) % md) + (solve(i + 1, sum + 8) % md) + (solve(i + 1, sum + 9) % md)) % md;
}

int main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	int t; cin >> t;
	while(t--) {
		cin >> n >> k;
		dp = vector<vector<int>>(n + 1, vector<int>(k + 2, -1));
		cout << solve(0, 0) << '\n';
	}
	return 0;
}
