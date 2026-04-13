/**
 * File: CF102040-GYM-D.cpp
 * Author: racsosabe
 * Date: 8/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int E = 28;
const int M = 9;

const vector<int> irreducible = {
    2,
    3,
    5,
    7,
    11,
    13,
    14,
    15,
    17,
    18,
    19,
    20,
    21,
    22,
    23,
    25,
    26,
    27
};

string s;
int id[E];
vector<int> ans;
vector<int> C[E];
vector<int> primes;
vector<int> current;


bool are_equal(vector<int> &a, string &s) {
    if (a.size() != s.size()) return false;
    for (int i = 0; i < s.size(); ++i) {
        if (a[i] != s[i] - 'a' + 2) return false;
    }
    return true;
}

bool prime(int x) {
    for (int i = 2; i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return true;
}

int get(int x, int p) {
    return x < p ? 0 : x / p + get(x / p, p);
}

void get_solutions(int cnt, vector<int> &frec, int last_pos = (int)irreducible.size() - 1) {
    if (cnt == 0) {
        reverse(current.begin(), current.end());
        if (are_equal(current, s)) {
            if (next_permutation(current.begin(), current.end())) {
                if (ans.empty() or ans > current) ans = current;
                prev_permutation(current.begin(), current.end());
            }
        }
        else {
            if (ans.empty() or ans > current) ans = current;
        }
        reverse(current.begin(), current.end());
        return;
    }
    if (last_pos < 0) return;
    int last = irreducible[last_pos];
    if (~id[last]) {
        int times = frec[id[last]];
        bool valid = true;
        for (int j = 0; j <= id[last]; ++j) {
            if (frec[j] < C[last][j] * times) valid = false;
        }
        if (!valid) return;
        for (int s = 0; s < times; ++s) {
            current.emplace_back(last);
        }
        int new_cnt = cnt;
        for (int j = 0; j < frec.size(); ++j) {
            frec[j] -= C[last][j] * times;
            new_cnt -= C[last][j] * times;
        }
        get_solutions(new_cnt, frec, last_pos - 1);
        for (int j = 0; j < frec.size(); ++j) {
            frec[j] += C[last][j] * times;
        }
        for (int s = 0; s < times; ++s) {
            current.pop_back();
        }
    }
    else {
        bool valid = true;
        for (int j = 0; j < frec.size(); ++j) {
            if (frec[j] < C[last][j]) valid = false;
        }
        if (valid) {
            current.emplace_back(last);
            int new_cnt = cnt;
            for (int j = 0; j < frec.size(); ++j) {
                frec[j] -= C[last][j];
                new_cnt -= C[last][j];
            }
            get_solutions(new_cnt, frec, last_pos);
            for (int j = 0; j < frec.size(); ++j) {
                frec[j] += C[last][j];
            }
            current.pop_back();
        }
        get_solutions(cnt, frec, last_pos - 1);
    }
}

void init() {
    int p = 0;
    fill_n(id, E, -1);
    for (int i = 2; i < E; ++i) {
        if (prime(i)) {
            id[i] = p++;
            primes.emplace_back(i);
        }
    }
    assert(p == M);
    for (int i = 2; i < E; ++i) {
        C[i].resize(p);
        for (int j = 0; j < p; ++j) {
            C[i][j] = get(i, primes[j]);
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    init();
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        cin >> s;
        vector<int> frec(M, 0);
        int cnt = 0;
        for (auto &c: s) {
            int d = c - 'a' + 2;
            for (int j = 0; j < M; ++j) {
                frec[j] += C[d][j];
                cnt += C[d][j];
            }
        }
        ans.clear();
        get_solutions(cnt, frec);
        cout << "Case " << caso << ": ";
        if (ans.empty()) {
            cout << "Impossible" << '\n';
        }
        else {
            for (auto &c : ans) {
                cout << char('a' + c - 2);
            }
            cout << '\n';
        }

    }
    return 0;
}