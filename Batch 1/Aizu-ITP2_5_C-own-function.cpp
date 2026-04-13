/**
 * File: Aizu-ITP2_5_C-own-function.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

bool prev_perm(vector<int> &a) {
    bool sorted = true; // increasing
    for (int i = 1; i < a.size(); ++i) {
        if (a[i - 1] > a[i]) sorted = false;
    }
    if (sorted) return false;
    int r = a.size() - 1;
    while (a[r - 1] <= a[r]) --r;
    int l = a.size();
    while (a[--l] > a[r - 1]);
    swap(a[r - 1], a[l]);
    reverse(a.begin() + r, a.end());
    return true;
}

bool next_perm(vector<int> &a) {
    bool sorted = true; // decreasing
    for (int i = 1; i < a.size(); ++i) {
        if (a[i - 1] < a[i]) sorted = false;
    }
    if (sorted) return false;
    int r = a.size() - 1;
    while (a[r - 1] > a[r]) --r;
    int value = a[r - 1];
    int where = a.size() - 1;
    while (where > r and a[where] < value) --where;
    swap(a[r - 1], a[where]);
    reverse(a.begin() + r, a.end());
    return true;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    if (prev_perm(a)) {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
        next_perm(a);
    }
    for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    if (next_perm(a)) {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    }
    return 0;
}