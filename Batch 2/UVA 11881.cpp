/**
 * File: UVA 11881.cpp
 * Author: racsosabe
 * Date: 20/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

long double f(long double RR, vector<int> &v) {
    long double res = 0;
    long double p = (1 + RR);
    long double pot = 1;
    for (int i = 0; i < v.size(); ++i) {
        res += v[i] / pot;
        pot *= p;
        if (res > 0) return 1;
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int n;
    while (cin >> n) {
        if (n == 0) break;
        vector<int> v(n + 1);
        for (int i = 0; i <= n; ++i) cin >> v[i];
        long double lo = -1, hi = 1e9;
        for (int s = 0; s < 80; ++s) {
            long double mi = (lo + hi) / 2.0;
            if (f(mi, v) > 0) lo = mi;
            else hi = mi;
        }
        cout << setprecision(2) << fixed << lo << '\n';
    }
    return 0;
}