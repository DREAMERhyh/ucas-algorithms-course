#include <cstdio>

int n;
int p[16];
bool col[16];
bool d1[32];
bool d2[32];
int total;

void dfs(int r) {
    if (r == n) {
        for (int i = 0; i < n; ++i) {
            printf("%d ", p[i]);
        }
        printf("\n");
        ++total;
        return;
    }
    for (int c = 1; c <= n; ++c) {
        if (col[c] || d1[r + c] || d2[r - c + n]) continue;
        col[c] = d1[r + c] = d2[r - c + n] = true;
        p[r] = c;
        dfs(r + 1);
        col[c] = d1[r + c] = d2[r - c + n] = false;
    }
}

int main() {
    scanf("%d", &n);
    total = 0;
    dfs(0);
    printf("%d\n", total);
    return 0;
}
