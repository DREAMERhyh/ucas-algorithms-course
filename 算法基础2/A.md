> 📌 来源：算法基础II · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/8?tid=6ac750bf5d581ed23f7bb9a1)

# MinMaxMinusMin

## Description

给定 $n$ 个非负整数 $s_1, s_2, \dots, s_n$ 和一个整数 $k$。

对 $1 \le i \le n-k+1$，将从数组中删去 $s_i, s_{i+1}, \dots, s_{i+k-1}$ 后剩下的 $n-k$ 个数组成的数组记为 $t(i)$。请你求出

$$\min_{1 \le i \le n-k+1} \left( \max t(i) - \min t(i) \right),$$

即所有 $t(i)$ 中「最大值减去最小值」的最小值。

## Input

输入共两行。

第一行包含两个整数 $n, k$（$2 \le n \le 10^5$，$1 \le k < n$）。

第二行包含 $n$ 个整数 $s_1, s_2, \dots, s_n$，相邻整数之间用空格分隔（$0 \le s_i \le 10^9$）。

## Output

输出一行一个整数，表示所有 $t(i)$ 中最大值与最小值之差的最小值。

## Samples

```input1
5 2
1 2 4 8 16
```

```output1
3
```

## Hint

**样例解析：** 删去 $8, 16$ 后剩余 $1, 2, 4$，最大值与最小值的差为 $4 - 1 = 3$，可以验证这是所有方案中最小的差值。

**数据点配置**

* 测试点 $1 \sim 3$：$n \le 100$；
* 测试点 $4 \sim 6$：$n \le 5 \times 10^4$；
* 测试点 $7 \sim 10$：$n \le 10^5$。
