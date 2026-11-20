# 09 · stack、queue、priority_queue、deque

> **本讲目标**：认识四种"容器适配器（container adaptor）"——栈、队列、优先队列、双端队列；把 C 里手写栈/手写队列彻底换成标准库；讲透 `priority_queue` 的模板写法和"比较器方向相反"这个经典坑。
> **预计学习时间**：1.5~2 小时（含练习）
> **重要性**：★★★★★（竞赛里出场率最高的四种容器，BFS/DFS/表达式求值/贪心天天用）

---

## 9.1 stack：后进先出（LIFO）

**你熟悉的 C**：手写栈是一个数组 + 一个栈顶指针：

```c
int st[100005];
int top = 0;                 // 栈顶指针，指向"下一个空位"

st[top++] = x;               // push
int t = st[--top];           // pop（取栈顶再退一格）
if (top == 0) { /* 空栈 */ } // empty 要手动判断
```

容易出现的问题：`top` 忘了初始化为 0、`top` 和 `st[top]` 到底哪个是栈顶、数组开小了越界、判空写错……而且每个搜索函数里都要把这三行重新抄一遍。

**C++ 写法**：栈被封装成一个类型，所有细节藏起来：

```cpp
#include <stack>      // 万能头已包含

stack<int> st;

st.push(1);           // 压栈
st.push(2);
st.push(3);

cout << st.top() << '\n';   // 3（只看栈顶，不弹出）
st.pop();                   // 弹出栈顶（无返回值！见 9.9）
cout << st.top() << '\n';   // 2
cout << st.size() << '\n';  // 2
cout << st.empty() << '\n'; // 0（false，表示非空）
```

### 五种操作对照表

| 操作 | C 手写 | C++ `stack` |
|---|---|---|
| 压栈 | `st[top++] = x;` | `st.push(x);` |
| 弹出 | `top--;` | `st.pop();` |
| 看栈顶 | `st[top - 1]` | `st.top();` |
| 判空 | `top == 0` | `st.empty();` |
| 大小 | `top` | `st.size();` |

> 底层默认是 `deque`（见 9.7）。但这属于实现细节——你只需要记住：**栈只能从一头进出**。

### C++ 额外给你的两件东西

1. **自动扩容**：数组写死 `st[100005]` 不够就 RE；`stack<int>` 内存不够时自动重新分配，不用你操心。
2. **可以装任意类型**：`stack<string>`、`stack<pair<int,int>>`、`stack<Node>`（你第 03 讲定义的结构体，直接 `sn.push({1, 2});` 就能压）都行——C 的数组栈每种类型都得重写一遍。

---

## 9.2 queue：先进先出（FIFO）

**你熟悉的 C**：手写队列是一个数组 + 队头指针 + 队尾指针：

```c
int q[100005];
int head = 0, tail = 0;     // [head, tail) 区间是队列里的元素

q[tail++] = x;              // 入队
int f = q[head++];          // 出队
int all = tail - head;      // 大小
if (head == tail) { }       // 判空
```

痛点不止"要写好几行"——数组队列**只出不回**，`head` 一直往后走，就算队列里只剩 1 个元素，数组也会被"走完"（这叫"假溢出"），BFS 开数组时你得开得比数据上限大很多，或者写循环队列（`head = (head + 1) % N`），更绕。

**C++ 写法**：

```cpp
#include <queue>      // 万能头已包含

queue<int> q;

q.push(1);              // 入队（尾部）
q.push(2);
q.push(3);

cout << q.front() << '\n';  // 1（队头，最早进来的）
cout << q.back()  << '\n';  // 3（队尾，最晚进来的）
q.pop();                    // 弹出队头（无返回值！）
cout << q.front() << '\n';  // 2
```

### 六种操作对照表

| 操作 | C 手写 | C++ `queue` |
|---|---|---|
| 入队 | `q[tail++] = x;` | `q.push(x);` |
| 出队 | `head++;` | `q.pop();` |
| 看队头 | `q[head]` | `q.front();` |
| 看队尾 | `q[tail - 1]` | `q.back();` |
| 判空 | `head == tail` | `q.empty();` |
| 大小 | `tail - head` | `q.size();` |

> "假溢出"问题由标准库帮你解决：`queue` 底层同样是 `deque`，内存回收后指针不会一直往右跑。**BFS 开队列再也不用算"最大可能长度"了。**

---

## 9.3 priority_queue：每次取最大值的队列

