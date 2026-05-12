/**
 * File: POJ 2478.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 1000001;

long long ans[N];
vector<int> primes;
bitset<N> composite;

void init() {
    ans[1] = 1;
    for (int i = 2; i < N; ++i) {
        if (not composite[i]) {
            ans[i] = i - 1;
            primes.emplace_back(i);
        }
        for (int &p : primes) {
            if (i * p >= N) break;
            composite[i * p] = true;
            ans[i * p] = ans[i] * (p - 1);
            if (i % p == 0) {
                ans[i * p] = ans[i] * p;
                break;
            }
        }
    }
    ans[1] = 0;
    for (int i = 1; i < N; ++i) ans[i] += ans[i - 1];
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int n;
    while (cin >> n and n) {
        cout << ans[n] << '\n';
    }
    return 0;
}