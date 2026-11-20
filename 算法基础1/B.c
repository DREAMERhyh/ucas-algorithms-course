#include <stdio.h>
#include <string.h>

char A[1000], B[1000], R[1000];

void rev(char *s)
{
    int n = strlen(s);
    for (int i = 0; i < n / 2; i++)
    {
        char t = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = t;
    }
}

int cmp(char *a, char *b) // 比较绝对值大小
{
    int la = strlen(a), lb = strlen(b);
    if (la != lb)
        return la > lb ? 1 : -1;
    int c = strcmp(a, b);
    if (c > 0)
        return 1;
    else if (c < 0)
        return -1;
    else
        return 0;
}

void add(char *a, char *b)
{
    int la = strlen(a), lb = strlen(b);
    int carry = 0, k = 0;
    while (la || lb || carry)
    {
        int s = carry;
        if (la)
            s += a[--la] - '0';
        if (lb)
            s += b[--lb] - '0';
        R[k++] = s % 10 + '0';
        carry = s / 10; // s里面存的是数字，R里面存的是字符
    }
    R[k] = '\0';
    rev(R);
}

void sub(char *a, char *b)
{
    int la = strlen(a), lb = strlen(b);
    int borrow = 0, k = 0; // borrow表示下一位需要直接加上的数，所以置为-1
    while (la || lb)
    {
        int s = borrow;
        if (la)
            s += a[--la] - '0';
        if (lb)
            s -= b[--lb] - '0';
        if (s < 0)
        {
            s += 10;
            borrow = -1;
        }
        else
            borrow = 0;
        R[k++] = s + '0';
    }
    R[k] = '\0';
    rev(R);
    int i = 0;
    while (R[i] == '0' && R[i + 1] != '\0') // 去掉前导零
        i++;
    memmove(R, R + i, strlen(R) - i + 1); // 将R[i]到R[n]的内容移动到R[0]开始的位置
}

int main()
{
    scanf("%s %s", A, B);
    int na = 0, nb = 0;    // 判断是否为负数
    char *pa = A, *pb = B; // 指向绝对值部分
    if (*pa == '-')
    {
        na = 1;
        pa++;
    }
    if (*pb == '-')
    {
        nb = 1;
        pb++;
    }
    while (*pa == '0' && *(pa + 1) != '\0') // 去掉前导零
        pa++;
    while (*pb == '0' && *(pb + 1) != '\0') // 去掉前导零
        pb++;
    int nr = 0; // 结果的符号,1表示负数，0表示正数
    if (na == nb)
    {
        add(pa, pb);
        nr = na;
    }
    else
    {
        int cmp_result = cmp(pa, pb);
        if (cmp_result == 0)
        {
            strcpy(R, "0");
            nr = 0;
        }
        else if (cmp_result > 0)
        {
            sub(pa, pb);
            nr = na;
        }
        else
        {
            sub(pb, pa);
            nr = nb;
        }
    }
    if (strcmp(R, "0") == 0)
        printf("0");
    else
    {
        if (nr)
            printf("-");
        printf("%s", R);
    }

    return 0;
}