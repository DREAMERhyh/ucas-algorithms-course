#include <iostream>
#include <cstring>
#include <algorithm>

const int INF = 0x3f3f3f3f;

int dp[25][85];

using namespace std;

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    memset(dp, 0x3f, sizeof dp);
    dp[0][0] = 0;

    int x, y, n;
    cin >> x >> y;
    cin >> n;
    int n1 = n;
    while (n1--)
    {
        int xi, yi, pi;
        cin >> xi >> yi >> pi;
        for (int i = x; i >= 0; i--)
        {
            for (int j = y; j >= 0; j--)
            {
                dp[i][j] = min(dp[i][j], dp[max(0, i - xi)][max(0, j - yi)] + pi);
            }
        }
    }
    cout << dp[x][y];
    return 0;
}