**问题场景**：贪心、"每次取出最大的元素处理"、第 k 大……如果用普通数组，每次找最大都要扫一遍（O(n)）。C 里传统做法是**手写二叉堆**——上浮、下沉、`push`/`pop` 全得自己写，几十行，还要检查边界。

**C++**：一行搞定。

```cpp
priority_queue<int> pq;    // 默认：大根堆（max-heap，每次 top() 是最大值）

pq.push(3);                // ⚠️ 不是 front/back，就是 push
pq.push(1);
pq.push(4);

cout << pq.top() << '\n';  // 4（最大值）
pq.pop();                  // 弹出最大值（弹出的仍然是"堆顶"）
cout << pq.top() << '\n';  // 3
cout << pq.size()  << '\n'; // 2
cout << pq.empty() << '\n'; // 0
```

### 和 stack / queue 的接口对比

| 容器 | 添加 | 删除 | 查看 | 顺序 |
|---|---|---|---|---|
| `stack` | `push` | `pop` | `top` | 后进先出 |
| `queue` | `push` | `pop` | `front` / `back` | 先进先出 |
| `priority_queue` | `push` | `pop` | `top`（**只有它**） | 优先级最高的先出 |

⚠️ `priority_queue` **没有 `front`，也没有 `back`**，只有 `top`。写惯了 `queue` 很容易顺手打 `pq.front()`——编译错误，改回来就行。

> **内部是堆**：`push` / `pop` 都是 O(log n)，`top` 是 O(1)。这是它比"每次扫一遍找最大"（O(n)）快得多的原因。堆的原理（堆这个数据结构本身）属于算法内容，本讲只讲怎么用。

---

## 9.4 【重点】小根堆怎么写：那串又长又怪的模板参数

默认是大根堆（取最大值）。但很多题要**小根堆（min-heap）**（每次取最小值）。标准写法：

```cpp
priority_queue<int, vector<int>, greater<int>> pq;   // 小根堆
pq.push(3);
pq.push(1);
pq.push(4);
cout << pq.top() << '\n';    // 1（最小值）
```

第一次看这行会被吓到：为什么这么长？三个参数分别是什么？逐个解释。

### `priority_queue<类型, 底层容器, 比较器>` 三个参数

`priority_queue` 完整声明是带默认参数的：

```cpp
template <class T, class Container = vector<T>, class Compare = less<T>>
class priority_queue;
```

| 位置 | 参数 | 这里填的 | 含义 |
|---|---|---|---|
| ① | `T` | `int` | 装的元素类型 |
| ② | `Container` | `vector<int>` | 底层用什么容器存（默认就是 `vector`，**照抄**） |
| ③ | `Compare` | `greater<int>` | 用什么规则决定"谁的优先级低"（默认 `less<int>`） |

所以那串长东西翻译成人话是：

```cpp
priority_queue< int ,  vector<int>  ,  greater<int> > pq;
//              ↑         ↑                ↑
//           装 int   用 vector 存     让"小"的优先级高 → 小根堆
```

> 那为什么不能写成 `priority_queue<int, greater<int>>` 只给两个参数？因为模板参数按位置匹配，第二个位置要的是容器，不是比较器——想换比较器就必须把第二个"默认值"先补上。

> **记忆口诀**——大根堆（默认）：`priority_queue<int> pq;`；小根堆：`priority_queue<int, vector<int>, greater<int>> pq;`。

⚠️ 模板结尾连续的两个 `>` 可以直接连着写成 `>>`，**不用**加空格写成 `> >`——那是 C++03 时代的老要求，C++11 起已废除。

⚠️ `greater<int>` 需要 `<functional>` 头文件——万能头已包含；用具体头文件时别漏（见第 12 讲的头文件速查）。

---

## 9.5 【重大坑】priority_queue 的比较器方向和 sort 是反的

前面用 `greater<int>` 得到的是**小根堆**，直觉上会觉得怪：

- `sort(v.begin(), v.end(), greater<int>());` → 得到**从大到小**的降序数组
- `priority_queue<int, vector<int>, greater<int>>` → top() 是**最小值**

同一个 `greater<int>`，在 sort 里表示"大的排前面"，在 pq 里表示"小的优先级高"。**方向相反**。这不是笔误，是设计语义不同，必须讲透。

### 为什么相反：两个模板要的"比较器"含义不同

| | `sort` 的第三个参数 | `priority_queue` 的 `Compare` |
|---|---|---|
| 语义 | `cmp(a, b)` 回答"**a 是否应该排在 b 前面**" | `cmp(a, b)` 回答"**a 是否比 b 的优先级低**" |
| 返回 true 时 | a 排前面（先输出） | a **沉下去**（后输出） |
| 堆顶是 | —— | 对**所有**元素 x 都满足 `cmp(堆顶, x) == false` 的那个元素（没有任何元素的优先级比它高） |

