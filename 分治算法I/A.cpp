#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

vector<ll> a;

ll solve(ll l, ll r);
ll mergelr(ll l, ll mid, ll r);

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n;
    cin >> n;
    ll n1 = n;
    while (n1--)
    {
        ll ai;
        cin >> ai;
        a.push_back(ai);
    }
    cout << solve(0, n - 1);
    return 0;
}

ll solve(ll l, ll r)
{
    if (l == r)
    {
        return 0;
    }
    ll mid = (l + r) / 2;
    ll ans = 0;
    ans += solve(l, mid);
    ans += solve(mid + 1, r);
    ans += mergelr(l, mid, r);
    return ans;
}

ll mergelr(ll l, ll mid, ll r)
{
    vector<ll> amerge;
    auto
        it01 = a.begin() + l,
        it02 = a.begin() + mid + 1,
        it1 = a.begin() + l,
        it2 = a.begin() + mid + 1;
    ll partnum = 0;
    while (it02 != a.begin() + r + 1)
    {
        while ((!(*it01 > *it02 * 3)) && (it01 != a.begin() + mid + 1))
        {
            it01++;
        }
        partnum += distance(it01, a.begin() + mid + 1);
        it02++;
    }
    while ((it1 != a.begin() + mid + 1) && (it2 != a.begin() + r + 1))
    {
        if (*it1 <= *it2)
        {
            amerge.push_back(*it1);
            it1++;
        }
        else
        {
            amerge.push_back(*it2);
            it2++;
        }
    }
    while (it1 != a.begin() + mid + 1)
    {
        amerge.push_back(*it1);
        it1++;
    }
    while (it2 != a.begin() + r + 1)
    {
        amerge.push_back(*it2);
        it2++;
    }
    for (ll i = l; i <= r; i++)
    {
        a[i] = amerge[i - l];
    }
    return partnum;
}