// D 题参考实现（提交版：无 freopen）
// 按 b 升序排序；ans[k] = min_{i>=k} [ b_i + a_i + (前 i-1 道中 a 最小的 k-1 个之和) ]
// 差分 f(i,k+1)-f(i,k) = 前 i-1 中第 k 小的 a，随 i 单调不增 => Monge => 最优 i*(k) 单调不减
// => 分治优化 O(n log n) 次求值；每次求"前缀 t 小和"用可持久化权值线段树 O(log n)
// 总复杂度 O(n log^2 n)
#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;
typedef long long ll;

const int MAXN = 200005;
const int MAXNODE = MAXN * 20;
const ll INF = (ll)4e18;

struct Dish
{
    ll a, b;
};

bool cmpB(const Dish &x, const Dish &y)
{
    return x.b < y.b;
}

Dish d[MAXN];
ll val[MAXN];   // 去重后的 a，按 rank 1..K 存放

int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
ll sum[MAXNODE];
int tot = 0;
int root[MAXN];

int update(int prev, int l, int r, int pos, ll v)
{
    int cur = ++tot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + 1;
    sum[cur] = sum[prev] + v;
    if (l < r)
    {
        int mid = (l + r) >> 1;
        if (pos <= mid)
            lc[cur] = update(lc[prev], l, mid, pos, v);
        else
            rc[cur] = update(rc[prev], mid + 1, r, pos, v);
    }
    return cur;
}

// 版本 v（前 m 个 a）中取 t 个最小值的和，迭代版
ll query(int v, int K, int t)
{
    ll res = 0;
    int l = 1, r = K;
    while (t > 0 && v != 0)
    {
        if (cnt[v] <= t)
        {
            res += sum[v];
            break;
        }
        if (l == r)
        {
            res += (ll)t * val[l];
            break;
        }
        int mid = (l + r) >> 1;
        int lv = lc[v];
        if (cnt[lv] >= t)
        {
            v = lv;
            r = mid;
        }
        else
        {
            res += sum[lv];
            t -= cnt[lv];
            v = rc[v];
            l = mid + 1;
        }
    }
    return res;
}

ll ansv[MAXN];
int K;

void solve(int kL, int kR, int iL, int iR)
{
    if (kL > kR)
        return;
    int kM = (kL + kR) >> 1;
    int lo = max(iL, kM);
    ll best = INF;
    int bestI = lo;
    for (int i = lo; i <= iR; i++)
    {
        ll s = (kM == 1) ? 0 : query(root[i - 1], K, kM - 1);
        ll cand = d[i].b + d[i].a + s;
        if (cand < best)
        {
            best = cand;
            bestI = i;
        }
    }
    ansv[kM] = best;
    solve(kL, kM - 1, iL, bestI);
    solve(kM + 1, kR, bestI, iR);
}

int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld %lld", &d[i].a, &d[i].b);
    sort(d + 1, d + n + 1, cmpB);

    // 离散化 a
    vector<ll> tmp;
    tmp.reserve(n);
    for (int i = 1; i <= n; i++)
        tmp.push_back(d[i].a);
    sort(tmp.begin(), tmp.end());
    tmp.erase(unique(tmp.begin(), tmp.end()), tmp.end());
    K = (int)tmp.size();
    for (int i = 1; i <= K; i++)
        val[i] = tmp[i - 1];

    // 建可持久化权值线段树：root[i] = 前 i 道菜的 a
    root[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        int pos = (int)(lower_bound(tmp.begin(), tmp.end(), d[i].a) - tmp.begin()) + 1;
        root[i] = update(root[i - 1], 1, K, pos, d[i].a);
    }

    solve(1, n, 1, n);

    for (int k = 1; k <= n; k++)
        printf("%lld\n", ansv[k]);
    return 0;
}
