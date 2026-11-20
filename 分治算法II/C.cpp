#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <cmath>

using namespace std;
using ll = long long;

const int INFINT = 0x3f3f3f3f;
const long long INFLL = 0x3f3f3f3f3f3f3f3f;

vector<pair<int, int>> provider;
vector<pair<int, int>> consumer;
vector<pair<int, int>> p_undominated;
vector<pair<int, int>> c_undominated;
ll ans = 0;

void solve(int l, int r, int optL, int optR);

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int m, n;
    cin >> m >> n;
    int m1 = m, n1 = n;
    while (m1--)
    {
        int pi, di;
        cin >> pi >> di;
        provider.push_back({pi, di});
    }
    while (n1--)
    {
        int qj, ej;
        cin >> qj >> ej;
        consumer.push_back({qj, ej});
    }
    sort(provider.begin(), provider.end());
    sort(consumer.begin(), consumer.end(), greater<pair<int, int>>());
    int dbest = INFINT, ebest = -INFINT;
    for (auto x : provider)
    {
        if (x.second < dbest)
        {
            dbest = x.second;
            p_undominated.push_back(x);
        }
    }
    for (auto x : consumer)
    {
        if (x.second > ebest)
        {
            ebest = x.second;
            c_undominated.push_back(x);
        }
    }
    reverse(c_undominated.begin(), c_undominated.end());

    int ncol = (int)c_undominated.size();
    int L = 0, R = -1;
    vector<pair<int, int>> pu2;
    for (auto x : p_undominated)
    {
        while (L < ncol && c_undominated[L].first <= x.first)
            L++; // 第一个 q > p
        while (R + 1 < ncol && c_undominated[R + 1].second > x.second)
            R++; // 最后一个 e > d
        if (L <= R)
            pu2.push_back(x); // 有交集：这一行至少存在一对能赚钱的配对
    }
    p_undominated = pu2; // 后面 solve 直接用，不用改

    if (!p_undominated.empty())
        solve(0, (int)p_undominated.size() - 1, 0, (int)c_undominated.size() - 1);

    cout << ans << '\n';
    return 0;
}

void solve(int l, int r, int optL, int optR)
{
    if (l > r)
    {
        return;
    }
    int mid = (l + r) / 2;
    ll best = -INFLL;
    int j1 = optL;
    for (int j = optL; j <= optR; j++)
    {
        ll cur;
        if (c_undominated[j].second <= p_undominated[mid].second ||
            c_undominated[j].first <= p_undominated[mid].first)
            cur = -INFLL; // 天数不够 或 价格倒挂 → 不能选
        else
            cur = 1LL * (c_undominated[j].first - p_undominated[mid].first) * (c_undominated[j].second - p_undominated[mid].second);

        if (cur > best)
        {
            best = cur;
            j1 = j;
        }
    }
    ans = max(ans, best);
    solve(l, mid - 1, optL, j1);
    solve(mid + 1, r, j1, optR);
    return;
}