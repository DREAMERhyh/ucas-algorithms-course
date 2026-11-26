#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool cmp(const string &a, const string &b);

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<string> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    sort(v.begin(), v.end(), cmp);
    for(auto x : v)
    {
        cout << x;
    }
    return 0;
}

bool cmp(const string &a, const string &b)
{
    return a + b > b + a;
}