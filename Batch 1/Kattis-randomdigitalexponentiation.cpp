/**
 * File: Kattis-randomdigitalexponentiation.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

void backtracking(int pos, int pot, string &a, int left, vector<int> &key) {
    if (pos == a.size()) {
        if (left == 0) {
            for (int i = 0; i < key.size(); ++i) {
                cout << key[i] << " \n"[i + 1 == key.size()];
            }
            exit(0);
        }
        return;
    }
    int c = a[pos] - '0';
    long long cur_power = 1;
    int bound = c <= 1 ? 0 : 32;
    for (int x = 0; x <= bound and cur_power * pot <= left; ++x, cur_power *= c) {
        key[pos] = x;
        backtracking(pos + 1, pot / 10, a, left - cur_power * pot, key);
        key[pos] = 0;
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int b;
    string a;
    cin >> a >> b;
    vector<int> key(a.size(), 0);
    int p = 1;
    for (int i = 1; i < a.size(); ++i) {
        p *= 10;
    }
    backtracking(0, p, a, b, key);
    return 0;
}