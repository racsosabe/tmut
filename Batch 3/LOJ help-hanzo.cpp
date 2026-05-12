/**
* File: LOJ help-hanzo.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 65536;
const int M = 100000 + 5;

bool is_composite[M];
vector<int> primes;
bitset<N> composite;

void init() {
    for (int i = 2; i < N; ++i) {
        if (not composite[i]) {
            primes.emplace_back(i);
        }
        for (int &p : primes) {
            if (i * p >= N) break;
            composite[i * p] = true;
            if (i % p == 0) break;
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int a, b;
        cin >> a >> b;
        if (a == 1) {
            if (b == 1) {
                cout << "Case " << caso << ": 0" << '\n';
                continue;
            }
            ++a;
        }
        fill_n(is_composite, b - a + 1, false);
        for (int &p : primes) {
            if (1ll * p * p > b) break;
            long long l = 1ll * p * ((a + p - 1) / p);
            if (l == p) l += p;
            int r = p * (b / p);
            if (l > r) continue;
            for (long long x = l; x <= r; x += p) {
                is_composite[x - a] = true;
            }
        }
        int res = 0;
        for (int i = 0; i <= b - a; ++i) {
            if (not is_composite[i]) {
                ++res;
            }
        }
        cout << "Case " << caso << ": " << res << '\n';
    }
    return 0;
}