**推导 `greater<int>` 在 pq 里的效果**：`greater<int>()(a, b)` 意思是 `a > b`，即"a 比 b 大"。

- 若 `a > b`，比较器返回 true → a 的优先级**低于** b → a 沉下去
- 最后浮在堆顶的，是没有任何元素比它更小的——**最小的元素**

所以 `greater<int>` → 小根堆，`less<int>`（默认）→ 大根堆。

### 那自定义结构体呢？套路完全固定

**第 03 讲**里给结构体写 `operator<` 是给 `sort` 用的（定义"谁排前面"）。现在要让 `priority_queue<Node>` 正常工作，有两种写法。

**写法一：不写 `operator<`，给 pq 传一个自写结构体比较器**（语义是"谁的优先级低"）：

```cpp
struct Node { int val, ver; };

struct CmpNode {
    bool operator()(const Node &a, const Node &b) const {
        return a.val > b.val;   // "a.val > b.val" 返回 true → a 优先级更低 → 小的浮上来
    }
};
```

```cpp
priority_queue<Node, vector<Node>, CmpNode> pq;   // 小根堆（按 val）
```

**写法二：结构体里定义 `operator<`，直接 `priority_queue<Node> pq;`**（效果与写法一相同）：

```cpp
struct Node {
    int val, ver;
    bool operator<(const Node &o) const {
        return val > o.val;   // ⚠️ 想让"小 val 优先"，这里要写 >，不是 <！
    }
};

priority_queue<Node> pq;
pq.push({5, 1}); pq.push({2, 2}); pq.push({8, 3});
cout << pq.top().val << '\n';   // 2（val 最小）
```

⚠️ 对 `priority_queue` 而言，**`operator<` 的含义是"谁的优先级低，谁就'小于'"**。默认的 `less<T>` 会调用 `operator<`，让"较小的"优先级低、沉下去——于是大的浮上来。你想让小的浮上来，就必须写反：`return val > o.val;`。

**一句话总结（背下来）：**

> **`sort` 的 cmp 返回"a 应排在 b 前"；`priority_queue` 的比较器返回"a 的优先级低于 b"。同一个写法，方向相反。写 pq 比较器时，脑子里问的是"谁沉下去"，不是"谁排前面"。**

---

## 9.6 pair 放进 priority_queue：先比 first，再比 second

`pair`（见第 07 讲）自带字典序比较：**先比 first，first 相同再比 second**。`priority_queue` 的大根堆会直接利用这个规则：

```cpp
priority_queue<pair<int, int>> pq;   // 默认大根堆
pq.push({3, 9}); pq.push({1, 5}); pq.push({3, 1}); pq.push({2, 7});

while (!pq.empty()) {
    cout << pq.top().first << ' ' << pq.top().second << '\n';
    pq.pop();
}
// 出堆顺序：3 9 → 3 1 → 2 7 → 1 5
```

比较规则：`(3,9) > (3,1) > (2,7) > (1,5)`——**先比第一关键字，相同再比第二关键字，都是大的在前**。

常见搭配：优先队列存 `pair<距离, 点编号>`（距离最小先出，小根堆写法见下）；或存 `pair<权值, 编号>`，编号当 Tie-breaker（断平局）。

**小根堆的 pair 写法**（注意比较器写法）：

```cpp
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
// 等价于：先比 first 小的优先，first 相同比 second 小的优先
```

那串模板确实长——**写多了就写成宏/模板别名**（见第 11 讲），现在先照抄。

> ⚠️ 一个矛盾提醒：9.5 说"结构体 `operator<` 想小根堆得写反"，但 `pair` 是标准库类型，它的 `operator<` 语义是固定的字典序。**标准库类型请直接用 `greater<pair<int,int>>` 换方向，不要试图去改它的 `operator<`。**

---

## 9.7 deque：双端队列，一种容器两种用途

`deque`（**d**ouble-**e**nded **que**ue，双端队列，读作 "deck"）最特殊的地方：**两端都能进能出**。

```cpp
deque<int> dq;

dq.push_back(2);      // 尾部入： [2]
dq.push_back(3);      //         [2, 3]
dq.push_front(1);     // 头部入： [1, 2, 3]

cout << dq.front() << '\n';  // 1（头）
cout << dq.back()  << '\n';  // 3（尾）

dq.pop_front();              // 头出： [2, 3]
dq.pop_back();               // 尾出： [2]
cout << dq.size() << '\n';   // 1
```

