#include "testlib.h"
#include <iostream>

using namespace std;

const int MAX_T = 1e4;
const int MAX_N = 1;
const int MAX_K = 1e4;
const int TOTAL_N_LIMIT = 1e4;
const int TOTAL_K_LIMIT = 1e5;
const int TOTAL = 1e8;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    vector<pair<int, int>>v;

    int total_N = 0, total_K = 0, total = 0;

    for (int i = 0; i < MAX_T; i++) {
        int N = rnd.next(1, max(1, min(MAX_N, TOTAL_N_LIMIT - total_N)));
        int K = rnd.next(N * 7, max(N * 7, min(N * 9, TOTAL_K_LIMIT - total_K)));

        total_N += N;
        total_K += K;
        total += N * K;

        // Ensure we do not exceed the global limits
        if (total_N > TOTAL_N_LIMIT || total_K > TOTAL_K_LIMIT || total > TOTAL) break;

        v.push_back({N, K});
    }

    int T = v.size();
    cout << T << "\n";

    for(auto it:v) {
        cout << it.first << ' ' << it.second << "\n";
    }

    return 0;
}
