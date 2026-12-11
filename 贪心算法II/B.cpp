#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

using ll = long long;

const int INF = 0x3f3f3f3f;

vector<int> x;

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    int N = n * m - 1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            int xi;
            cin >> xi;
            x.push_back(xi);
        }
    }
    sort(x.begin(), x.end());
    int ans = 0, k = ceil((m + 1) / 2);
    for (int i = 0; i < n; i++)
    {
        N -= (m - k);
        ans += x[N];
        N -= 1;
    }
    cout << ans;
    return 0;
}