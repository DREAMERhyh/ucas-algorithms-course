// B 题参考实现：最长上升子序列
// 思路：经典 O(n^2) DP
//   dp[i] = 以 a[i] 结尾的最长严格上升子序列长度
//   转移：dp[i] = max(dp[j] + 1)，对所有 j < i 且 a[j] < a[i]
//   答案：max(dp[i])，注意不是 dp[n-1]
// 复杂度：O(n^2)，n <= 2000 够用
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> a(n), dp(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        dp[i] = 1;  // 自己单独成序列
        for (int j = 0; j < i; j++)
            if (a[j] < a[i])  // 严格上升，不能用 <=
                dp[i] = max(dp[i], dp[j] + 1);
        ans = max(ans, dp[i]);
    }

    cout << ans << '\n';
    return 0;
}
