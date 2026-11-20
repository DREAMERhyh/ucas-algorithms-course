#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;
using ll = long long;
using ld = long double;

const ld INF = 1e30;

struct Point
{
    ld x, y;
};

vector<Point> pts;
vector<Point> buf;

ld dist2(ld dx, ld dy);
bool cmp(const Point &a, const Point &b);
ld dist(int l, int r);

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    int N1 = N;
    while (N1--)
    {
        ld x, y;
        cin >> x >> y;
        Point p = {x, y};
        pts.push_back(p);
    }
    sort(pts.begin(), pts.end(), cmp);
    ld ans;
    ans = dist(0, N - 1);
    cout << fixed << setprecision(3) << sqrt(ans) / 2;
    return 0;
}

ld dist2(ld dx, ld dy)
{
    return dx * dx + dy * dy;
}

bool cmp(const Point &a, const Point &b)
{
    if (a.x != b.x)
    {
        return a.x < b.x;
    }
    return a.y < b.y;
}

bool cmp_y(const Point &a, const Point &b)
{
    if (a.y != b.y)
    {
        return a.y < b.y;
    }
    return a.x < b.x;
}

ld dist(int l, int r)
{
    int cnt = r - l + 1;
    if (cnt <= 3)
    {
        ld best = INF;
        for (int j = l; j <= r; j++)
        {
            for (int i = l; i < j; i++)
            {
                best = min(best, dist2(pts[i].x - pts[j].x, pts[i].y - pts[j].y));
            }
        }
        return best;
    }
    int mid = (l + r) / 2;
    ld dleft = dist(l, mid);
    ld dright = dist(mid + 1, r);
    ld dbest = min(dleft, dright);
    ld midx = pts[mid].x;
    buf.clear();
    for (int i = l; i <= r; i++)
    {
        if ((pts[i].x - midx) * (pts[i].x - midx) < dbest)
        {
            buf.push_back(pts[i]);
        }
    }
    sort(buf.begin(), buf.end(), cmp_y);
    int m = buf.size();
    for (int i = 0; i <= m - 1; i++)
    {
        for (int j = i + 1; j <= m - 1; j++)
        {
            ld dy = buf[j].y - buf[i].y;

            if (dy * dy >= dbest)
                break;
            dbest = min(dbest, dist2(buf[i].x - buf[j].x, dy));
        }
    }
    return dbest;
}