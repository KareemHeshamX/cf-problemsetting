#include "testlib.h"
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {

    // Generator
    registerGen(argc, argv, 1);

    // test cases
    int testCases = rnd.next(1, 100);
    cout << testCases << '\n';

    while(testCases--) {
        // output n, m
        int MAX = 8, MIN = 1;
        int N = rnd.next(MIN, MAX), M = rnd.next(MIN, MAX);
        cout << N << ' ' << M << '\n';

        int zerodiagonal = 0;

        // output the grid
        string available = "01";
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                if(i + j == zerodiagonal || i - j == zerodiagonal) cout << '0';
                else cout << available[rnd.next(0, 1)];
            }
            cout << '\n';
        }
    }
}
