/**
 * File: UVA-574.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

void print(vector<pair<int, int>> &v, vector<int> &cnt) {
    bool first = true;
    for (int i = 0; i < cnt.size(); ++i) {
        int value = v[i].first;
        for (int j = 0; j < cnt[i]; ++j) {
            if (not first) cout << '+';
            first = false;
            cout << value;
        }
    }
    cout << '\n';
}

bool backtracking(int left, int pos, vector<pair<int, int>> &v, vector<int> &cnt) {
    if (pos == v.size()) {
        if (left == 0) {
            print(v, cnt);
            return true;
        }
        return false;
    }
    bool res = false;
    for (int x = v[pos].second; x >= 0; --x) {
        if (x * v[pos].first > left) continue;
        cnt[pos] = x;
        res |= backtracking(left - x * v[pos].first, pos + 1, v, cnt);
        cnt[pos] = 0;
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int target, n;
    while (cin >> target >> n) {
        if (n == 0) break;
        vector<pair<int, int>> v;
        int last = -1;
        int cnt = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            if (last == x) ++cnt;
            else {
                if (cnt > 0) {
                    v.emplace_back(last, cnt);
                }
                last = x;
                cnt = 1;
            }
        }
        if (cnt > 0) v.emplace_back(last, cnt);
        cout << "Sums of " << target << ":" << '\n';
        vector<int> cur_cnt(v.size(), 0);
        if (not backtracking(target, 0, v, cur_cnt)) {
            cout << "NONE" << '\n';
        }

    }
    return 0;
}