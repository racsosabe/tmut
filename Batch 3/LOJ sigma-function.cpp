/**
 * File: LOJ sigma-function.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

long long solve(long long n) {
    long long res = n;
    while (n > 0) {
        long long cnt = sqrt(n);
        res -= cnt - cnt / 2;
        n >>= 1;
    }
    long long cnt = sqrt(n);
    res -= cnt - cnt / 2;
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        long long n;
        cin >> n;
        cout << "Case " << caso << ": " << solve(n) << '\n';
    }
    return 0;
}