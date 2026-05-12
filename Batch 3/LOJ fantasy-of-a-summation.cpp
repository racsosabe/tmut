/**
 * File: LOJ fantasy-of-a-summation.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

int pow_mod(int a, int b, int m) {
    int r = 1 % m;
    while (b) {
        if (b & 1) r = (1ll * r * a) % m;
        a = 1ll * a * a % m;
        b >>= 1;
    }
    return r;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int n, k, m;
        cin >> n >> k >> m;
        int sum = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            sum += x % m;
            sum %= m;
        }
        int coef = (1ll * k % m * pow_mod(n, k - 1, m)) % m;
        cout << "Case " << caso << ": " << (1ll * coef * sum) % m << '\n';
    }
    return 0;
}
