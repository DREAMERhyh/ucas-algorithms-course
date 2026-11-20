> 📌 来源：分治算法II · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/9?tid=6ad9b7b95d581ed23f7cbd54)
> ⏱ 时限 1000ms / 256MiB（传统题）

# 不劳而获（选做）

选做题不计入课程分数

## 题目描述

这道题要解决的是人类自古以来最深刻的挑战之一——如何赚很多钱。

你是小商品市场里的中间商。你的工作是从生产公司买入小商品，再把它们卖给消费公司。每家消费公司都有一个持续的采购需求：每天购买一件商品，直到某个结束日期，并给出它愿意购买商品的价格。另一方面，每家生产公司有一个开始供货的日期，以及它每件商品的售价。

由于公平竞争法，你只能与一家生产公司和一家消费公司签订合同。你将从该生产公司进货，每天一件，从它开始供货的那天起，一直到消费公司指定的日期为止。在其中的每一天，你赚取消费者买价与生产商售价之间的差价。

你的目标是选择一家消费公司和一家生产公司，使你的利润最大。

## 输入

输入第一行包含两个整数 $m$ 和 $n$（$1 \le m, n \le 5 \times 10^5$），分别表示市场中生产公司和消费公司的数量。

接下来 $m$ 行，第 $i$ 行包含两个整数 $p_i$ 和 $d_i$（$1 \le p_i, d_i \le 10^9$），分别表示第 $i$ 家生产公司每件商品的售价（美元），以及它开始供货的日期。

接下来 $n$ 行，第 $j$ 行包含两个整数 $q_j$ 和 $e_j$（$1 \le q_j, e_j \le 10^9$），分别表示第 $j$ 家消费公司愿意购买商品的价格（美元），以及它要求的最后交货日期的下一天。

## 输出

输出你能赚到的最大总金额（美元）。如果不存在能让你获利的签约方式，输出 $0$。

## 样例

```input1
2 2
1 3
2 1
3 5
7 2
```

```output1
5
```

```input2
1 2
10 10
9 11
11 9
```

```output2
0
```

## 提示

**来源**：ACM-ICPC World Finals 2017 D 题

---

# 英文原文

## Money for Nothing (optional)

选做题不计入课程分数

## Description

In this problem you will be solving one of the most profound challenges of humans across the world since the beginning of time - how to make lots of money.

You are a middleman in the widget market. Your job is to buy widgets from widget producer companies and sell them to widget consumer companies. Each widget consumer company has an open request for one widget per day, until some end date, and a price at which it is willing to buy the widgets. On the other hand, each widget producer company has a start date at which it can start delivering widgets and a price at which it will deliver each widget.

Due to fair competition laws, you can sign a contract with only one producer company and only one consumer company. You will buy widgets from the producer company, one per day, starting on the day it can start delivering, and ending on the date specified by the consumer company. On each of those days you earn the difference between the producer's selling price and the consumer's buying price.

Your goal is to choose the consumer company and the producer company that will maximize your profits.

## Input

The first line of input contains two integers $m$ and $n$ ($1 \le m, n \le 5 \times 10^5$) denoting the number of producer and consumer companies in the market, respectively. It is followed by $m$ lines, the $i$-th of which contains two integers $p_i$ and $d_i$ ($1 \le p_i, d_i \le 10^9$), the price (in dollars) at which the $i$-th producer sells one widget and the day on which the first widget will be available from this company. Then follow $n$ lines, the $j$-th of which contains two integers $q_j$ and $e_j$ ($1 \le q_j, e_j \le 10^9$), the price (in dollars) at which the $j$-th consumer is willing to buy widgets and the day immediately after the day on which the last widget has to be delivered to this company.

## Output

Display the maximum total number of dollars you can earn. If there is no way to sign contracts that gives you any profit, display $0$.

## Samples

```input1
2 2
1 3
2 1
3 5
7 2
```

```output1
5
```

```input2
1 2
10 10
9 11
11 9
```

```output2
0
```

## Hint

source: ACM-ICPC world final 2017 D

---

## 本题小结

- **做法**：帕累托支配剪枝（排序冻结一维 + 擂台主一次扫描）→ 反链 → Monge 性质 → 决策单调性分治，O((m+n) log m)
- **最大的坑**：`e ≤ d` 的无效配对会"负负得正"造出假利润；且整行无解会让分治的划分点失真，分治前必须删掉无解的行
- **可复用**：`1LL *` 防溢出；双指针判断两个单调区间是否有交集；剪枝用新容器收集而不是循环 erase
