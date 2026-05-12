/**
 * File: SPOJ GCDEX.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 1000001;

int mu[N];
long long phi[N];
long long ans[N];
vector<int> primes;
bitset<N> composite;

void init() {
    mu[1] = 1;
    phi[1] = 1;
    for (int i = 2; i < N; ++i) {
        if (not composite[i]) {
            primes.emplace_back(i);
            phi[i] = i - 1;
            mu[i] = -1;
        }
        for (int &p : primes) {
            if (i * p >= N) break;
            composite[i * p] = true;
            phi[i * p] = phi[i] * (p - 1);
            mu[i * p] = -mu[i];
            if (i % p == 0) {
                phi[i * p] = phi[i] * p;
                mu[i * p] = 0;
                break;
            }
        }
    }
    phi[1] = 0;
    for (int i = 1; i < N; ++i) {
        phi[i] += phi[i - 1];
    }
}

long long sum(int l, int r) {
    return 1ll * r * (r + 1) / 2 - 1ll * l * (l - 1) / 2;
}

long long solve(int n) {
    long long res = 0;
    for (int l = 1; l <= n; ) {
        int r = n / (n / l);
        int k = n / l;
        res += sum(l, r) * phi[k];
        l = r + 1;
    }
    return res;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    init();
    int n;
    while (cin >> n) {
        if (n == 0) break;
        cout << solve(n) << '\n';
    }
    return 0;
}
