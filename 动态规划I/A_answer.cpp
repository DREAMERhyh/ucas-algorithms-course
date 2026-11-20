// A 题参考实现：跳舞机
// 思路：状态压缩 DP
//   dp[x] = 处理完当前箭头后，一只脚站在"当前箭头所指按钮"、另一只脚在 x 的最小总能量
//   为什么只记一只脚：踩完当前箭头后，踩它的那只脚必然停在当前箭头上
//   每个状态有 2 种踩法（用站在箭头上的脚 / 用另一只脚），两种都要保留取 min（不能贪心）
// 复杂度：每组 O(|s|)，空间 O(1)
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int INF = 1000000000;

// 按钮编号：0=L 1=R 2=U 3=D
// cost[i][j] = 从按钮 i 移动到按钮 j 消耗的能量（题面表格）
const int cost[4][4] = {
    {0, 3, 2, 4},  // L
    {1, 0, 3, 2},  // R
    {3, 2, 0, 2},  // U
    {1, 3, 2, 0},  // D
};

int id(char c)
{
    if (c == 'L') return 0;
    if (c == 'R') return 1;
    if (c == 'U') return 2;
    return 3;  // 'D'
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        string s;
        cin >> s;

        // 初始化：第一个箭头，左脚初始在 L(0)，右脚初始在 R(1)
        int dp[4] = {INF, INF, INF, INF};
        int prev = id(s[0]);
        if (prev != 1) dp[1] = cost[0][prev] + 1;  // 左脚踩，另一只在 R
        if (prev != 0) dp[0] = cost[1][prev] + 1;  // 右脚踩，另一只在 L

        // 转移：依次处理后面的箭头
        for (int i = 1; i < (int)s.size(); i++)
        {
            int y = id(s[i]);
            int ndp[4] = {INF, INF, INF, INF};
            for (int x = 0; x < 4; x++)
            {
                // 方式1：站在 prev 上的脚踩 y，另一只脚留在 x
                if (x != y)
                    ndp[x] = min(ndp[x], dp[x] + cost[prev][y] + 1);
                // 方式2：站在 x 上的脚踩 y，另一只脚变成 prev
                if (y != prev)
                    ndp[prev] = min(ndp[prev], dp[x] + cost[x][y] + 1);
            }
            for (int x = 0; x < 4; x++) dp[x] = ndp[x];
            prev = y;
        }

        cout << min(min(dp[0], dp[1]), min(dp[2], dp[3])) << '\n';
    }
    return 0;
}
