# 07 · pair、sort 与自定义排序

> **本讲目标**：吃透 pair；把 sort 的全部玩法（默认升序 / greater / cmp 函数 / operator< / lambda）一次打通；把竞赛头号大坑"严格弱序"讲透；能独立完成多关键字排序。
> **预计学习时间**：2 小时（含练习）
> **重要性**：★★★★★（sort 是竞赛出场率最高的库函数；本讲的坑是新手 RE 的头号原因）

---

## 7.1 pair：把两个值打包带走

### C 的痛点

用 C 表示"一对数据"（坐标、边的端点、区间），只剩两条路，都不优雅：

```c
/* 方案一：为两个 int 写个结构体——声明重，还要手写比较函数 */
typedef struct { int x, y; } P;

/* 方案二：两个平行数组——一起排序要"拉链式"同步移动，特别容易错 */
int ax[1000], ay[1000];
```

C++ 的答案是现成的：**`pair<T1, T2>`**（类模板 class template，尖括号里填两个类型）。两个成员固定叫 `first` 和 `second`。

```cpp
pair<int, int> p;                            // 声明；用 p.first / p.second 访问
pair<int, int> a = {1, 2};                   // 花括号初始化
pair<int, int> b(3, 4);                      // 括号初始化
auto c = make_pair(5, 6);                    // make_pair：类型自动推导（auto 见第 04 讲）
a.first = 10;                                // 成员像普通变量一样读写
cout << a.first + a.second << '\n';          // 12
```

竞赛常见搭配：`vector<pair<int, int>> edges;`（存"边"，见第 06 讲）。

### 两个 pair 可以直接比大小——规则已内置

```cpp
pair<int, int> u = {1, 5}, v = {1, 2};
cout << (u < v) << '\n';     // 0：先比 first（1 和 1 打平），再比 second（5 > 2）

pair<int, int> w = {0, 9};
cout << (w < u) << '\n';     // 1：first 已分胜负（0 < 1），second 根本不看
```

规则：**先比 first，谁小谁靠前；first 打平再比 second**——这叫字典序（lexicographical order）。`==`、`!=`、`>`、`<=` 也都定义好了。

对 C 程序员的意义：**pair 天生就能排序，一行比较函数都不用写**——标准库已经替它写好了你在第 03 讲亲手写过的那种"先比 x 再比 y"的 `operator<`：

```cpp
pair<int, int> a[3] = {{3, 1}, {1, 5}, {1, 2}};
sort(a, a + 3);              // sort 的用法见 7.2
// 排完后：{1,2} {1,5} {3,1}
```

> 补充：pair 也能套 pair（`pair<int, pair<int, int>>`）当"三元组"用，但访问要写 `t.second.first`，很绕——字段有意义时直接用 struct 更清晰。

### 拆 pair：结构化绑定（C++17，见第 04 讲）

```cpp
pair<int, int> p = {1, 2};
auto [x, y] = p;             // 一行拆开：x = 1, y = 2
cout << x + y << '\n';       // 3
```

> ⚠️ 本机环境提醒：结构化绑定要求编译器开到 C++17；而本机 MinGW GCC 8.1 有个已知 bug——开 C++17 后用 `-std=c++17`（或 `gnu++17`）编译**万能头**就会因 `<filesystem>` 报错（与你的代码无关，第 04 讲 4.1 有完整说明）。本机暂时就写 `p.first / p.second`（完全等价）并保持默认标准编译，或升级 MinGW；评测平台（CF / 洛谷）是新版 GCC，不受影响。

---

## 7.2 sort 基础：一行排好一切

### 对照 C：qsort

C 里排个序要背一坨：

```c
int cmp(const void *p, const void *q) {
    int a = *(const int *)p, b = *(const int *)q;
    return a - b;              /* 经典写法，但 a - b 可能溢出 */
}
qsort(a, n, sizeof(int), cmp);
```

C++ 里同样的事情：

```cpp
sort(a, a + n);
```

| 项目 | C：qsort | C++：sort |
|---|---|---|
| 比较函数返回值 | `int`（负 / 0 / 正） | **`bool`**（true 表示 a 该排前面） |
| 比较函数参数 | `const void*`，每次要强转 | `const T&`，拿来就用 |
| 常见错误 | `return *(int*)a - *(int*)b;`（大数相减溢出，UB） | `return a < b;`（无溢出问题） |
| 区间怎么给 | `qsort(a, n, sizeof(T), cmp)` 给元素个数 | `sort(a, a + n)` 给两个"位置" |
| 稳定性 | 不稳定 | 不稳定（要稳定用 stable_sort，见 7.9） |
| 性能 | 函数指针调用无法内联，慢 | 比较方式编译期确定，可内联，快 |

