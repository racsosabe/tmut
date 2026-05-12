/**
 * File: POJ 2116.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

vector<long long> fib;

string parse(long long s) {
    string res = "";
    for (int i = fib.size() - 1; i >= 0; --i) {
        if (s >= fib[i]) {
            s -= fib[i];
            res.push_back('1');
        }
        else {
            if (not res.empty()) res.push_back('0');
        }
    }
    if (res == "") res = "0";
    return res;
}

long long get_value(string &s) {
    long long res = 0;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] == '1') {
            res += fib[(int)s.size() - 1 - i];
        }
    }
    return res;
}

string sum(string &a, string &b) {
    return parse(get_value(a) + get_value(b));
}

void lstrip(string &s) {
    int at = 0;
    while (at + 1 < s.size() and s[at] == '0') ++at;
    s = s.substr(at);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    fib.emplace_back(1);
    fib.emplace_back(2);
    while (fib.size() <= 42) {
        fib.emplace_back(fib[fib.size() - 2] + fib.back());
    }
    string a, b;
    while (cin >> a >> b) {
        lstrip(a);
        lstrip(b);
        string c = sum(a, b);
        a = parse(get_value(a));
        b = parse(get_value(b));
        int len = c.size();
        int width = len + 2;
        cout << setw(width) << right << setfill(' ') << a << '\n';
        cout << "+ " << setw(len) << right << setfill(' ') << b << '\n';
        cout << "  " << string(len, '-') << '\n';
        cout << setw(width) << right << setfill(' ') << c << '\n';
        cout << '\n';
    }
    return 0;
}