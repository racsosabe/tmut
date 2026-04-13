/**
 * File: UVA-989.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

bool backtracking(int x, int y, int n, int m, vector<int> &squares, vector<int> &rows, vector<int> &cols, vector<vector<int>> &a) {
    if (x == m) {
        return true;
    }
    if (y == m) {
        return backtracking(x + 1, 0, n, m, squares, rows, cols, a);
    }
    if (~a[x][y]) {
        return backtracking(x, y + 1, n, m, squares, rows, cols, a);
    }
    int valid = (1 << m) - 1;
    int idx = (x / n) * n + (y / n);
    valid &= ~rows[x];
    valid &= ~cols[y];
    valid &= ~squares[idx];
    for (int mask = valid; mask > 0; mask &= mask - 1) {
        int value = __builtin_ctz(mask);
        a[x][y] = value;
        int p = (-mask) & mask;
        rows[x] |= p;
        cols[y] |= p;
        squares[idx] |= p;
        if (backtracking(x, y + 1, n, m, squares, rows, cols, a)) {
            return true;
        }
        a[x][y] = -1;
        rows[x] ^= p;
        cols[y] ^= p;
        squares[idx] ^= p;
    }
    return false;
}

bool solve(int n, vector<vector<int>> &a) {
    int m = n * n;
    vector<int> rows(m, 0), cols(m, 0), squares(m, 0);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            if (~a[i][j]) {
                int idx = (i / n) * n + (j / n);
                int p = 1 << a[i][j];
                if (rows[i] & p) return false;
                if (cols[j] & p) return false;
                if (squares[idx] & p) return false;
                rows[i] |= p;
                cols[j] |= p;
                squares[idx] |= p;
            }
        }
    }
    return backtracking(0, 0, n, m, squares, rows, cols, a);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int n;
    bool first = true;
    while (cin >> n) {
        if (not first) cout << '\n';
        first = false;
        int m = n * n;
        vector<vector<int>> a(m, vector<int>(m));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                cin >> a[i][j];
                --a[i][j];
            }
        }
        if (solve(n, a)) {
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < m; ++j) {
                    cout << a[i][j] + 1 << " \n"[j + 1 == m];
                }
            }
        }
        else {
            cout << "NO SOLUTION" << '\n';
        }
    }
    return 0;
}