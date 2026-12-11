#include <cstdio>
#include <algorithm>

using namespace std;

int n;
long long W;
struct Item {
    long long w, v;
};

Item a[105];
long long sufW[105];
long long sufV[105];
long long best;

bool cmp(const Item &x, const Item &y) {
    return (long double)x.v * y.w > (long double)y.v * x.w;
}

double fracBound(int i, long long cap) {
    int lo = 0, hi = n - i;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (sufW[i] - sufW[i + mid] <= cap) lo = mid;
        else hi = mid - 1;
    }
    int t = lo;
    double val = (double)(sufV[i] - sufV[i + t]);
    if (i + t < n) {
        long long rem = cap - (sufW[i] - sufW[i + t]);
        val += (double)rem * ((double)a[i + t].v / (double)a[i + t].w);
    }
    return val;
}

void dfs(int i, long long curW, long long curV) {
    if (curV > best) best = curV;
    if (i == n) return;
    if (curW + sufW[i] <= W) {
        if (curV + sufV[i] > best) best = curV + sufV[i];
        return;
    }
    if (curV + fracBound(i, W - curW) <= (double)best + 0.5) return;
    if (curW + a[i].w <= W) dfs(i + 1, curW + a[i].w, curV + a[i].v);
    dfs(i + 1, curW, curV);
}

int main() {
    scanf("%d %lld", &n, &W);
    int m = 0;
    for (int i = 0; i < n; ++i) {
        long long w, v;
        scanf("%lld %lld", &w, &v);
        if (w <= W) {
            a[m].w = w;
            a[m].v = v;
            ++m;
        }
    }
    n = m;
    sort(a, a + n, cmp);
    sufW[n] = 0;
    sufV[n] = 0;
    for (int i = n - 1; i >= 0; --i) {
        sufW[i] = sufW[i + 1] + a[i].w;
        sufV[i] = sufV[i + 1] + a[i].v;
    }
    long long cap = W;
    best = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].w <= cap) {
            cap -= a[i].w;
            best += a[i].v;
        }
    }
    dfs(0, 0, 0);
    printf("%lld\n", best);
    return 0;
}
