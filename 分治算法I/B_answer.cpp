#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace std;
using ll = long long;
using ld = double;

const int MAXN = 200005;

struct Point
{
    ld x, y;
};

vector<Point> pts;
Point tmp[MAXN];  
Point buf[MAXN];  
Point strip[MAXN];

bool cmpX(const Point &a, const Point &b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}

ld dist2(ld dx, ld dy)
{
    return dx * dx + dy * dy;
}

ld dist(int l, int r)
{
    int cnt = r - l + 1;
    if (cnt <= 3)
    {
        ld best = 1e30;
        for (int i = l; i <= r; i++)
            for (int j = i + 1; j <= r; j++)
                best = min(best, dist2(pts[i].x - pts[j].x, pts[i].y - pts[j].y));
        for (int i = l; i <= r; i++)
            tmp[i] = pts[i];
        for (int i = l; i <= r; i++)
            for (int j = i + 1; j <= r; j++)
                if (tmp[j].y < tmp[i].y)
                    swap(tmp[i], tmp[j]);
        return best;
    }

    int mid = (l + r) / 2;
    ld d = min(dist(l, mid), dist(mid + 1, r));
    int p = l, q = mid + 1, t = l;
    while (p <= mid && q <= r)
        buf[t++] = (tmp[p].y <= tmp[q].y) ? tmp[p++] : tmp[q++];
    while (p <= mid)
        buf[t++] = tmp[p++];
    while (q <= r)
        buf[t++] = tmp[q++];
    for (int i = l; i <= r; i++)
        tmp[i] = buf[i];

    ld midx = pts[mid].x;
    int m = 0;
    for (int i = l; i <= r; i++)
    {
        ld dx = tmp[i].x - midx;
        if (dx * dx < d)
            strip[m++] = tmp[i];
    }
    for (int i = 0; i < m; i++)
        for (int j = i + 1; j < m && j - i <= 8; j++)
        {
            ld dy = strip[j].y - strip[i].y;
            if (dy * dy >= d)
                break;
            d = min(d, dist2(strip[j].x - strip[i].x, dy));
        }

    return d;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    scanf("%d", &N);
    pts.resize(N);
    for (int i = 0; i < N; i++)
        scanf("%lf %lf", &pts[i].x, &pts[i].y);

    sort(pts.begin(), pts.end(), cmpX);
    ld ans = dist(0, N - 1);
    printf("%.3f", (double)(sqrt(ans) / 2));
    return 0;
}