⚠️ 很多人从 qsort 照搬 `return a - b;` 到 C++ 比较函数——编译能过（`int` 悄悄转成 `bool`），但逻辑全错、还可能溢出。**返回 bool、写 `a < b`**，这是 C++ 的规矩。

### 三种调用方式与"左闭右开"

```cpp
int a[5] = {3, 1, 4, 1, 5};
sort(a, a + 5);              // ① C 数组：给首尾两个"位置"

vector<int> v = {3, 1, 4, 1, 5};
sort(v.begin(), v.end());    // ② vector：给首尾迭代器（iterator）

int b[6] = {9, 3, 1, 4, 1, 5};
sort(b + 1, b + 4);          // ③ 只排下标 1、2、3 这三个
```

迭代器（iterator）：可以理解成"广义指针"，指向容器里的位置。`v.begin()` 指第一个元素，`v.end()` 指最后一个元素的**再后面一位**（第 06 讲细讲）。

⚠️ `sort(x, y)` 排的是 **[x, y) —— 含 x 不含 y**（左闭右开）：排整段写 `sort(a, a + n)`；1 下标数组排 `a[1]` ~ `a[n]` 写 `sort(a + 1, a + n + 1)`——竞赛常写，别漏 `+1`。

### 📌 关键理解：`sort` 是"原地排序"——**直接修改原数据**

`sort` 没有返回值（返回 `void`），它**就地把你传进去的数组/容器重新排列**。你传的是"位置"（指针或迭代器），`sort` 通过这些位置直接访问并交换**原始元素**——所以排完后，原来的 `a` / `v` 里的值**就变了**：

```cpp
vector<int> v = {3, 1, 4};
sort(v.begin(), v.end());
// 此刻 v 本身就是 {1, 3, 4}——不是生成了一个新数组
```

**和 Python 对比**（如果你有 Python 经验）：C++ 的 `sort` 相当于 Python 的 `v.sort()`（原地），**不是** `sorted(v)`（返回新列表）——C++ 标准库里没有"返回排好序副本"的版本。

**想保留原始顺序？先自己复制一份**：

```cpp
vector<int> v2 = v;             // 先复制
sort(v2.begin(), v2.end());     // 排的是副本，v 原封不动
```

⚠️ **竞赛实战提醒（高频坑）**：排序会**破坏原始输入顺序**。如果题目要求"排序后还得知道某元素原来是第几个"，必须在**排序前**把原始下标一起存下来：

```cpp
vector<pair<int, int>> p;       // {值, 原始下标}
for (int i = 0; i < n; i++) p.push_back({a[i], i});
sort(p.begin(), p.end());       // 排完后 p[i].second 就是原始位置
```

### 元素必须"可比较"；复杂度 O(n log n)

默认 sort 按 `<` 升序。能用默认排序的元素必须自带 `<`：int / double / char、`string`（第 05 讲）、pair 都有；自定义 struct 要么写好 `operator<`（第 03 讲），要么传自己的比较方式（7.4 起）。

> 常配合使用：排完序即可接 `unique` 去重、`lower_bound` 二分——它们都要求区间有序（第 12 讲）。复杂度 **O(n log n)**（标准保证最坏；内部为混合排序 introsort，了解即可），1e5 ~ 1e6 个元素随便排。

---

## 7.3 降序排序：greater<int>()

```cpp
sort(a, a + n, greater<int>());            // 从大到小
sort(v.begin(), v.end(), greater<int>());  // vector 同理
sort(v.rbegin(), v.rend());                // 等价技巧：反向区间，"升序"即原来的降序
```

- `greater<int>` 是标准库现成的比较器，来自 `<functional>`（概念见第 04 讲）：`greater<int>()` 表示"a > b 才算 a 靠前"。
- ⚠️ **括号是语法的一部分**：最后的 `()` 不能省——sort 要的是"比较器的对象"，只写 `greater<int>` 是类型名，编译不过。换 `long long` 写 `greater<long long>()`；`less<int>()` 是默认升序（写了等于没写）。
- 对照 C：qsort 降序要再写一个 `return b - a;` 的比较函数（同样有溢出隐患）；C++ 只要一个现成的名字。

---

## 7.4 自定义排序方式一：cmp 函数（最常用）

默认 `<` 不够用（比如按成绩降序），就把"比较规则"当第三个参数传进去——写成一个返回 `bool` 的函数（最简版 `bool cmp(int a, int b) { return a > b; }` 就等价于 `greater<int>()`）。结构体版本对比上面 qsort 的 void* 强转，舒服在哪一目了然：

