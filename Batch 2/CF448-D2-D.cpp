/**
 * File: CF448-D2-D.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

long long f(long long X, int n, int m) {
    long long res = 0;
    for (int i = 1; i <= n; ++i) {
        if (X <= 1ll * i * m) res += X / i;
        else res += m;
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int n, m;
    long long k;
    cin >> n >> m >> k;
    long long lo = 1, hi = 1ll * n * m;
    while (lo < hi) {
        long long mi = lo + (hi - lo) / 2;
        if (f(mi, n, m) < k) lo = mi + 1;
        else hi = mi;
    }
    cout << lo << '\n';
    return 0;
}