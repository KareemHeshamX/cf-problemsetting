#include <bits/stdc++.h>
using namespace std;
 
using ll = long long;
 
struct BinaryTrie {
    struct Node {
        int next[2];
        Node() {
            next[0] = next[1] = -1;
        }
    };
 
    vector<Node> t;
 
    BinaryTrie() {
        t.emplace_back();
    }
 
    int insert(const string &s) {
        int node = 0;
        for (char c : s) {
            int b = c - '0';
            if (t[node].next[b] == -1) {
                t[node].next[b] = (int)t.size();
                t.emplace_back();
            }
            node = t[node].next[b];
        }
        return node;
    }
 
    int findNode(const string &s) const {
        int node = 0;
        for (char c : s) {
            int b = c - '0';
            if (t[node].next[b] == -1) return -1;
            node = t[node].next[b];
        }
        return node;
    }
};
 
string stripLeadingZeros(const string &s) {
    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0') i++;
    return s.substr(i);
}
 
bool isZero(const string &s) {
    for (char c : s) {
        if (c != '0') return false;
    }
    return true;
}
 
bool isOdd(const string &s) {
    return ((s.back() - '0') & 1);
}
 
string divideBy2(const string &s) {
    string res;
    int carry = 0;
    for (char c : s) {
        int cur = carry * 10 + (c - '0');
        res.push_back(char('0' + (cur / 2)));
        carry = cur % 2;
    }
    return stripLeadingZeros(res);
}
 
string decimalToBinary(string s) {
    s = stripLeadingZeros(s);
    if (s == "0") return "0";
 
    string bin;
    while (s != "0") {
        bin.push_back(char('0' + ((s.back() - '0') & 1)));
        s = divideBy2(s);
    }
    reverse(bin.begin(), bin.end());
    return bin;
}
 
pair<string, ll> normalizeBinaryFromDecimal(const string &dec) {
    string bin = decimalToBinary(dec);
 
    ll tz = 0;
    int i = (int)bin.size() - 1;
    while (i >= 0 && bin[i] == '0') {
        tz++;
        i--;
    }
 
    string core = bin.substr(0, i + 1);
    if (core.empty()) core = "0";
    return {core, tz};
}
 
struct PairHash {
    size_t operator()(const pair<int, ll> &p) const {
        size_t h1 = hash<int>{}(p.first);
        size_t h2 = hash<ll>{}(p.second);
        return h1 ^ (h2 << 1);
    }
};
 
void testCase() {
    int q;
    cin >> q;
 
    BinaryTrie trie;
    unordered_map<pair<int, ll>, int, PairHash> cnt;
 
    ll shift = 0;
 
    while (q--) {
        int type;
        cin >> type;
 
        if (type == 4) {
            shift++;
            continue;
        }
 
        string x;
        cin >> x;
 
        auto [core, tz] = normalizeBinaryFromDecimal(x);
        int node = trie.insert(core);
        pair<int, ll> key = {node, tz - shift};
 
        if (type == 1) {
            cnt[key]++;
        }
        else if (type == 2) {
            auto it = cnt.find(key);
            if (it != cnt.end()) {
                it->second--;
                if (it->second == 0) cnt.erase(it);
            }
        }
        else if (type == 3) {
            auto it = cnt.find(key);
            cout << ((it != cnt.end() && it->second > 0) ? "YES\n" : "NO\n");
        }
    }
}
 
int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
 
    testCase();
    return 0;
}
