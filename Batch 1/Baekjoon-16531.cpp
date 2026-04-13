/**
 * File: Baekjoon-16531.cpp
 * Author: racsosabe
 * Date: 8/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> pos, neg;
vector<vector<int>> res;

void add_answer() {
    vector<int> ans;
    for (int i = (int)neg.size() - 1; i >= 0; --i) {
        ans.emplace_back(neg[i]);
    }
    for (int &x : pos) {
        ans.emplace_back(x);
    }
    res.emplace_back(ans);
}

bool matches(vector<int> &a, vector<int> &match, int l, int r, int d) {
    int ptr = l;
    fill_n(match.begin() + l, r - l + 1, -1);
    for (int i = l; i <= r; ++i) {
        if (~match[i]) continue;
        ptr = max(ptr, i + 1);
        while (ptr <= r and (~match[ptr] or a[ptr] < a[i] + d)) ++ptr;
        if (ptr > r) return false;
        if (a[ptr] != a[i] + d) return false;
        match[ptr] = i;
        match[i] = ptr;
    }
    return true;
}

void compute_halves(vector<int> &a, vector<int> &match, int l, int r) {
    int ptr = l;
    int ptr2 = (l + r + 1) / 2;
    for (int i = l; i <= r; ++i) {
        if (i < match[i]) {
            match[i] = ptr++;
        }
        else {
            match[i] = ptr2++;
        }
    }
    for (int i = l; i <= r; ++i) {
        if (i != match[i]) {
            int at = match[i];
            do {
                int nxt_at = match[at];
                swap(a[i], a[at]);
                swap(match[i], match[at]);
                at = nxt_at;
            } while (at != i);
        }
    }
}

void backtracking(vector<int> &a, vector<int> &match, int l, int r) {
    if (l == r) {
        if (a[l] == 0) {
            add_answer();
        }
        return;
    }
    int d = a[r] - a[r - 1];
    if (not matches(a, match, l, r, d)) return;
    compute_halves(a, match, l, r);
    int mi = (l + r) / 2;
    if (pos.empty() or d >= pos.back()) {
        pos.emplace_back(d);
        backtracking(a, match, l, mi);
        pos.pop_back();
    }
    if (neg.empty() or -d <= neg.back()) {
        neg.emplace_back(-d);
        backtracking(a, match, mi + 1, r);
        neg.pop_back();
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    int n;
    cin >> n;
    int m = 1 << n;
    vector<int> a(m);
    for (int i = 0; i < m; ++i) {
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    vector<int> b(m, -1);
    backtracking(a, b, 0, m - 1);
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    for (auto &v : res) {
        for (auto &x : v) {
            cout << x << " ";
        }
        cout << '\n';
    }
    return 0;
}
