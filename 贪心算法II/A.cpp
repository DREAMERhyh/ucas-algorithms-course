#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

const int INF = 0x3f3f3f3f;

vector<pair<int, int>> ab;

bool cmp(const pair<int, int> &x, const pair<int, int> &y)
{
    return x.first + x.second < y.first + y.second;
}

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int ai, bi;
        cin >> ai >> bi;
        ab.push_back({ai, bi});
    }
    sort(ab.begin(), ab.end(), cmp);
    ll ans = ab[0].first, S = 0;
    for (auto [a, b] : ab)
    {
        ans = min(ans, a - S);
        S += b;
    }
    cout << ans;
    return 0;
}