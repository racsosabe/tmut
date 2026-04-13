/**
 * File: CSES-1624.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int n = 8;

int backtracking(int row, vector<bool> &cols, vector<bool> &diag1, vector<bool> &diag2, vector<string> &board) {
    if (row == n) {
        return 1;
    }
    int res = 0;
    for (int col = 0; col < n; ++col) {
        if (cols[col]) continue;
        if (diag1[row + col]) continue;
        if (diag2[row - col + n - 1]) continue;
        if (board[row][col] == '*') continue;
        cols[col] = true;
        diag1[row + col] = true;
        diag2[row - col + n - 1] = true;
        res += backtracking(row + 1, cols, diag1, diag2, board);
        cols[col] = false;
        diag1[row + col] = false;
        diag2[row - col + n - 1] = false;
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    vector<string> board(n);
    for (int i = 0; i < n; ++i) {
        cin >> board[i];
    }
    vector<bool> cols(n, false), diag1(2 * n - 1, false), diag2(2 * n - 1, false);
    cout << backtracking(0, cols, diag1, diag2, board) << '\n';
    return 0;
}