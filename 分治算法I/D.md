> 📌 来源：分治算法I · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/34?tid=6ad09ac25d581ed23f7c418c)

# 部分免费套餐

## 题目描述

比特兰（Byteland）新开了一家餐厅。为了吸引更多顾客，这里的套餐部分免费。具体来说，店里有 $n$ 种菜在售，编号为 $1, 2, \dots, n$。每种菜最多只能点一次。第 $i$ 种菜的基础价格为 $a_i$ 美元，活动价格为 $b_i$ 美元。假设你点了 $k$ 道菜 $p_1, p_2, \dots, p_k$（$1 \le p_i \le n$，$p_i < p_{i+1}$），你需要支付的总金额为

$$
\sum_{i=1}^{k} a_{p_i} + \max_{i=1}^{k} b_{p_i}.
$$

你是这家餐厅的顾客，决定恰好点 $k$ 道菜。你需要支付的最小金额是多少？

## 输入

第一行包含一个整数 $n$（$1 \le n \le 200000$），表示菜的种类数。

接下来 $n$ 行，每行包含两个整数 $a_i$ 和 $b_i$（$1 \le a_i, b_i \le 10^9$），分别表示第 $i$ 种菜的基础价格和活动价格。

## 输出

输出 $n$ 行，第 $k$ 行（$1 \le k \le n$）包含一个整数，表示恰好点 $k$ 道菜时需要支付的最小金额。

## 样例

```input1
3
2 5
4 3
3 7
```

```output1
7
11
16
```

## 提示

**样例解释**

- $k = 1$：$a_i + b_i$ 的最小值为 $7$，由第 $1$ 道菜或第 $2$ 道菜取得。
- $k = 2$：点第 $1$ 道和第 $2$ 道菜，总金额为 $2 + 4 + \max(5, 3) = 11$。
- $k = 3$：点全部三道菜，总金额为 $2 + 4 + 3 + \max(5, 3, 7) = 16$。

**子任务配置**

|子任务|$n$|$a_i, b_i$|得分|
|:---:|:---:|:---:|:---:|
|1|$\le 20$|$\le 10^9$|20|
|2|$\le 3000$|$\le 10^9$|30|
|3|$\le 2 \times 10^5$|$\le 10^9$|50|

**来源**：2023 CCPC 网络赛 L 题

---

# 英文原文

## Partially Free Meal

## Description

A new restaurant is opened in Byteland. To attract more customers, the meal is partially free. Specifically, there are $n$ types of dishes on sale, labeled by $1, 2, \dots, n$. Each dish can not be ordered more than once. For the $i$-th dish, its basic price is $a_i$ dollars, and its event price is $b_i$ dollars. Assume you have ordered $k$ dishes $p_1, p_2, \dots, p_k$ ($1 \le p_i \le n$, $p_i < p_{i+1}$), the total amount of dollars that you need to pay for is

$$
\sum_{i=1}^{k} a_{p_i} + \max_{i=1}^{k} b_{p_i}.
$$

You are a customer at this restaurant, you decide to order exactly $k$ dishes, what's the minimum possible amount of dollars that you need to pay for?

## Input

The first line of the input contains a single integer $n$ ($1 \le n \le 200000$), denoting the number of dishes.

Each of the following $n$ lines contains two integers $a_i$ and $b_i$ ($1 \le a_i, b_i \le 10^9$), denoting the basic price and the event price of each dish.

## Output

Print $n$ lines, the $k$-th ($1 \le k \le n$) of which containing an integer, denoting the minimum possible amount of dollars that you need to pay for when you order exactly $k$ dishes.

## Samples

```input1
3
2 5
4 3
3 7
```

```output1
7
11
16
```

## Hint

**Sample explanation**

* $k = 1$: the minimum of $a_i + b_i$ is $7$, achieved by dish $1$ and by dish $2$.
* $k = 2$: order dish $1$ and dish $2$, then the total amount is $2 + 4 + \max(5, 3) = 11$.
* $k = 3$: order all three dishes, then the total amount is $2 + 4 + 3 + \max(5, 3, 7) = 16$.

**Subtask configuration**

|Subtask|$n$|$a_i, b_i$|Score|
|:---:|:---:|:---:|:---:|
|1|$\le 20$|$\le 10^9$|20|
|2|$\le 3000$|$\le 10^9$|30|
|3|$\le 2 \times 10^5$|$\le 10^9$|50|

**Source**: 2023 CCPC Online Contest Problem L.
