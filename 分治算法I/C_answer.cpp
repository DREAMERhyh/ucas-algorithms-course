// C 题参考实现（提交版：无 freopen）
// 二分答案 d + 贪心判定：
// 排序后，2n 个芯片的"功率"（组内最小电池）要满足：
//   对任意阈值 x，功率 >= x 的芯片数 * k <= 电池中 >= x 的个数（每个这样的芯片要 k 个 >= x 的电池）
//   即从右往左扫时，已扫过 T 个电池最多能产生 T/k 个功率
// check(d)：从右往左，相邻两个电池差 <= d 且"名额"够就配成一台机器的两个芯片
#include <cstdio>
#include <algorithm>

using namespace std;
typedef long long ll;

const int MAXM = 1000005;
ll p[MAXM];
int n, k, m, need;   // need = 2n 个芯片

bool check(ll d)
{
    int cnt = 0;     // 已选出的芯片功率个数
    int pos = m - 1;
    while (pos >= 1 && cnt < need)
    {
        int Ta = m - pos;        // 扫过的电池数（含 pos）
        int Tb = Ta + 1;         // 含 pos-1
        if (Ta / k >= cnt + 1 && Tb / k >= cnt + 2 && p[pos] - p[pos - 1] <= d)
        {
            cnt += 2;            // 这一对当一台机器的两个芯片功率
            pos -= 2;
        }
        else
            pos--;               // p[pos] 当陪衬电池
    }
    return cnt == need;
}

int main()
{
    scanf("%d %d", &n, &k);
    m = 2 * n * k;
    need = 2 * n;
    for (int i = 0; i < m; i++)
        scanf("%lld", &p[i]);
    sort(p, p + m);

    ll lo = 0, hi = p[m - 1] - p[0];
    while (lo < hi)
    {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid))
            hi = mid;
        else
            lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
