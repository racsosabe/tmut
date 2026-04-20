/**
 * File: UVA 10341.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const long double EPS = 1e-10;

int p, q, r, s, t, u;

long double f(long double x) {
    return p * exp(-x) + q * sin(x) + r * cos(x) + s * tan(x) + t * x * x + u;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    while (cin >> p >> q >> r >> s >> t >> u) {
        if (f(0) * f(1) > EPS) {
            cout << "No solution" << '\n';
        }
        else {
            long double lo = 0, hi = 1;
            long double f_lo = f(lo), f_hi = f(hi);
            for (int s = 0; s < 80; ++s) {
                long double mi = (lo + hi) / 2;
                if (f_lo * f(mi) < EPS) hi = mi;
                else lo = mi;
            }
            cout << setprecision(4) << fixed << lo << '\n';
        }
    }
    return 0;
}
