/**
 * File: UVA 11621.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> values;

void init() {
    int p1 = 1;
    for (int i = 0; i < 31; ++i, p1 <<= 1) {
        int p2 = 1;
        for (int j = 0; j <= 19; ++j, p2 *= 3) {
            if (1ll * p1 * p2 > (1LL << 31)) break;
            values.emplace_back(p1 * p2);
        }
    }
    sort(values.begin(), values.end());
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int n;
    while (cin >> n) {
        if (n == 0) break;
        cout << *lower_bound(values.begin(), values.end(), n) << '\n';
    }
    return 0;
}