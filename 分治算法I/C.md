> 📌 来源：分治算法I · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/7?tid=6ad09ac25d581ed23f7c418c)

# 低功率（选做）

选做题不计入课程分数

## 题目描述

你在为机器制造先进芯片。制造芯片本身不难，但供电成了问题，因为现有电池的输出功率各不相同。

考虑如下问题：有 $n$ 台机器，每台机器有两个芯片，每个芯片由 $k$ 块电池供电。奇妙的是，芯片得到多少功率并不重要；机器工作得最好的时候，是两个芯片的输出功率尽可能接近。一个芯片的输出功率，就是给它供电的 $k$ 块电池中最小的那个输出功率。

你现在有一批共 $2nk$ 块电池，要把它们分配给这些芯片。也许无法做到让每台机器的两个芯片功率都相等，但你希望分配后各台机器内的功率差尽可能小。准确地说，你想向客户保证：所有机器中，两个芯片的输出功率之差都不超过 $d$，并且要让 $d$ 尽可能小。为了做到这一点，你需要确定一种最优的电池分配方案。

看样例输入 1：有 $2$ 台机器，每个芯片需要 $3$ 块电池，电池功率为 $1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12$。例如，可以把功率为 $1, 3, 5$ 的电池分给一个芯片，把功率为 $2, 4, 12$ 的电池分给同一台机器的另一个芯片，把 $6, 8, 9$ 分给第三个芯片，把 $7, 10, 11$ 分给第四个芯片。四个芯片的功率分别为 $1, 2, 6, 7$，两台机器内的功率差都是 $1$。注意还有很多其他分配方式也能达到这个结果。

## 输入

输入只有一组测试数据，共两行。第一行包含两个正整数：机器数量 $n$ 和每个芯片所需的电池数 $k$（$2nk \le 10^6$）。第二行包含 $2nk$ 个整数 $p_i$，表示每块电池的输出功率（$1 \le p_i \le 10^9$）。

## 输出

输出最小的 $d$，使得存在一种电池分配方案，让每台机器的两个芯片输出功率之差都不超过 $d$。

## 样例

```input1
2 3
1 2 3 4 5 6 7 8 9 10 11 12
```

```output1
1
```

```input2
2 2
3 1 3 3 3 3 3 3
```

```output2
2
```

## 提示

**来源**：ACM/ICPC World Final 2013

---

# 英文原文

## Low power (optional)

选做题不计入课程分数

## Description

You are building advanced chips for machines. Making the chips is easy, but the power supply turns out to be an issue since the available batteries have varied power outputs.

Consider the problem of $n$ machines, each with two chips, where each chip is powered by $k$ batteries. Surprisingly, it does not matter how much power each chip gets, but a machine works best when its two chips have power outputs as close as possible. The power output of a chip is simply the smallest power output of its $k$ batteries.

You have a stockpile of $2nk$ batteries that you want to assign to the chips. It might not be possible to allocate the batteries so that in every machine both chips have equal power outputs, but you want to allocate them so that the differences are as small as possible. To be precise, you want to tell your customers that in all machines the difference of power outputs of the two chips is at most $d$, and you want to make $d$ as small as possible. To do this you must determine an optimal allocation of the batteries to the machines.

Consider Sample Input 1. There are $2$ machines, each requiring $3$ batteries per chip, and a supply of batteries with power outputs $1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12$. You can, for instance, assign the batteries with power outputs $1, 3, 5$ to one chip, those with power $2, 4, 12$ to the other chip of the same machine, those with power $6, 8, 9$ to the third chip, and those with power $7, 10, 11$ to the fourth. The power outputs of the chips are $1, 2, 6$, and $7$, respectively, and the difference between power outputs is $1$ in both machines. Note that there are many other ways to achieve this result.

## Input

The input consists of a single test case. A test case consists of two lines. The first line contains two positive integers: the number of machines $n$ and the number of batteries per chip $k$ ($2nk \le 10^6$). The second line contains $2nk$ integers $p_i$ specifying the power outputs of the batteries ($1 \le p_i \le 10^9$).

## Output

Display the smallest number $d$ such that you can allocate the batteries so that the difference of power outputs of the two chips in each machine is at most $d$.

## Samples

```input1
2 3
1 2 3 4 5 6 7 8 9 10 11 12
```

```output1
1
```

```input2
2 2
3 1 3 3 3 3 3 3
```

```output2
2
```

## Hint

**Source**: This problem is from ACM/ICPC World Final 2013
