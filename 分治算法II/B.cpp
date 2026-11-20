#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 2e5 + 5;

vector<int> a;
vector<int> tree(4 * MAXN);

void build(int p, int l, int r);
void update(int p, int l, int r, int idx, int val);
int query(int p, int l, int r, int ql, int qr);

int main()
{
    // freopen("in.txt", "r", stdin);

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    int n1 = n;
    while (n1--)
    {
        int ai;
        cin >> ai;
        a.push_back(ai);
    }
    build(1, 0, n - 1);
    int q;
    cin >> q;
    int q1 = q;
    while (q1--)
    {
        int op, op1, op2;
        cin >> op >> op1 >> op2;
        if (op == 0)
        {
            update(1, 0, n - 1, op1, op2);
        }
        else
        {
            cout << query(1, 0, n - 1, op1, op2) << '\n';
        }
    }
    return 0;
}

void build(int p, int l, int r)
{
    if (l == r)
    {
        tree[p] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(2 * p, l, mid);
    build(2 * p + 1, mid + 1, r);
    tree[p] = tree[2 * p] + tree[2 * p + 1];
    return;
}

void update(int p, int l, int r, int idx, int val)
{
    if (l == r)
    {
        tree[p] += val;
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid)
    {
        update(2 * p, l, mid, idx, val);
    }
    else
    {
        update(2 * p + 1, mid + 1, r, idx, val);
    }
    tree[p] = tree[2 * p] + tree[2 * p + 1];
}

int query(int p, int l, int r, int ql, int qr)
{
    if (ql <= l && r <= qr)
    {
        return tree[p];
    }
    if (r < ql || qr < l)
    {
        return 0;
    }
    int mid = (l + r) / 2;
    return query(2 * p, l, mid, ql, qr) + query(2 * p + 1, mid + 1, r, ql, qr);
}