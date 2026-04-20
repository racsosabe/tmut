/**
 * File: CF535-D2-C.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 200000 + 5;

int n, k;
int a[N];

bool check(int X) {
    int from = lower_bound(a, a + n, X) - a;
    int left = k;
    for (int i = (n - 1) / 2; i < from; ++i) {
        int need = X - a[i];
        left -= need;
        if (left < 0) return false;
    }
    return true;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    cin >> n >> k;
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a, a + n);
    int lo = a[n / 2], hi = a[n - 1] + k;
    while (lo < hi) {
        int mi = lo + (hi - lo + 1) / 2;
        if (check(mi)) lo = mi;
        else hi = mi - 1;
    }
    cout << lo << '\n';
    return 0;
}
