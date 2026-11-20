#include <iostream>
#include <cstring>
#include <algorithm>

const int INF = 0x3f3f3f3f;

using namespace std;

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        int dp[2][2][2];
        int ndp[2][2][2];
        memset(dp, 0x3f, sizeof dp);
        dp[0][0][0] = 0;
        int n;
        cin >> n;
        for (int idx = 1; idx <= n; idx++)
        {
            memset(ndp, 0x3f, sizeof ndp);
            int si;
            cin >> si;
            for (int i = 0; i <= 1; i++)
            {
                for (int j = 0; j <= 1; j++)
                {
                    for (int k = 0; k <= 1; k++)
                    {
                        if (dp[i][j][k] >= INF)
                            continue;
                        for (int p = 0; p <= 1; p++)
                        {
                            if (idx > n - 3 && p == 1)
                                continue;
                            int cover = i + j + k + p;
                            if (cover > si)
                                continue;
                            int cost = (si - cover == 1) ? 1 : 0;
                            ndp[j][k][p] = min(ndp[j][k][p], dp[i][j][k] + cost);
                        }
                    }
                }
            }
            swap(dp, ndp);
        }
        int ans = INF;
        for (int i = 0; i <= 1; i++)
            for (int j = 0; j <= 1; j++)
                for (int k = 0; k <= 1; k++)
                    ans = min(ans, dp[i][j][k]);
        cout << ans << '\n';
    }
    return 0;
}