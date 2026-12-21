#include "testlib.h"
#include <bits/stdc++.h>

using namespace std;
using ll = int_fast64_t;

string multiplyBy2(const string& s) {
    string res;
    int carry = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        int d = (s[i] - '0') * 2 + carry;
        res.push_back(char('0' + (d % 10)));
        carry = d / 10;
    }
    if (carry) res.push_back(char('0' + carry));
    reverse(res.begin(), res.end());
    return res;
}

string get_val(ll x, int shifts) {
    string s = to_string(x);
    reverse(s.begin(), s.end());
    s.reserve(s.length() + shifts / 3 + 5); 
    
    for (int i = 0; i < shifts; i++) {
        int carry = 0;
        for (int j = 0; j < (int)s.length(); j++) {
            int val = (s[j] - '0') * 2 + carry;
            s[j] = (val % 10) + '0';
            carry = val / 10;
        }
        if (carry) s.push_back('1');
    }
    reverse(s.begin(), s.end());
    return s;
}

struct Element {
    ll x;
    int shift_added;
};

void run_manual1() {
    string x = "1";
    int exp = 0;
    while ((int)x.size() < 10000) {
        x = multiplyBy2(x);
        exp++;
    }
    vector<string> queries;
    int total_len = 0;
    while (total_len + (int)x.size() <= 200000) {
        queries.push_back(x);
        total_len += (int)x.size();
    }
    int q = 1 + exp + (int)queries.size();
    cout << q << '\n';
    cout << "1 1\n";
    for (int i = 0; i < exp; i++) cout << "4\n";
    for (const string& s : queries) cout << "3 " << s << '\n';
}

void run_manual2() {
    int q = 200000;
    cout << q << '\n';
    cout << "1 1\n";
    int cnt = 5000;
    for (int i = 0; i < cnt; i++) cout << "4\n";
    
    // The huge number from gen_manual2 is just 2^5000
    string num = "1";
    for (int i = 0; i < 5000; i++) num = multiplyBy2(num);
    
    int sum = (int)(num.size()) * 3;
    cout << "3 " << num << '\n';
    cout << "2 " << num << '\n';
    cout << "3 " << num << '\n';
    q -= (1 + cnt + 3);
    while (q > 0) {
        if (sum + (int)(num.size()) <= 200000) {
            int qu = rnd.next(2, 3);
            cout << qu << ' ' << num << '\n';
            sum += (int)(num.size());
        } else {
            cout << "4\n";
        }
        q--;
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    string mode = opt<string>(2);
    
    if (mode == "manual1") {
        run_manual1();
        return 0;
    }
    if (mode == "manual2") {
        run_manual2();
        return 0;
    }

    int q = opt<int>(1);
    int max_sum_len = 200000;
    int max_len = 10000;
    int used_len = 0;
    int current_shifts = 0;

    vector<Element> pool;
    cout << q << "\n";

    for (int step = 1; step <= q; step++) {
        int w1 = 20, w2 = 10, w3 = 30, w4 = 20;
        int valid_prob = 50;

        if (mode == "yes_heavy") {
            w1 = 20; w2 = 10; w3 = 50; w4 = 10;
            valid_prob = 90;
        } else if (mode == "anti_hash") {
            w1 = 20; w2 = 10; w3 = 50; w4 = 10;
            valid_prob = 90;
        } else if (mode == "huge") {
            if (current_shifts < 31000 && step < 100000) {
                w1 = (pool.size() < 50) ? 100 : 0; 
                w4 = 1000;
                w2 = 0; w3 = 0;
            } else {
                w1 = 1; w4 = 1; w2 = 10; w3 = 50;
                valid_prob = 100;
            }
        } else if (mode == "max_ops") {
            // pure random but focused on max constraints
            w1 = 25; w2 = 25; w3 = 25; w4 = 25;
            valid_prob = 30;
        }

        if (used_len >= max_sum_len) {
            w2 = 0; w3 = 0; 
        }

        int total_w = w1 + w2 + w3 + w4;
        int r = rnd.next(1, total_w);
        int type = 0;
        
        if (r <= w1) type = 1;
        else if (r <= w1 + w2) type = 2;
        else if (r <= w1 + w2 + w3) type = 3;
        else type = 4;

        if (type == 1) {
            ll x = rnd.next(1LL, 1000000000LL);
            cout << "1 " << x << "\n";
            pool.push_back({x, current_shifts});
        } else if (type == 4) {
            cout << "4\n";
            current_shifts++;
        } else {
            bool make_valid = (rnd.next(100) < valid_prob);
            string s = "";
 
            if (make_valid && !pool.empty()) {
                int attempts = 50;
                while (attempts--) {
                    auto e = pool[rnd.next((int)pool.size())];
                    int shifts = current_shifts - e.shift_added;
                    
                    double est_len = to_string(e.x).length() + shifts * 0.30103;
                    if (est_len > max_len + 2 || used_len + est_len > max_sum_len + 2) continue;
 
                    string cand = get_val(e.x, shifts);
                    if ((int)cand.length() <= max_len && used_len + (int)cand.length() <= max_sum_len) {
                        s = cand;
                        break;
                    }
                }
 
                if (s != "" && mode == "anti_hash") {
                    int mut = rnd.next(100);
                    if (mut < 60) {
                        int pos = rnd.next((int)s.length());
                        char orig = s[pos];
                        char nw = rnd.next('0', '9');
                        if (pos == 0 && nw == '0') nw = '1';
                        if (nw == orig) nw = (nw - '0' + 1) % 10 + '0';
                        if (pos == 0 && nw == '0') nw = '1';
                        s[pos] = nw;
                    } else if (mut < 80) {
                        if ((int)s.length() + 1 <= max_len && used_len + (int)s.length() + 1 <= max_sum_len) {
                            s.push_back(rnd.next('0', '9'));
                        }
                    } else {
                        if (s.length() > 1) {
                            s.erase(s.begin() + rnd.next((int)s.length()));
                            if (s[0] == '0') s[0] = '1'; 
                        }
                    }
                }
            }
 
            if (s == "") {
                int rem = min(max_len, max_sum_len - used_len);
                int L = 1;
                if (rem > 1) {
                    if (mode == "huge" && rem > 1000) L = rnd.next(1000, rem);
                    else L = rnd.next(1, min(rem, 15));
                }
                for (int i = 0; i < L; i++) {
                    if (i == 0) s.push_back(rnd.next('1', '9'));
                    else s.push_back(rnd.next('0', '9'));
                }
            }
 
            cout << type << " " << s << "\n";
            used_len += s.length();
        }
    }
 
    return 0;
}
