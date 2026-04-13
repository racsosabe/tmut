/**
 * File: CF193-D1-B.cpp
 * Author: racsosabe
 * Date: 8/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

int n, u, r;
vector<int> carry;
vector<int> b, p, k, ip;

long long compute_cost(vector<int> &a) {
    long long res = 0;
    for (int i = 0; i < n; ++i) {
        res += 1ll * a[i] * k[i];
    }
    return res;
}

void apply_1(vector<int> &a, vector<int> &b) {
    for (int i = 0; i < n; ++i) {
        a[i] ^= b[i];
    }
}

void apply_2(vector<int> &a, vector<int> &perm, int sign) {
    for (int i = 0; i < n; ++i) {
        carry[i] = a[perm[i]] + sign * r;
    }
    copy(carry.begin(), carry.end(), a.begin());
}

long long backtracking(int pos, vector<int> &a, int last = -1) {
    if (pos == u) {
        return compute_cost(a);
    }
    long long res = (u - pos) & 1 ? LLONG_MIN : compute_cost(a);
    if (last == 1) {
        apply_2(a, p, 1);
        res = max(res, backtracking(pos + 1, a, 2));
        apply_2(a, ip, -1);
    }
    else {
        apply_1(a, b);
        res = max(res, backtracking(pos + 1, a, 1));
        apply_1(a, b);

        apply_2(a, p, 1);
        res = max(res, backtracking(pos + 1, a, 2));
        apply_2(a, ip, -1);
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n >> u >> r;
    vector<int> a(n);
    b.resize(n);
    p.resize(n);
    ip.resize(n);
    k.resize(n);
    carry.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];
    for (int i = 0; i < n; ++i) cin >> k[i];
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
        --p[i];
        ip[p[i]] = i;
    }
    cout << backtracking(0, a) << '\n';
    return 0;
}