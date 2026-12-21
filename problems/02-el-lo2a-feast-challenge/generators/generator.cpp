#include "testlib.h"
#include <iostream>

using namespace std;

const int MAX_T = 1e5;
const int MAX_N = 1500;
const int MAX_K = 1e4;

int main(int argc, char* argv[])
{
	registerGen(argc, argv, 1);

	vector<pair<int, int>> v;

	for (int i = 0; i < MAX_T; i++)
	{
		int N = rnd.next(1, MAX_N);
		int K = rnd.next(min(MAX_K, N * 7), min(MAX_K, N * 9));
		
		v.push_back({ N, K });
	}

	int T = v.size();
	cout << T << "\n";

	for (auto& [n, k]: v)
		cout << n << ' ' << k << "\n";


	return 0;
}
