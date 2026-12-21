#include <bits/stdc++.h>

using namespace std;
#define ll long long

const int md = 1e9 + 7;

int n, k;
vector<vector<int>> dp;

ll solve(int i, int sum)
{
	if (sum < 0) return 0;
	if (i == 0)
	{
		return sum == 0;
	}
	int& ret = dp[i][sum];
	if (~ret) return ret % md;
	return ret = ((solve(i - 1, sum - 7) % md) + (solve(i - 1, sum - 8) % md) + (solve(i - 1, sum - 9) % md)) % md;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int t;
	cin >> t;
	dp = vector<vector<int>>(1500, vector<int>(1e4 + 5, -1));
	while (t--)
	{
		cin >> n >> k;
		if (k < n * 7 || k > n * 9)
			cout << 0 << '\n';
		else
			cout << solve(n, k) << '\n';
	}
	return 0;
}
