/**
 * File: UVA 10706.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <math.h>
#include <bits/stdc++.h>
using namespace std;

vector<int> values;

int NOD(int x) {
    int res = 0;
    for (int i = 1; i * i <= x; ++i) {
        if (x % i == 0) {
            ++res;
            if (i * i != x) ++res;
        }
    }
    return res;
}

void init() {
    values.emplace_back(1);
    while (values.back() <= 1000000) {
        values.emplace_back(values.back() + NOD(values.back()));
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int l, r;
        cin >> l >> r;
        cout << "Case " << caso << ": " << upper_bound(values.begin(), values.end(), r) - lower_bound(values.begin(), values.end(), l) << '\n';
    }
    return 0;
}
