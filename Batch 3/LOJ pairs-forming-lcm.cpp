/**
 * File: LOJ pairs-forming-lcm.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 10000000;

bitset<N> composite;
vector<int> primes;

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

long long solve(long long n) {
    long long res = 1;
    for (int &p : primes) {
        if (1ll * p * p > n) break;
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) {
                ++e;
                n /= p;
            }
            res *= 2 * e + 1;
        }
    }
    if (n > 1) {
        res *= 3;
    }
    return (res - 1) / 2 + 1;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        long long n;
        cin >> n;
        cout << "Case " << caso << ": " << solve(n) << '\n';
    }
    return 0;
}