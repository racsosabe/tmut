/**
 * File: UVA 12965.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n), b(m);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < m; ++i) cin >> b[i];
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        int res = 0;
        int best = (a.end() - upper_bound(a.begin(), a.end(), 0)) + (lower_bound(b.begin(), b.end(), 0) - b.begin());
        for (auto &x : a) {
            int cur = (a.end() - upper_bound(a.begin(), a.end(), x)) + (lower_bound(b.begin(), b.end(), x) - b.begin());
            if (cur < best) {
                best = cur;
                res = x;
            }
        }
        for (auto &x : b) {
            int cur = (a.end() - upper_bound(a.begin(), a.end(), x)) + (lower_bound(b.begin(), b.end(), x) - b.begin());
            if (cur < best) {
                best = cur;
                res = x;
            }
        }
        cout << res << " " << best << '\n';
    }
    return 0;
}