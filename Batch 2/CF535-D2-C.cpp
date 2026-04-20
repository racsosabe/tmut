/**
 * File: CF535-D2-C.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

int A, B, n;

long long s(int x) {
    return 1ll * x * A + 1ll * x * (x - 1) / 2 * B ;
}

long long s(int l, int r) {
    return s(r) - s(l - 1);
}

long long f(int x) {
    return A + 1ll * (x - 1) * B;
}

int solve(int l, int t, int m) {
    int lo = l, hi = 2000000;
    while (lo < hi) {
        int mi = lo + (hi - lo + 1) / 2;
        if (s(l, mi) <= 1ll * t * m and f(mi) <= t) lo = mi;
        else hi = mi - 1;
    }
    return lo;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> A >> B >> n;
    for (int i = 0; i < n; ++i) {
        int l, t, m;
        cin >> l >> t >> m;
        if (f(l) > t) {
            cout << -1 << '\n';
        }
        else {
            cout << solve(l, t, m) << '\n';
        }
    }
    return 0;
}