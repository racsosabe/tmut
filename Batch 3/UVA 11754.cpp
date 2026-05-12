/**
 * File: UVA 11754.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int BOUND = 1 << 16;

long long add(long long a, long long b, long long m) {
    return (a + b) % m;
}

long long mul(long long a, long long b, long long m) {
    return a * b % m;
}

long long extended_euclid(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = extended_euclid(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long modular_inverse(long long a, long long m) {
    long long x, y;
    long long g = extended_euclid(a, m, x, y);
    return (x % m + m) % m;
}

void backtracking(int pos, int c, long long value, long long N, vector<vector<long long>> &a, vector<long long> &res) {
    if (pos == c) {
        res.emplace_back(value);
        return;
    }
    for (auto &x : a[pos]) {
        backtracking(pos + 1, c, add(value, x, N), N, a, res);
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int c, s;
    while (cin >> c >> s) {
        if (c == 0 and s == 0) break;
        vector<long long> m(c);
        vector<vector<long long>> a(c, vector<long long>());
        long long N = 1, P = 1;
        for (int i = 0; i < c; ++i) {
            int q;
            cin >> m[i] >> q;
            a[i].resize(q);
            for (int j = 0; j < q; ++j) {
                cin >> a[i][j];
            }
            N *= m[i];
            P *= q;
            if (a[i].size() > a[0].size()) {
                swap(a[0], a[i]);
                swap(m[0], m[i]);
            }
        }
        if (P <= BOUND) {
            // Generate all possible answers modulo N and iterate
            // Expected O(1) to find next value
            for (int i = 0; i < c; ++i) {
                long long Ni = N / m[i];
                long long f = mul(modular_inverse(Ni, m[i]), Ni, N);
                for (auto &r : a[i]) {
                    r = mul(r, f, N);
                }
            }
            vector<long long> remainders;
            backtracking(0, c, 0, N, a, remainders);
            sort(remainders.begin(), remainders.end());
            int ptr = 0;
            int coef = 0;
            while (s > 0) {
                long long value = 1ll * coef * N + remainders[ptr];
                if (value) {
                    cout << value << '\n';
                    --s;
                }
                ++ptr;
                if (ptr == P) ptr = 0, ++coef;
            }
        }
        else {
            // Iterate over the remainders of the one that has the most
            // Expected O(X / P) iterations to find next value
            for (int i = 0; i < c; ++i) sort(a[i].begin(), a[i].end());
            int ptr = 0;
            int coef = 0;
            while (s > 0) {
                long long value = 1ll * coef * m[0] + a[0][ptr];
                if (value) {
                    bool valid = true;
                    for (int i = 1; i < c; ++i) {
                        long long r = value % m[i];
                        vector<long long>::iterator it = lower_bound(a[i].begin(), a[i].end(), r);
                        if (it == a[i].end() or *it != r) {
                            valid = false;
                            break;
                        }
                    }
                    if (valid) {
                        cout << value << '\n';
                        --s;
                    }
                }
                ++ptr;
                if (ptr == a[0].size()) ptr = 0, ++coef;
            }
        }
        cout << '\n';
    }
    return 0;
}