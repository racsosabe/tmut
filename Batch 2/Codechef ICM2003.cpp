/**
 * File: Codechef ICM2003.cpp
 * Author: racsosabe
 * Date: 20/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

const int S = 21;
const long double PI = acos(-1);

long double b, c;

long double f(long double x) {
    return (x * x + b * x + c) / sin(x);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    while (t--) {
        cin >> b >> c;
        long double lo = 0, hi = PI / 2.0;
        for (int s = 0; s < S; ++s) {
            long double mi1 = lo + (hi - lo) / 3;
            long double mi2 = hi - (hi - lo) / 3;
            if (f(mi1) > f(mi2)) lo = mi1;
            else hi = mi2;
        }
        cout << setprecision(10) << fixed << f(lo) << '\n';
    }
    return 0;
}
