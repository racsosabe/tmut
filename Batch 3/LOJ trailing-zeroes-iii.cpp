/**
 * File: LOJ trailing-zeroes-iii.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

int f(int X) {
    return X < 5 ? 0 : X / 5 + f(X / 5);
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int n;
        cin >> n;
        int lo = 1, hi = 5 * n;
        while (lo < hi) {
            int mi = lo + (hi - lo) / 2;
            if (f(mi) < n) lo = mi + 1;
            else hi = mi;
        }
        cout << "Case " << caso << ": ";
        if (f(lo) == n) {
            cout << lo << '\n';
        }
        else {
            cout << "impossible" << '\n';
        }
    }
    return 0;
}