### 操作一览

| 操作 | 含义 |
|---|---|
| `push_back(x)` / `pop_back()` | 尾部入 / 尾部出 |
| `push_front(x)` / `pop_front()` | 头部入 / 头部出 |
| `front()` / `back()` | 看头 / 看尾 |
| `d[i]` | 随机访问（**这是 deque 独有的优势**，stack/queue 都没有） |
| `empty()` / `size()` | 判空 / 大小 |
| `clear()` | 清空 |

### 关键性质：它既是栈，也是队列

**只用 `push_back` + `pop_back`** → 就是个**栈**；**只用 `push_back` + `pop_front`** → 就是个**队列**；四种进出全用 → 才是真正的**双端队列**。

### 那为什么还要单独的 stack / queue？

| 对比项 | `stack` / `queue` | `deque` |
|---|---|---|
| 语义 | 明确"这是栈/队列" | 没限制，什么都能干 |
| 误用风险 | 只能一头操作，**写不出错的逻辑** | 手滑 `push_front` 就破坏了队列语义 |
| 迭代器（iterator） | **没有**（不能遍历） | 支持，可以遍历 |

**选择建议**：表达"这是栈/队列"就用专用的 `stack` / `queue`，代码意图清楚、不易写错；只有真的**两头都要用**时才上 `deque`（典型场景是"单调队列"这类算法——算法内容不在这里展开）。反过来说：`stack` / `queue` 就是"只暴露一头操作的 `deque`"——**接口暴露多少，恰好就是三者的区别**。

---

## 9.8 选择决策表：什么场景用哪个

| 容器 | 放/取规则 | O(?) 关键操作 | 典型场景（工具层面的描述） |
|---|---|---|---|
| `stack` | 后进先出 | push/pop O(1) | 需要"保存现场、反序回来"：括号匹配、表达式求值、DFS、撤销操作 |
| `queue` | 先进先出 | push/pop O(1) | 需要"按到达顺序依次处理"：BFS、层序遍历、缓存/等待队列模拟 |
| `priority_queue` | 优先级最高的先出 | push/pop O(log n) | 需要"每次动态取最值"：贪心取最大/最小、第 k 大、合并多路有序数据 |
| `deque` | 两头都可进出 | 头尾 O(1) | 需要"两端都操作"或"既要随机访问又要头尾进出"：滑动窗口最值、双端调度 |

> 一句话版：一头进一头出用 `stack`；一头进另一头出用 `queue`；动态取最值用 `priority_queue`；两头都要进出用 `deque`。

⚠️ 这些都是"工具"，怎么用它们搭算法（BFS、单调队列等）是后续刷题的事——但选错工具会让算法根本无从写起，所以先把这张表刻进脑子。

---

## 9.9 常见坑详解（练习前必看）

### 坑 1：`pop()` 没有返回值——必须先看再弹

```cpp
int x = st.pop();              // ❌ 编译错误！pop() 返回 void：它只负责"删"
int x2 = st.top(); st.pop();   // ✅ 先取值，再弹出
```

`pop()` 的职责只是"删"，"读"是 `top()` / `front()` 的职责。记住"**先 top 再 pop**"就够了。

### 坑 2：`stack` / `queue` 没有迭代器，不能遍历

```cpp
for (int x : st) { ... }     // ❌ 编译错误：stack/queue 没有迭代器
```

想看"栈里所有元素"只能一路 `top` + `pop` **弹空**（但会破坏栈）：

```cpp
while (!st.empty()) {
    cout << st.top() << ' ';
    st.pop();                // ⚠️ 这一步之后 st 就空了
}
```

想保留元素，就复制一份再弹空：

```cpp
stack<int> tmp = st;    // 拷贝一份
while (!tmp.empty()) { cout << tmp.top() << ' '; tmp.pop(); }   // 原 st 不受影响
```

`deque` 没有这个限制——它有迭代器，`for (int x : dq)` 和 `dq[i]` 都行。

`priority_queue` 同样没有迭代器：想一次看全部只能不断 `top` + `pop` 弹空，且拷贝后输出的顺序是**堆序**（默认大根堆下从大到小），不是原始插入顺序。

### 坑 3：`priority_queue` 只有 `top`，没有 `front` / `back`

`pq.front();` ❌ 编译错误；`pq.top();` ✅

### 坑 4：`priority_queue` 的 `top()` 是**最大**元素（默认）

