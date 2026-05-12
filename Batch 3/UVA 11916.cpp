/**
 * File: UVA 11916.cpp
 * Author: racsosabe
 * Date: 11/05/2026
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e8 + 7;

int mul(long long a, long long b) {
    return a * b % MOD;
}

int pow_mod(int a, int b) {
    int r = 1;
    while (b) {
        if (b & 1) r = mul(r, a);
        a = mul(a, a);
        b >>= 1;
    }
    return r;
}

int discrete_log(int a, int b) {
    int n = (int)sqrt(MOD + .0) + 1;

    int an = 1;
    for(int i = 0; i < n; ++i){
        an = mul(an, a);
    }
    unordered_map<int, int> vals;
    for(int p = 1, cur = an; p <= n; ++p){
        if(!vals.count(cur)){
            vals[cur] = p;
        }
        cur = mul(cur, an);
    }
    int res = -1;
    for(int q = 0, cur = b; q <= n; ++q){
        if(vals.count(cur)){
            int cand = vals[cur] * n - q;
            if(res == -1 or res > cand){
                res = cand;
            }
        }
        cur = mul(cur, a);
    }
    return res;
}

int f(int k, int n) {
    return mul(k, pow_mod(k - 1, n - 1));
}

int compute_with_m(int n, int m, int k, vector<pair<int, int>> &points) {
    if (n == 0) return -1;
    int l = 0;
    int res = 1;
    int libres = m;
    while (l < points.size()) {
        int r = l;
        while (r < points.size() and points[l].first == points[r].first) ++r;
        int last = 0;
        for (int i = l; i < r; ++i) {
            int cur_len = points[i].second - last - 1;
            if (cur_len > 0) {
                res = mul(res, f(k, cur_len));
            }
            last = points[i].second;
        }
        int cur_len = n - last;
        if (cur_len > 0) {
            res = mul(res, f(k, cur_len));
        }
        --libres;
        l = r;
    }
    res = mul(res, pow_mod(f(k, n), libres));
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int m, k, b, r;
        cin >> m >> k >> b >> r;
        vector<pair<int, int>> points;
        int max_x = 0;
        for (int i = 0; i < b; ++i) {
            int x, y;
            cin >> x >> y;
            max_x = max(max_x, x);
            points.emplace_back(y, x);
        }
        cout << "Case " << caso << ": ";
        sort(points.begin(), points.end());
        int cur = compute_with_m(max_x, m, k, points);
        if (cur == r) {
            cout << max_x << '\n';
            continue;
        }
        cur = compute_with_m(max_x + 1, m, k, points);
        if (cur == r) {
            cout << max_x + 1 << '\n';
            continue;
        }
        cur = mul(pow_mod(cur, MOD - 2), r);
        cout << discrete_log(pow_mod(k - 1, m), cur) + max_x + 1 << '\n';
    }
    return 0;
}