/**
* File: Aizu-ALDS1_13_C.cpp
 * Author: racsosabe
 * Date: 6/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int n = 4;
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};

bool check_target(vector<vector<int>> &board) {
    int id = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != id) return false;
            ++id;
            if (id == 16) id = 0;
        }
    }
    return true;
}

void backtracking(int x, int y, int px, int py, vector<vector<int>> &board, int &res, int heuristic_dist, int steps = 0) {
    if (steps + heuristic_dist >= res) return;
    if (check_target(board)) {
        res = min(res, steps);
        return;
    }
    for (int k = 0; k < 4; ++k) {
        int vx = x + dx[k];
        int vy = y + dy[k];
        if (vx == px and vy == py) continue;
        if (vx < 0 or vx >= n or vy < 0 or vy >= n) continue;
        int value = board[vx][vy] - 1;
        int new_heuristic_dist = heuristic_dist - abs(vx - value / n) - abs(vy - value % n) + abs(x - value / n) + abs(y - value % n);
        swap(board[x][y], board[vx][vy]);
        backtracking(vx, vy, x, y, board, res, new_heuristic_dist, steps + 1);
        swap(board[x][y], board[vx][vy]);
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    vector<vector<int>> board(n, vector<int>(n));
    int x, y;
    int min_dist = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> board[i][j];
            if (board[i][j] == 0) {
                x = i;
                y = j;
            }
            else {
                int x = (board[i][j] - 1) / n;
                int y = (board[i][j] - 1) % n;
                min_dist += abs(x - i) + abs(y - j);
            }
        }
    }
    int res = 45;
    backtracking(x, y, -1, -1, board, res, min_dist);
    cout << res << '\n';
    return 0;
}