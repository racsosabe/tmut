/**
 * File: Aizu-ITP2_5_D-own-function.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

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
    iota(a.begin(), a.end(), 1);
    do {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    } while(next_perm(a));
    return 0;
}