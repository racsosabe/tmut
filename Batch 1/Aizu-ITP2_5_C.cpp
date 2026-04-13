/**
 * File: Aizu-ITP2_5_C.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    if (prev_permutation(a.begin(), a.end())) {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    }
    next_permutation(a.begin(), a.end());
    for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    if (next_permutation(a.begin(), a.end())) {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    }
    return 0;
}