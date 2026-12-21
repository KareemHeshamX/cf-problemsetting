#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
#define enl '\n'
#define ll long long
int main(int argc, char* argv[])
{
		registerGen(argc, argv, 1);
		ll sum = 0;
		vector<vector<vector<char> > > TestCases;
		vector<pair<int, int> > TestCases_N_M;
		for (int mask = 0; mask < (1 << 16); mask++)
		{
				vector grid(4, vector(4, '0'));
				for (int i = 0; i < 4; i++)
						for (int j = 0; j < 4; j++)
								grid[i][j] = (mask & (1 << (i * 4 + j))) ? '1' : '0';
				TestCases.push_back(grid);
		}
		cout << TestCases.size() << enl;
		for (int i = 0; i < TestCases.size(); i++)
		{
				cout << TestCases[i].size() << " " << TestCases[i][0].size() << enl;
				for (auto& j : TestCases[i])
				{
						for (auto k : j)
								cout << k;
						cout << enl;
				}
		}
}
