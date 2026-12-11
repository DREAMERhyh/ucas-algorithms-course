> 📌 来源：贪心算法II（阶段1） · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/18?tid=6b10d2915d581ed23f7ee46b)
> ⏱ 时限 1000ms / 256MiB（传统题）

# 无线是新光纤（选做）

选做题不计入课程分数

## 题目描述

一种新型的无带宽限制的无线通信刚刚经过测试，被证明可以替代现有的、基于光纤的通信网络——后者正难以跟上流量的增长。你被委任来决定新通信网络的布局。当前通信网络由一组节点（负责转发消息）和若干光纤链路组成，每条光纤连接两个不同的节点。对于任意一对节点，都至少存在一条沿光纤往返的路径（由于带宽原因，也可能有多条）。

新通信网络将不使用任何光纤。取而代之的是无线链路，每条连接两个节点。这些链路带宽无限但价格昂贵，因此决定尽量少建这种链路以保证连通性：对于每对节点，沿无线链路应当恰好只有一条路径。此外，你发现每个节点在建造时都已按照特定数量的连接规划好了。对于每个节点，如果它将连接的链路数与现在不同，就需要重建，代价高昂。

你的任务是设计新网络，使其在每对节点之间恰好只有一条路径的同时，最小化连接数与原始网络中不同的节点数。图 1 展示了原始网络以及样例输入 1 的一个解。

![](images/img-0001.png)

![](images/img-0002.png)

(a) 原始光纤网络。

(b) 一种可能的方案。有 3 个节点的链路数发生了变化：1、2 和 5。

图 1：样例输入 1 的图示。

## 输入格式

输入第一行包含两个整数 $n$（$2 \le n \le 10^4$）和 $m$（$1 \le m \le 10^5$），表示现有网络的节点数和光纤链路数。节点编号从 $0$ 到 $n-1$。接下来 $m$ 行，每行包含两个不同的整数 $a_i$ 和 $b_i$，表示第 $i$ 条光纤链路连接编号为 $a_i$ 和 $b_i$ 的节点。保证任意一对节点之间至少存在一条路径。任意一对节点之间可能有多条光纤链路。

## 输出格式

输出需要改变连接数的节点数量的最小值。从下一行开始，按照与输入相同的格式输出一个连接方案。也就是说，输出一行包含节点数（与输入相同）和无线链路数，随后各行描述这些链路。如果存在多个方案，任意一个合法的方案都会被接受。

## 样例

```input1
7 11
0 1
0 2
0 5
0 6
1 3
2 4
1 2
1 2
1 5
2 6
5 6
```

```output1
3
7 6
0 1
0 2
0 5
0 6
3 6
4 6
```

```input2
4 3
0 1
2 1
2 3
```

```output2
0
4 3
2 1
1 3
0 2
```

## 提示

**来源**：本题来自 ACM/ICPC World Final 2018。

---

# Wireless is the New Fiber (optional)

选做题不计入课程分数

## Description

A new type of unbounded-bandwidth wireless communication has just been tested and proved to be a suitable replacement for the existing, fiber-based communications network, which is struggling to keep up with traffic growth. You have been charged with deciding the layout of the new communications network. The current communications network consists of a set of nodes (which route messages), and links of fiber, each of which connects two different nodes. For each pair of nodes, there exists at least one way (but possibly more, for bandwidth purposes) to travel along the fiber between the two.

The new communications network will not have any fiber. Instead, it will have wireless links, each connecting two nodes. These links have unbounded bandwidth but are expensive, so it has been decided that as few of these links will be built as possible to provide connectivity; for each pair of nodes there should be exactly one way to travel between them along the wireless links. Moreover, you discovered that the nodes have each been built with a particular number of connections in mind. For each node, if it will be connected to a different number of links than it is today, it will have to be reorganized, and that is costly.

Your task is to design the new network so that it has precisely one path between each pair of nodes while minimizing the number of nodes that do not have the same number of connections as in the original network. Figure 1 shows the original network and a solution for Sample Input 1.

![](images/img-0001.png)

![](images/img-0002.png)

(a) The original fiber network.

(b) One possible solution. The number of links has changed for three nodes: 1, 2 and 5.

Figure 1: Illustration of Sample Input 1.

## Input

The input begins with a line containing two integers $n$ ($2 \le n \le 10^4$) and $m$ ($1 \le m \le 10^5$), denoting the number of nodes and the number of fiber links in the existing network. The nodes are numbered from $0$ to $n - 1$. Each of the next $m$ lines contains two distinct integers $a_i$ and $b_i$, denoting the fact that the $i$-th fiber link connects nodes numbered $a_i$ and $b_i$. It is guaranteed that for each pair of nodes there exists at least one path connecting the two. Any pair of nodes may have more than one fiber link connecting them.

## Output

Display the smallest number of nodes for which the number of connected links needs to change. Starting on the next line, display a system of connections in the same format as the input. That is, display a line containing the number of nodes (this will be the same as in the input) and the number of wireless links, and then on subsequent lines descriptions of the links. If more than one layout is possible, any valid layout will be accepted.

## Samples

```input1
7 11
0 1
0 2
0 5
0 6
1 3
2 4
1 2
1 2
1 5
2 6
5 6
```

```output1
3
7 6
0 1
0 2
0 5
0 6
3 6
4 6
```

```input2
4 3
0 1
2 1
2 3
```

```output2
0
4 3
2 1
1 3
0 2
```

## Hint

**Source**: This problem is from ACM/ICPC World Final 2018.