如果你要的是最小值却忘了改小根堆写法，程序不会报错——**答案静悄悄地错**。这是最危险的坑（编译错误不可怕，WA 才可怕）。检查方法：压入 `2 5 1`，看第一次 `top()` 是不是 5 而不是 1。

### 坑 5：`empty()` 前访问 `top()` / `front()` 是未定义行为

```cpp
st.top();                  // ❌ 空容器上取 top：UB（可能崩溃、可能读到垃圾值，看运气）
if (!st.empty()) st.top(); // ✅ 先判空
```

`queue`、`priority_queue`、`deque` 全都一样。**取之前先判空**是肌肉记忆。

---

## 9.10 本讲坑位清单

| # | 坑 | 正确做法 |
|---|---|---|
| 1 | `int x = st.pop();` 想拿到弹出值 | 先 `top()`/`front()` 取值，再 `pop()` |
| 2 | `for (int x : st)` 遍历 stack/queue | 它们没有迭代器，复制一份再弹空 / 用 `deque` |
| 3 | `pq.front()` 写惯了 queue | `priority_queue` 只有 `top` |
| 4 | 默认 `priority_queue` 当小根堆用 | 小根堆 = `priority_queue<int, vector<int>, greater<int>>` |
| 5 | 自定义比较器照 `sort` 的方向写 | pq 的比较器语义是"a 优先级低于 b"，方向与 sort 相反 |
| 6 | 结构体想小根堆，`operator<` 写成 `<` | 对 pq 来说要写 `return val > o.val;`（或用 `CmpNode`） |
| 7 | 空容器上调 `top()` / `front()` | 先 `empty()` 判空（空调用是 UB） |
| 8 | 以为 pq 的 `top()` 是最小值 | 默认是大根堆，先确认大小根堆写法对不对 |
| 9 | 模板结尾两个 `>` 按 C++03 习惯写成 `> >` | C++11 起 `>>` 直连即可，不用空格 |
| 10 | 用 `stack`/`queue` 的地方手滑想两头操作 | 只有 `deque` 有 `push_front` / `pop_front` |

---

## 9.11 练习

> 要求手敲 + 编译 + 用样例自测（先自己想样例再测）。做完发我批改。

**练习 1（热身：栈）**
输入 n，再输入 n 个整数，把它们依次压栈，然后**全部弹出**并输出。
样例：输入 `3 / 1 2 3` → 输出 `3 2 1`。
提示：`push` 之后 `while (!st.empty())` 循环 `top` 再 `pop`。

**练习 2（热身：队列）**
输入 n 和 n 个整数，全部入队后依次出队输出；再输出队里的元素个数（应为 0）。
样例：输入 `3 / 1 2 3` → 输出 `1 2 3` 和 `0`。
提示：出队前用 `empty()` 判空；体会和练习 1 输出顺序的差别。

**练习 3（重点：两种堆）**
输入 n 个整数。先建立**大根堆**输出全部出堆顺序；再建立**小根堆**输出全部出堆顺序。
样例：输入 `5 / 3 1 4 1 5` → 大根堆输出 `5 4 3 1 1`，小根堆输出 `1 1 3 4 5`。
提示：两遍循环，一份用默认写法，一份用 `priority_queue<int, vector<int>, greater<int>>`。

**练习 4（结构体 + 自定义比较器）**
定义 `struct Task { int id, pri; };`（pri 越小越紧急）。读入 n 条任务，用 `priority_queue` 让 `pri` **最小**的先出堆；`pri` 相同时 `id` 小的先出。依次输出出堆顺序。
提示：两种写法二选一——写一个结构体比较器（像 9.5 的 `CmpNode`，语义：a 优先级低于 b），或在 `Task` 里写 `operator<`（记得方向要反）。`pri` 相同时用 `if (a.pri != b.pri) ...; return a.id > b.id;` 这种 if 链处理第二关键字。

**练习 5（deque 综合）**
输入 n 个整数依次 `push_back` 进 `deque`。然后不停地：若 `front() <= back()` 则 `pop_front`，否则 `pop_back`，直到只剩 1 个元素，输出它。
样例：输入 `4 / 2 5 1 3` → 依次：front=2 ≤ back=3 弹头 → `5 1 3`；front=5 > back=3 弹尾 → `5 1`；front=5 > back=1 弹尾 → 剩 `5`，输出 `5`。
提示：这个练习专门让你体会"两端都能出"的手感；顺便自己验证一下 `dq.front()` / `dq.back()` / `pop_front()` / `pop_back()` 的区别。
