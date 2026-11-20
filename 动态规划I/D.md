> 📌 来源：动态规划I（阶段1） · [在线题目](http://210.76.211.83/d/Algorithm_2026/p/11?tid=6ae30e9c5d581ed23f7d353f)
> ⏱ 时限 1000ms / 256MiB（传统题）

# Posterize（选做）

选做题不计入课程分数

## 题目描述

数字图像中的像素可以用三个 $0$ 到 $255$ 之间的整数表示，分别对应红、绿、蓝三种颜色的强度。为了压缩图像或制造艺术效果，许多图像编辑工具都提供 "posterize"（色调分离）操作，其工作方式如下。每个颜色通道单独处理；本题只关注红色通道。色调分离后的图像只允许红色通道取 $0$ 到 $255$ 中的至多 $k$ 个整数。每个像素原来的红色强度会被替换为这些允许的整数中最接近它的那个。图像编辑工具会选择一组 $k$ 个整数，使原图像所有像素上引入的平方误差之和最小。设原图像有 $n$ 个像素，红色值分别为 $r_1, \dots, r_n$，允许的 $k$ 个整数为 $v_1, \dots, v_k$，则平方误差之和定义为

$$
\sum_{i = 1}^{n} \min _{1\le j\le k} (r_i - v_j)^2
$$

你的任务是：给定参数 $k$ 以及图像像素红色强度的描述，求出可达到的最小平方误差之和。

## 输入格式

输入第一行包含两个整数 $d$（$1 \le d \le 256$）和 $k$（$1 \le k \le d$），其中 $d$ 表示原图像中出现的不同红色值的个数，$k$ 表示色调分离后允许的不同红色值的个数。

接下来 $d$ 行描述原图像中各种红色值对应的像素数量。每行包含两个整数 $r$（$0 \le r \le 255$）和 $p$（$1 \le p \le 2^{26}$），其中 $r$ 是红色强度值，$p$ 是红色强度为 $r$ 的像素数。这 $d$ 行按红色值递增的顺序给出。

## 输出格式

输出在最优选取的 $k$ 个允许整数下，平方误差之和的最小值。

## 样例

```input1
2 1
50 20000
150 10000
```

```output1
66670000
```

```input2
2 2
50 20000
150 10000
```

```output2
0
```

```input3
4 2
0 30000
25 30000
50 30000
255 30000
```

```output3
37500000
```

## 提示

来源：ACM/ICPC World Final 2017

---

# 英文原文

## Posterize (optional)

选做题不计入课程分数

## Description

Pixels in a digital picture can be represented with three integers in the range $0$ to $255$ that indicate the intensity of the red, green, and blue colors. To compress an image or to create an artistic effect, many photo-editing tools include a "posterize" operation which works as follows. Each color channel is examined separately; this problem focuses only on the red channel. Rather than allow all integers from $0$ to $255$ for the red channel, a posterized image allows at most $k$ integers from this range. Each pixel's original red intensity is replaced with the nearest of the allowed integers. The photo-editing tool selects a set of $k$ integers that minimizes the sum of the squared errors introduced across all pixels in the original image. If there are $n$ pixels that have original red values $r_1, \dots, r_n$, and $k$ allowed integers $v_1, \dots, v_k$, the sum of squared errors is defined as

$$
\sum_{i = 1}^{n} \min _{1\le j\le k} (r_i - v_j)^2
$$

Your task is to compute the minimum achievable sum of squared errors, given parameter $k$ and a description of the red intensities of an image's pixels.

## Input

The first line of the input contains two integers $d$ ($1 \le d \le 256$), the number of distinct red values that occur in the original image, and $k$ ($1 \le k \le d$), the number of distinct red values allowed in the posterized image. The remaining $d$ lines indicate the number of pixels of the image having various red values. Each such line contains two integers $r$ ($0 \le r \le 255$) and $p$ ($1 \le p \le 2^{26}$), where $r$ is a red intensity value and $p$ is the number of pixels having red intensity $r$. Those $d$ lines are given in increasing order of red value.

## Output

Display the sum of the squared errors for an optimally chosen set of $k$ allowed integer values.

## Samples

```input1
2 1
50 20000
150 10000
```

```output1
66670000
```

```input2
2 2
50 20000
150 10000
```

```output2
0
```

```input3
4 2
0 30000
25 30000
50 30000
255 30000
```

```output3
37500000
```

## Hint

Source: ACM/ICPC World Final 2017
