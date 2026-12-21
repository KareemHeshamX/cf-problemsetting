#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int maxN = 1000;
    const int maxT = 100000;
    const long long maxSumNM = 2000000;

    int T = inf.readInt(1, maxT, "T");
    inf.readEoln();

    long long sumNM = 0;
    for (int t = 1; t <= T; t++) {
        setTestCase(t);
        int N = inf.readInt(1, maxN, "N");
        inf.readSpace();
        int M = inf.readInt(1, maxN, "M");
        inf.readEoln();

        sumNM += 1LL * N * M;
        ensuref(sumNM <= maxSumNM, "Sum of N*M exceeds %lld", maxSumNM);

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                char brightness = inf.readChar();
                ensuref(brightness == '0' || brightness == '1',
                        "The grid should contain only 0 or 1 for unlit or lit lantern respectively.");
            }
            inf.readEoln();
        }
    }

    inf.readEof();
    return 0;
}