```cpp
struct Point { int x, y; };

// 规则：先按 x 升序；x 相同时按 y 升序
bool cmp(const Point &a, const Point &b) {
    if (a.x != b.x) return a.x < b.x;
    return a.y < b.y;
}

sort(v.begin(), v.end(), cmp);
```

`bool cmp(const T &a, const T &b)` 逐项拆解：

| 部分 | 含义 |
|---|---|
| `bool` 返回值 | "a 是否应排在 b 前面"：true → a 在前；false → a 在后**或两者等价** |
| `const T &a, const T &b` | 两个待比较元素；引用传参，避免拷贝大对象 |
| 函数体 | 只读不改，按你的规则分胜负 |
| 函数名 | `cmp` 只是惯例（compare 缩写），叫 `byScore` 也行 |

⚠️ 参数**一律写 `const T &`**：传值会整块拷贝（大 struct 白花钱），不加 `const` 容易误改元素。

---

## 7.5 自定义排序方式二：结构体 operator<（呼应第 03 讲）

第 03 讲你已经在结构体里写过 `operator<`，现在把话说明白：**`sort` 不带第三个参数时，用的就是元素的 `operator<`。**

```cpp
struct Point {
    int x, y;
    bool operator<(const Point &o) const {    // 定义"我 小于 对方"的含义
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};

sort(v.begin(), v.end());          // 不带参数：自动用 operator<
sort(v.begin(), v.end(), cmp);     // 带了参数：这一处改用 cmp 的规则
```

（末尾的 `const` 必须写——漏了的后果第 03 讲讲过了。）

### 两种方式怎么选

| 维度 | cmp 函数 | operator< |
|---|---|---|
| 写在哪 | 结构体外面（全局函数） | 结构体里面（成员函数） |
| 比较视角 | "a 和 b 比"（两个平级对象） | "我 和对方 比"（this 与 o） |
| 能定义几种规则 | 想要几种写几种 | 一种（该类型的"默认小于"） |
| 怎么调用 | `sort(v.begin(), v.end(), cmp);` | `sort(v.begin(), v.end());` |
| 附加义务 | 无 | 类型要进 `set` / 当 `map` 的键时**必须有**（第 08 讲） |
| 典型场景 | 一题一种临时规则 | 类型有天然顺序（如按 id、按编号） |

**一句话决策**：规则是"这题专属"的 → cmp（或 lambda）；规则是"这个类型天生就该有"的 → operator<。

---

## 7.6 自定义排序方式三：lambda（呼应第 04 讲）

lambda 是"就地写、就地用"的匿名函数，语法第 04 讲已介绍。它当比较器有两种用法：

**用法 A：规则只在这一处用，懒得起函数名**

```cpp
sort(v.begin(), v.end(), [](const Student &a, const Student &b) {
    return a.score > b.score;
});
```

**用法 B（独门本领）：规则要引用外面的变量——捕获。**比如读入目标值 t，把数组按"离 t 的距离"升序排：

```cpp
int t;
cin >> t;                                    // 运行时才知道的比较标准
sort(a, a + n, [t](int x, int y) {           // [t]：把外面的 t "带进"比较器
    return abs(x - t) < abs(y - t);
});
```

cmp 函数做不到这一点（除非用全局变量，很丑）。**"比较规则依赖运行时数据"就是竞赛里用 lambda 的主要理由。**

### 四种比较器总览

| 方式 | 写法 | 什么时候用 |
|---|---|---|
| `greater<int>()` | 现成的，直接传 | 简单降序 |
| cmp 函数 | `bool cmp(const T &a, const T &b)` | 通用、可复用、多关键字 |
| 结构体 `operator<` | 写在 struct 内部 | 类型的"固有顺序"；配合 set/map |
| lambda | `[](const T &a, const T &b) { ... }` | 一次性规则；要捕获外部变量 |

---

## 7.7 【本讲最重要】严格弱序：cmp 里绝不能写 `<=`

### 结论先行

sort 对比较器有一个硬性数学要求，叫**严格弱序**（strict weak ordering）。人话版两条：

1. **`cmp(a, a)` 必须永远为 false**（"自己不能排在自己前面"）；
2. **大小关系必须能传递**：cmp(a,b) 且 cmp(b,c) ⇒ cmp(a,c)。

由此得到一条铁律：**cmp 里只写 `<` 或 `>`，不写 `<=` 或 `>=`。**

