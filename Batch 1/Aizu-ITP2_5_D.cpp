/**
 * File: Aizu-ITP2_5_D.cpp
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
    iota(a.begin(), a.end(), 1);
    do {
        for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
    } while(next_permutation(a.begin(), a.end()));
    return 0;
}