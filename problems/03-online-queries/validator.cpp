#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
 
const int MAX_Q = 200'000,
          MAX_INS = 1'000'000'000,
          MAX_LEN = 10'000,
          MAX_SUM = 200'000;
 
bool isValid(const string& s) {
    if (s.empty()) return false;
    if (s[0] == '0') return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}
 
int main(int argc, char **argv) {
    registerValidation(argc, argv);
 
    int q = inf.readInt(1, MAX_Q, "q");
    inf.readEoln();
 
    long long sumLen = 0;
 
    for (int i = 1; i <= q; i++) {
        int type = inf.readInt(1, 4, "type");
 
        if (type == 1) {
            inf.readSpace();
            inf.readInt(1, MAX_INS, "x");
            inf.readEoln();
        }
        else if (type == 2 || type == 3) {
            inf.readSpace();
            string x = inf.readToken("[1-9][0-9]*", "x");
            ensuref((int)x.size() <= MAX_LEN,
                    "Length of x in query %d exceeds %d", i, MAX_LEN);
            ensuref(isValid(x),
                    "x in query %d must be a positive decimal integer without leading zeros", i);
 
            sumLen += (int)x.size();
            ensuref(sumLen <= MAX_SUM,
                    "Sum of lengths of numbers in type-2 and type-3 queries exceeds %d", MAX_SUM);
 
            inf.readEoln();
        }
        else {
            inf.readEoln();
        }
    }
 
    inf.readEof();
    return 0;
}