> 📌 来源：贪心算法I（阶段1） · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/41?tid=6b07c7ac5d581ed23f7e8e08)
> ⏱ 时限 50ms / 256MiB（传统题）

# 最大数

## 题目描述

给定 $n$ 个整数，把它们排成一行拼接起来，使得到的数尽可能大。例如，有三个整数 13、312、343，可以拼成 13312343、13343312 等，能得到的最大数是 34331213。

## 输入格式

输入共两行。第一行一个整数 $n$（$1 \le n \le 1000$）。第二行 $n$ 个整数，每个整数都在 $[1, 1000]$ 范围内。

- 50% 的测试点保证 $n \le 10$；
- 20% 的测试点保证 $10 < n \le 100$；
- 30% 的测试点满足 $100 < n \le 1000$。

## 输出格式

输出一行，表示能得到的最大数。

## 样例

```input1
3
13 312 343
```

```output1
34331213
```

```input2
3
6 65 654
```

```output2
665654
```

---

# 英文原文

## Largest Number

## Description

Suppose we have $n$ integers. We want to combine them in a row so as to obtain a largest number. For example, consider three integers 13, 312, 343. We can combine them to get 13312343, 13343312, etc. The largest number we can obtain is 34331213.

## Input

The input contains two lines. The first line contains one integer $n$ ($1 \leq n \leq 1000$). The second line contains $n$ integers and each integer is in the range [1,1000].

- 50% test cases guarantee that $n \leq 10$;
- 20% test cases guarantee that $10 < n \leq 100$;
- 30% test cases have that $100 < n \leq 1000$.

## Output

The output contains one line which is the largest number we can obtain.

## Samples

```input1
3
13 312 343
```

```output1
34331213
```

```input2
3
6 65 654
```

```output2
665654
```
