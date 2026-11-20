#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

vector<ll> a{2, 3, 5, 7, 11, 13, 17, 19, 23};

typedef unsigned long long u64;

u64 mul_mod(u64 a, u64 b, u64 m);
bool check(ll base, ll n, ll r, ll m);
ll qpow(ll a, ll m, ll n); // 算a^m mod n

int main()
{
    // freopen("in.txt", "r", stdin);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        ll n;
        cin >> n;
        if (n == 2 || n == 3)
        {
            cout << "Yes" << '\n';
            continue;
        }
        if (n > 2 && n % 2 == 0)
        {
            cout << "No" << '\n';
            continue;
        }
        ll r = 0, m = n - 1;
        while (m % 2 == 0)
        {
            m /= 2;
            r++;
        }
        ll flag = 1; // 0是合数，1是质数
        for (auto x : a)
        {
            if (x % n == 0)
            {
                continue;
            }
            if (check(x, n, r, m) == 0)
            {
                flag = 0;
            }
            if (flag == 0)
            {
                cout << "No" << '\n';
                break;
            }
        }
        if (flag == 1)
        {
            cout << "Yes" << '\n';
        }
    }
    return 0;
}

ll qpow(ll base, ll m, ll n)
{
    ll res = 1LL;
    while (m > 0)
    {
        if (m & 1)
        {
            res = mul_mod(res, base, n);
        }
        base = mul_mod(base, base, n);
        m = m >> 1;
    }
    return res;
}

bool check(ll base, ll n, ll r, ll m)
{
    ll x = qpow(base, m, n);
    if (x == 1 || x == n - 1)
        return true;
    for (ll i = 1; i < r; i++)
    {
        x = mul_mod(x, x, n);
        if (x == n - 1)
            return true;
    }
    return false;
}

u64 mul_mod(u64 a, u64 b, u64 m)
{
    return (u64)((__uint128_t)a * b % m);
}