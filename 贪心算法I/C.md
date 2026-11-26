> 📌 来源：贪心算法I（阶段1） · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/17?tid=6b07c7ac5d581ed23f7e8e08)
> ⏱ 时限 1000ms / 256MiB（传统题）

# 交换空间（选做）

选做题不计入课程分数

## 题目描述

你管理着一个大型计算机集群，其中的硬盘使用各种不同的文件系统类型来存储数据。你最近决定把所有文件系统统一成同一种类型。这相当有挑战：所有硬盘目前都在使用中，都装满了重要数据并已达到容量上限，而且你承受不起丢失任何数据。此外，把一块硬盘重新格式化为新文件系统，可能会显著改变该硬盘的容量。为了让重格式化成为可能，你必须额外买一块硬盘。显然，你想省钱，所以要最小化这块额外存储的大小。

你可以任意顺序重格式化硬盘。在重格式化一块硬盘之前，必须先把该盘上的所有数据搬到一块或多块其他盘上，必要时可以把数据拆分。一块硬盘重格式化完成后，你可以立即开始用它存储其他盘上的数据。数据不一定要放回它原来所在的硬盘——事实上，如果某些盘在新文件系统下容量变小了，这可能根本做不到。也允许部分数据最终放在那块额外硬盘上。

举个例子，假设你有四块硬盘 A、B、C、D，容量分别为 6、1、3、3 GB。在新文件系统下，容量分别变为 6、7、5、5 GB。如果你只买 1 GB 的额外空间，可以把 B 盘的数据搬到那里，然后重格式化 B 盘。现在 B 盘有 7 GB 空闲空间，于是你可以把 A 盘的 6 GB 数据搬过去，再重格式化 A 盘。最后，你把 C、D 两盘共 6 GB 的数据搬到 A 盘，然后重格式化 C、D 两盘。

## 输入格式

第一行一个整数 $n$（$1 \le n \le 10^6$），表示集群中硬盘的数量。接下来 $n$ 行，每行两个整数 $a$ 和 $b$，描述一块硬盘：$a$ 是旧文件系统下的容量，$b$ 是新文件系统下的容量。

所有容量以 GB 为单位，满足 $1 \le a, b \le 10^9$。（1000 PB 应该够所有人用了吧？）

## 输出格式

输出你需要购买的额外容量的总 GB 数（整数）。

## 样例

```input1
4
6 6
1 7
3 5
3 5
```

```output1
1
```

```input2
4
2 2
3 3
5 1
5 10
```

```output2
5
```

## 提示

**来源**：ACM/ICPC World Final 2016

---

# 英文原文

## Swap Space (optional)

选做题不计入课程分数

## Description

You administer a large cluster of computers with hard drives that use various file system types to store data. You recently decided to unify the file systems to the same type. That is quite a challenge since all the drives are currently in use, all of them are filled with important data to the limits of their capacities, and you cannot afford to lose any of the data. Moreover, reformatting a drive to use a new file system may significantly change the drive's capacity. To make the reformat possible, you will have to buy an extra hard drive. Obviously, you want to save money by minimizing the size of such extra storage.

You can reformat the drives in any order. Prior to reformatting a drive, you must move all data from that drive to one or more other drives, splitting the data if necessary. After a drive is reformatted, you can immediately start using it to store data from other drives. It is not necessary to put all the data on the same drives they originally started on – in fact, this might even be impossible if some of the drives have smaller capacity with the new file system. It is also allowed for some data to end up on the extra drive.

As an example, suppose you have four drives A, B, C, and D with drive capacities 6, 1, 3, and 3 GB. Under the new file system, the capacities become 6, 7, 5, and 5 GB, respectively. If you buy only 1 GB of extra space, you can move the data from drive B there and then reformat drive B. Now you have 7 GB free on drive B, so you can move the 6 GB from drive A there and reformat drive A. Finally, you move the six total gigabytes from drives C and D to drive A, and reformat C and D.

## Input

The input begins with a line containing one integer $n$ ($1 \le n \le 10^6$), which is the number of drives in your cluster. Following this are $n$ lines, each describing a drive as two integers $a$ and $b$, where $a$ is the capacity with the old file system and $b$ is the capacity with the new file system.

All capacities are given in gigabytes and satisfy $1 \le a, b \le 10^9$. (One thousand petabytes should be enough for everyone, right?)

## Output

Display the total extra capacity in gigabytes you must buy to reformat the drives.

## Samples

```input1
4
6 6
1 7
3 5
3 5
```

```output1
1
```

```input2
4
2 2
3 3
5 1
5 10
```

```output2
5
```

## Hint

**Source**: This problem is from ACM/ICPC World Final 2016.
