// Assignment2/question1.cpp

#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

struct Point {
    ll x, y;
};

ll cross(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y)
         - (b.y - a.y) * (c.x - a.x);
}

bool onSegment(Point a, Point b, Point p) {
    return cross(a, b, p) == 0 &&
           p.x >= min(a.x, b.x) &&
           p.x <= max(a.x, b.x) &&
           p.y >= min(a.y, b.y) &&
           p.y <= max(a.y, b.y);
}

bool insideConvexPolygon(const vector<Point>& hull, Point p) {
    int n = hull.size();

    if (n == 1)
        return p.x == hull[0].x && p.y == hull[0].y;

    if (n == 2)
        return onSegment(hull[0], hull[1], p);

    Point o = hull[0];

    ll left = cross(o, hull[1], p);
    ll right = cross(o, hull[n - 1], p);

    if (left < 0 || right > 0)
        return false;

    if (left == 0)
        return onSegment(o, hull[1], p);

    if (right == 0)
        return onSegment(o, hull[n - 1], p);

    int low = 1, high = n - 1;

    while (high - low > 1) {
        int mid = (low + high) / 2;

        if (cross(o, hull[mid], p) >= 0)
            low = mid;
        else
            high = mid;
    }

    ll side = cross(hull[low], hull[low + 1], p);

    if (side < 0)
        return false;

    if (side == 0)
        return onSegment(hull[low], hull[low + 1], p);

    return true;
}

int main() {
    int n, k;
    cin >> n;

    vector<Point> hull(n);

    for (int i = 0; i < n; i++)
        cin >> hull[i].x >> hull[i].y;

    cin >> k;

    while (k--) {
        Point p;
        cin >> p.x >> p.y;

        if (insideConvexPolygon(hull, p))
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}
