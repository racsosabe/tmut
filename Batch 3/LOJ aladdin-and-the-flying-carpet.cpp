/**
 * File: LOJ aladdin-and-the-flying-carpet.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 1000000;

bitset<N> composite;
vector<int> primes;

void backtracking(int pos, long long prod, vector<pair<long long, int>> &factors, vector<long long> &divisors) {
    if (pos == factors.size()) {
        divisors.emplace_back(prod);
        return;
    }
    long long pot = 1;
    for (int e = 0; e <= factors[pos].second; ++e) {
        backtracking(pos + 1, prod * pot, factors, divisors);
        pot *= factors[pos].first;
    }
}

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

int solve(long long a, long long b) {
    if (b > a / b) return 0;
    vector<pair<long long, int>> factors;
    for (int &p : primes) {
        if (1ll * p * p > a) break;
        if (a % p) continue;
        int e = 0;
        while (a % p == 0) {
            a /= p;
            ++e;
        }
        factors.emplace_back(p, e);
    }
    if (a > 1) {
        factors.emplace_back(a, 1);
    }
    vector<long long> divisors;
    backtracking(0, 1, factors, divisors);
    sort(divisors.begin(), divisors.end());
    long long rt = (long long)sqrt(a);
    return lower_bound(divisors.begin(), divisors.end(), rt) - lower_bound(divisors.begin(), divisors.end(), b);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        long long a, b;
        cin >> a >> b;
        cout << "Case " << caso << ": " << solve(a, b) << '\n';
    }
    return 0;
}