```cpp
// 两行是"二选一"的对比（不是要同时写进程序）：
bool cmp(int a, int b) { return a < b; }     // ✅
bool cmp(int a, int b) { return a <= b; }    // ❌ 相等时返回 true → 破坏第 1 条

// 直观感受（本机实测）：
//   <= 版 cmp(5, 5) 返回 1 ——"5 应该排在 5 前面"？自相矛盾！
//   <  版 cmp(5, 5) 返回 0 ——正常
```

### 后果不是"编译报错"，而是 UB（可能直接段错误）

`sort` 内部为了快，用了"**无保护插入**"：它假定"最小元素在区间开头"充当哨兵，内层循环**不检查数组边界**，直接往前扫——这个假定正是靠"正确的严格弱序"保证的。

写了 `<=` 后，相等元素被判成"互相都该排前面"，哨兵假定失效，循环可能**一路扫出数组开头**，读写非法内存。结果：**段错误（RE）、顺序错乱（WA）、或碰巧看起来正常**——这叫**未定义行为（UB, undefined behavior）**。

**本机实测**（就是你这台机器上的 MinGW GCC 8.1）：

```cpp
vector<int> v(1000000, 1);   // 一百万个相等元素
sort(v.begin(), v.end(), [](int a, int b) { return a <= b; });   // ❌
// 实测：直接 Segmentation fault（开不开 -O2 都一样）
// 换成 a < b：同样数据瞬间跑完
```

⚠️ 最坑的是：**小数据看不出来**。几十个元素时可能安静地给出正确结果，让你以为没问题；一到评测的大数据就可能崩，而样例复现不出——竞赛里最冤枉的丢分方式。

### 自查技巧

写完比较器后：① 人眼扫描——不写 `<=`、`>=`；② `cmp(x, x)` 必须恒为 false（机器检查见下）；③ 浮点别用 `abs(a-b) < eps` 当"相等"（会破坏传递性）——排浮点直接 `a < b`，误差交给题目。

```cpp
for (auto &x : v)
    if (cmp(x, x)) { cout << "cmp is broken!\n"; return 1; }
```

---

## 7.8 多关键字排序完整实战

### 题目与错误示范

输入 n 个学生（姓名、成绩）：按**成绩从高到低**输出，**同分按名字字典序从小到大**。新手最爱这么写（❌）：

```cpp
bool cmp(const Student &a, const Student &b) {
    return a.score > b.score && a.name < b.name;   // ❌
}
```

为什么错：两个条件**同时成立**才返回 true。甲成绩比乙高、但名字比乙大 → 表达式是 false；反过来问"乙在甲前面吗"也不成立——**两个成绩不同的人竟被判成"等价"**，顺序交给 sort 随便摆。实测（alice 80 在前、bob 90 在后）：输出仍是 `alice 80 / bob 90`——**根本没排**。

### 正确写法：逐关键字 if 判断（模板，背下来）

```cpp
bool cmp(const Student &a, const Student &b) {
    if (a.score != b.score) return a.score > b.score;   // 第一关键字：成绩降序
    return a.name < b.name;                             // 成绩相同时：名字升序
}
```

通用模板：

```cpp
bool cmp(const T &a, const T &b) {
    if (a.第1关键字 != b.第1关键字) return a.第1关键字 < b.第1关键字;   // 降序把 < 换成 >
    if (a.第2关键字 != b.第2关键字) return a.第2关键字 < b.第2关键字;
    return false;   // 全部相等 → 判为"等价"
}
```

⚠️ 每一维都写成"**这一维不同**时在这一维分胜负"（`if (a.x != b.x)`），"还没分出胜负"的情况才会继续流向下一维。

### 完整程序（可直接测）

```cpp
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

struct Student {
    string name;   // 不再是 char[] 了（第 05 讲）
    int score;
};

bool cmp(const Student &a, const Student &b) {
    if (a.score != b.score) return a.score > b.score;
    return a.name < b.name;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<Student> v(n);              // 第 06 讲
    for (int i = 0; i < n; i++) {
        cin >> v[i].name >> v[i].score;
    }

    sort(v.begin(), v.end(), cmp);

    for (const Student &s : v) {       // 范围 for（第 04 讲）
        cout << s.name << ' ' << s.score << '\n';
    }
    return 0;
}
```

```
输入                输出
4                   bob 95
alice 90            alice 90
bob 95              carol 90
carol 90            dave 80
dave 80
```

### 实战变体：按 pair 的 second 排序

pair 默认"先 first 后 second"。要按 second 排（比如存 (学号, 分数)、按分数排）：

