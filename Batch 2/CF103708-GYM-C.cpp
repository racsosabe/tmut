/**
 * File: CF103708-GYM-C.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 500000 + 5;

int n, q;
int a[N];

long long f(int at, vector<tuple<int, int, int>> &v) {
    long long cnt = 0;
    for (auto &e : v) {
        int l, r, x;
        tie(l, r, x) = e;
        if (at < l) continue;
        cnt += 1ll * (min(at, r) - l + 1) * x;
    }
    return cnt;
}

int get_kth(long long k, vector<tuple<int, int, int>> &v) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mi = lo + (hi - lo) / 2;
        if (f(mi, v) < k) lo = mi + 1;
        else hi = mi;
    }
    return lo;
}

void solve(vector<tuple<int, int, int>> &v) {
    long long cnt = 0;
    for (auto &e : v) {
        int l, r, x;
        tie(l, r, x) = e;
        cnt += 1ll * (r - l + 1) * x;
    }
    if (cnt & 1) {
        cout << a[get_kth((cnt + 1) / 2, v)] << '\n';
    }
    else {
        int at = get_kth(cnt / 2, v);
        if (f(at, v) >= cnt / 2 + 1) {
            cout << a[at] << '\n';
        }
        else {
            int res = a[at] + a[at + 1];
            cout << res / 2;
            if (res % 2) cout << ".5" << '\n';
            else cout << '\n';
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n >> q;
    for (int i = 0; i < n; ++i) cin >> a[i];
    while (q--) {
        int k;
        cin >> k;
        vector<tuple<int, int, int>> v;
        for (int i = 0; i < k; ++i) {
            int l, r, x;
            cin >> l >> r >> x;
            --l; --r;
            v.emplace_back(l, r, x);
        }
        solve(v);
    }
    return 0;
}