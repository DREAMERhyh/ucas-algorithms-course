#include <iostream>
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

const int INF = 0x3f3f3f3f;
vector<int> s, pre_max(100005), pre_min(100005), suf_max(100005), suf_min(100005);

int main()
{
    // freopen("in.txt", "r", stdin);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, k;
    cin >> n >> k;
    int num = n;
    while (num--)
    {
        int a;
        cin >> a;
        s.push_back(a);
    }
    int result = INF;
    pre_max[0] = 0;
    pre_min[0] = INF;
    suf_max[n + 1] = 0;
    suf_min[n + 1] = INF;

    for (int j = 1; j <= n; j++)
    {
        pre_max[j] = max(pre_max[j - 1], s[j - 1]);
        pre_min[j] = min(pre_min[j - 1], s[j - 1]);
    }
    for (int j = n; j >= 1; j--)
    {
        suf_max[j] = max(suf_max[j + 1], s[j - 1]);
        suf_min[j] = min(suf_min[j + 1], s[j - 1]);
    }
    for (int i = 1; i <= n - k + 1; i++)
    {
        int maxv = max(pre_max[i - 1], suf_max[i + k]);
        int minv = min(pre_min[i - 1], suf_min[i + k]);
        if (result > maxv - minv)
            result = maxv - minv;
    }
    cout << result;
    return 0;
}