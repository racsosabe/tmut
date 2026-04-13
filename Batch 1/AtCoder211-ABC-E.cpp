/**
 * File: AtCoder211-ABC-E.cpp
 * Author: racsosabe
 * Date: 8/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int N = 8;
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};

int n;
int k;
string s[N];

int backtracking(int left) {
    if (left == 0) {
        return 1;
    }
    int res = 0;
    vector<pair<int, int>> to_restore;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (s[i][j] != '.') continue;
            bool valid = false;
            for (int k = 0; k < 4; ++k) {
                int vx = i + dx[k];
                int vy = j + dy[k];
                if (vx < 0 or vx >= n or vy < 0 or vy >= n) continue;
                if (s[vx][vy] == '@') valid = true;
            }
            if (not valid) continue;
            s[i][j] = '@';
            res += backtracking(left - 1);
            s[i][j] = '#';
            to_restore.emplace_back(i, j);
        }
    }
    for (auto &e : to_restore) {
        s[e.first][e.second] = '.';
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n >> k;
    for (int i = 0; i < n; ++i) cin >> s[i];
    int res = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (s[i][j] == '#') continue;
            s[i][j] = '@';
            res += backtracking(k - 1);
            s[i][j] = '#';
        }
    }
    cout << res << '\n';
    return 0;
}