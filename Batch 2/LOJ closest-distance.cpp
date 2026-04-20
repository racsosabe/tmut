/**
 * File: LOJ closest-distance.cpp
 * Author: racsosabe
 * Date: 20/04/2026
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; ++caso) {
        int ax, ay, bx, by, cx, cy, dx, dy;
        cin >> ax >> ay >> bx >> by >> cx >> cy >> dx >> dy;
        long double lo = 0, hi = 1;
        for (int i = 0; i < 80; ++i) {
            long double mi1 = lo + (hi - lo) / 3;
            long double x1 = ax + mi1 * (bx - ax);
            long double y1 = ay + mi1 * (by - ay);
            long double x2 = cx + mi1 * (dx - cx);
            long double y2 = cy + mi1 * (dy - cy);
            long double f1 = hypot(x1 - x2, y1 - y2);
            long double mi2 = hi - (hi - lo) / 3;
            long double x3 = ax + mi2 * (bx - ax);
            long double y3 = ay + mi2 * (by - ay);
            long double x4 = cx + mi2 * (dx - cx);
            long double y4 = cy + mi2 * (dy - cy);
            long double f2 = hypot(x3 - x4, y3 - y4);
            if (f1 > f2) {
                lo = mi1;
            }
            else {
                hi = mi2;
            }
        }
        cout << "Case " << caso << ": ";
        long double x1 = ax + lo * (bx - ax);
        long double y1 = ay + lo * (by - ay);
        long double x2 = cx + lo * (dx - cx);
        long double y2 = cy + lo * (dy - cy);
        cout << setprecision(10) << fixed << hypot(x1 - x2, y1 - y2) << '\n';
    }
    return 0;
}