```cpp
vector<pair<int, int>> v = {{1, 90}, {2, 85}, {3, 93}};

sort(v.begin(), v.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
    return a.second < b.second;      // 只看 second
});
```

> 选看：全升序多关键字可压成一行——`return tie(a.score, a.name) < tie(b.score, b.name);`（`<tuple>`，万能头已包含）；混合升降序不行，老实写 if 模板。

---

## 7.9 stable_sort：什么时候需要"稳定排序"

排完后，**判为等价的元素保持原来的相对顺序**——`sort` 不保证（标准明确说它不稳定），`stable_sort` 保证。

```cpp
struct R { string name; int score; };

vector<R> v = {{"bob", 90}, {"carol", 85}, {"alice", 90}};   // bob 在 alice 前面

stable_sort(v.begin(), v.end(), [](const R &a, const R &b) {
    return a.score > b.score;
});
// 结果：bob 90, alice 90, carol 85 —— 同为 90 分，bob 仍排在 alice 前面
// （换成 sort：bob / alice 谁先谁后没有任何保证）
```

什么时候用：① 题面要求"同分 / 同票按输入顺序输出"——直接 `stable_sort`，别赌 sort 的手气；② "两次排序"法：先按次要关键字排一遍，再对主要关键字 `stable_sort` 一遍。

| | sort | stable_sort |
|---|---|---|
| 等价元素顺序 | 无保证 | 保持输入顺序 |
| 速度 | 更快 | 稍慢（额外内存；最坏 O(n log²n)，有辅助内存时 O(n log n)） |
| 使用原则 | 默认用它 | 确实需要"稳定"时才用 |

大多数情况**把关键字补全**（多写一行 `if`）就能替代"稳定性"需求，还能用更快的 sort。

---

## 7.10 本讲坑位清单

| # | 坑 | 正确做法 |
|---|---|---|
| 1 | cmp 里写 `<=` / `>=` | 只写 `<` / `>`；相等时返回 false（7.7，可能 RE！） |
| 2 | 照搬 qsort 的 `return a - b;` | C++ 返回 bool：`return a < b;`（顺带躲开溢出） |
| 3 | 多关键字用 `&&` 拼接 | 逐关键字 `if (不同) return ...`（7.8 模板） |
| 4 | `greater<int>` 忘写括号 | `greater<int>()`（要的是对象，不是类型名） |
| 5 | 区间当闭区间用，漏排一个元素 | 左闭右开：排 a[l]~a[r] 写 `sort(a + l, a + r + 1)` |
| 6 | 结构体没定义 `<` 就直接 sort | 补 `operator<`（末尾 const 别丢）或传 cmp |
| 7 | 以为 sort 稳定 | 需要稳定用 `stable_sort`；或把关键字补全 |
| 8 | cmp 参数写传值 `T a, T b` | 一律 `const T &a, const T &b` |
| 9 | 想按 pair.second 排序却直接 sort | 传 lambda / cmp，明确写 `a.second < b.second` |

---

## 7.11 练习

> 全部手敲，不许复制粘贴；做完发我批改。前两题继续用第 01 讲的输入输出模板。

**练习 1（热身）**：输入 n 个整数，先输出排序后的**升序**序列，再输出**降序**序列（各一行，空格隔开）。
提示：升序 `sort`；降序 `greater<int>()`。其实排一次序就能出两行（想想怎么做）。

**练习 2（pair 默认比较）**：输入 n 个点的坐标 (x, y)，按 (x 升序，x 相同则 y 升序) 排序后逐行输出。
提示：`vector<pair<int, int>>` + 不带第三个参数的 `sort`——pair 自带规则，这题就是让你亲眼看到"白送"。

**练习 3（多关键字，核心）**：默写 7.8 的学生排序题（n 个学生，成绩降序、同分按名字升序），要求合上书独立写出 struct、cmp 和 main。

**练习 4（lambda 捕获）**：输入 n 个整数和目标值 t，按 |a_i − t| **从小到大**排序输出；**差值相同时按数值从小到大**排。
提示：lambda 里捕获 `t`；两个关键字（差值、原值）套 7.8 的 if 模板。

**练习 5（改错题，不用电脑）**
指出下面各个比较器的问题并给出改法：
① `bool cmp(int a, int b) { return a <= b; }`
② `bool cmp(const Student &a, const Student &b) { return a.score > b.score && a.name < b.name; }`
③ 从 C 照搬的写法：`bool cmp(const Point &a, const Point &b) { return a.x - b.x; }`
④ 想排序 1 下标数组 `a[1]` ~ `a[n]`，写了 `sort(a + 1, a + n);`——少排了哪个元素？
