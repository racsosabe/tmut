/**
 * File: UVA 10706.cpp
 * Author: racsosabe
 * Date: 19/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

vector<unsigned int> sizes;

int digits(int x) {
    return x < 10 ? 1 : 1 + digits(x / 10);
}

void init() {
    unsigned int sum = 0;
    unsigned int value = 0;
    int at = 1;
    while (sum <= INT_MAX) {
        value += digits(at);
        sum += value;
        sizes.emplace_back(sum);
        ++at;
    }
}

int get_kth(int k) {
    int to = lower_bound(sizes.begin(), sizes.end(), k) - sizes.begin();
    if (to) k -= sizes[to - 1];
    int l = 1, r = 10, cnt = 1;
    while (true) {
        if ((r - l) * cnt >= k) break;
        k -= cnt * (r - l);
        l *= 10;
        r *= 10;
        ++cnt;
    }
    int value = l + (k + cnt - 1) / cnt - 1;
    if (k % cnt) k = cnt - k % cnt;
    else k = 0;
    while (k > 0) {
        value /= 10;
        --k;
    }
    return value % 10;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    while (t--) {
        int k;
        cin >> k;
        cout << get_kth(k) << '\n';
    }
    return 0;
}