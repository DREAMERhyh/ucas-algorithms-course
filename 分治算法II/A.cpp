#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> dist;

int moved(int mind, int k);

int main()
{
   // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int L, N, M;
    cin >> L >> N >> M;
    int n1 = N;
    dist.push_back(0);
    while (n1--)
    {
        int Di;
        cin >> Di;
        dist.push_back(Di);
    }
    dist.push_back(L);
    sort(dist.begin() + 1, dist.end() - 1);
    int lo = 0, hi = L + 1; //lo表示一定可行，hi表示一定不可行
    while (hi - lo > 1)
    {
        int mid = (lo + hi) / 2;
        if (moved(mid, N) <= M)
        {
            lo = mid;
        }
        else
        {
            hi = mid;
        }
    }
    cout << lo;
    return 0;
}

int moved(int mind, int k) // mind是预设的最小阈值，k是石头个数
{
    int last = 0, movedcnt = 0;
    for (int i = 1; i <= k; i++)
    {
        if ((dist[i] - dist[last]) < mind)
        {
            movedcnt++;
        }
        else
        {
            last = i;
        }
    }
    if ((dist[k + 1] - dist[last]) < mind)
    {
        movedcnt++;
    }
    return movedcnt;
}
