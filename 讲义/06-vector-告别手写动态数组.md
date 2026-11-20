# 06 · vector：告别手写动态数组

> **本讲目标**：掌握竞赛使用频率最高的容器 `vector`——把 C 里"数组 + 长度变量 + malloc/realloc/free"一整套，换成一行声明；并建立"迭代器（iterator）"的初步概念。
> **预计学习时间**：1.5~2 小时（含练习）
> **重要性**：★★★★★（从本讲起，你写的每道题都会用到它；第 07~13 讲的容器都建立在同一套 begin/end 思想之上）

---

## 6.1 为什么 vector 是必学的第二个 STL

第 05 讲的 `string` 是"数组的字符串版"；本讲的 `vector` 就是**数组本体**——C 里你最离不开的数据结构，也是毛病最多的那个。

### 先回忆 C 数组的三个老毛病

**毛病 1：开大浪费，还容易爆栈；毛病 2：开小越界**

```c
void f1(void) { int a[1000005]; }  /* 开大：函数里的数组开在"栈"上，而栈只有几 MB
                                      （通常 1~8 MB）——可能直接爆栈，崩溃位置随缘 */
void f2(void) { int a[105]; }      /* 开小：题目 n = 1000 时 a[100] 越界——轻则 RE，
                                      重则写坏别的变量、"答案莫名其妙地错" */
```

C 的补救办法是把数组挪到 main 外面（全局区）——代价是不管 n 多小都一直占着那块内存。

**毛病 3：不能动态增长 + 手动管理内存**

读入 n 之后才知道要开多大。C 里要么按最大范围开死数组（回到毛病 1/2），要么手写一套动态数组——malloc、追踪容量、realloc、free，一步都不能少：

```c
/* C 版"动态数组"：往尾部不断加数 */
int *a = malloc(sizeof(int));
int len = 0, cap = 1;
for (int i = 0; i < n; i++) {
    int x; scanf("%d", &x);           /* 读一个数 x */
    if (len == cap) {                 /* 满了：扩容一倍 */
        cap *= 2;
        a = realloc(a, cap * sizeof(int));
    }
    a[len++] = x;                     /* 追加 */
}
free(a);                              /* 用完必须自己释放 */
```

### C++ 的答案：vector

```cpp
vector<int> a;                        // 一行声明
int n, x;
cin >> n;
for (int i = 0; i < n; i++) {
    cin >> x;
    a.push_back(x);                   // 想加就加，满了它自己扩容
}
// 不需要 free、不需要跟踪 len 和 cap，离开作用域自动释放
```

- `vector` 是**动态数组**：长度可在运行时随意增长；元素放在**堆**上——`vector<int> a(1000000);` 写在函数里也不会爆栈
- 它是**模板类**（class template）：`vector<int>`、`vector<double>`、`vector<char>`……尖括号里填"元素类型"，就得到一台"装着该类型元素的自动数组"
- 自动扩容、自动跟踪长度、自动释放——三大自动

**C vs C++ 全景对照（本讲总纲）：**

| 需求 | C 数组 | C++ vector |
|---|---|---|
| 开 n 个元素 | `malloc(n * sizeof(int))` | `vector<int> a(n);` |
| 记录长度 | 自己维护 `int len` | `a.size()` 内置 |
| 尾部追加 | `a[len++] = x;`（先自己确保容量） | `a.push_back(x);` |
| 扩容 | 自己判断 + realloc | 自动（均摊 O(1)） |
| 释放 | `free(a);`（忘了就泄漏） | 自动（离开作用域） |
| 整体赋值 | 只能 memcpy | `b = a;` 直接写（6.6） |
| 传参 | 退化为指针，长度另传 | 引用传参，长度自带（6.5） |
| 越界检查 | 不检查 | 也不检查（6.7） |

> 一句话记忆：**vector = 自带长度、自动扩容、自动释放的数组。**

---

## 6.2 定义与初始化

`vector` 需要 `#include <vector>`（万能头已包含，见第 01 讲）。

### 基本写法

```cpp
vector<int> v1;               // ① 空 vector —— 竞赛最常用（配合 push_back）
vector<int> v2(5);            // ② 5 个元素，值全为 0
vector<int> v3(5, 3);         // ③ 5 个元素，值全为 3
vector<int> v4 = {1, 2, 3};   // ④ 列表初始化（C++11）；写成 vector<int> v5{1, 2, 3}; 同义
vector<double> vd(5, 1.5);    // ⑤ 什么元素类型都行
```

顺带对照 C：局部 C 数组 `int a[5];` 里是**垃圾值**，要清零得手动 `memset`；而 `vector<int> a(5);` **保证全为 0**。另外像 `vector<int> v(5, 3)` 这种"全填 3"，`memset` 也做不到——`memset` 只能按**字节**填（只适合 0、-1 这类字节模式），填 3 会得到 0x03030303 的怪值。这是 C 老手第一周最容易想歪的点。

### ⚠️ 一对必分清的写法（新手第一大坑）

```cpp
vector<int> a(5);   // 圆括号 → 5 个元素，全为 0
vector<int> b{5};   // 花括号 → 1 个元素，值为 5
```

- 花括号优先解释成"**元素列表**"（`{5}` = 一个元素 5），圆括号是"**长度**"（`(5)` = 开 5 格）；记法：**圆括号说"多少个"，花括号说"装什么"**
- 最阴的是 `b{5}` 能正常编译：本意是"开 5 格"的话逻辑直接错、还不报错——所以**开长度一律用圆括号**

### 二维 vector

```cpp
vector<vector<int>> g(n, vector<int>(m));   // ✅ n 行 m 列，全 0
vector<vector<int>> g(n, m);                // ❌ 编译错误：第二个参数要求是"一行"，不能是整数 m
```

拆开读：**外层是"n 个元素的 vector"，每个元素是"一条长度为 m 的 vector<int>"**；第二个参数 `vector<int>(m)` 就是"生产一条长度 m 的行"。历史小知识：C++11 之前 `>>` 会被当成右移运算符、必须写成 `vector<vector<int> >`（空格），C++11 起已修复——**现在连写就行**，看到老代码里的空格不用疑惑。

### "每行长度不一样"的写法（竞赛超常用）

外层行数固定、每行装多少运行时才知道——先开空行，再逐行 push_back：

```cpp
vector<vector<int>> g(n + 1);   // n+1 个"空行"（1 开始编号，留出 0 号位）
g[1].push_back(2);              // 逐行追加，结果 g[1] = {2, 3}，g[2] = {1}
g[1].push_back(3);
g[2].push_back(1);
```

外层长度是**常量** N 时，更地道的是"vector 的数组"：`vector<int> g[N];`——普通数组、每个格子是一个 vector（第 03 讲预告过的存图写法），用法与上面完全一致。

| 场景 | 写法 |
|---|---|
| 外层长度是**运行时变量** | `vector<vector<int>> g(n + 1);` |
| 外层长度是**常量** N | `vector<int> g[N];` |

---

## 6.3 常用操作速查表（本讲核心）

| 操作 | 写法 | 说明 | C 里的等价物 |
|---|---|---|---|
| 尾部追加 | `v.push_back(x);` | 均摊 O(1) | `a[len++] = x;` |
| 删除尾部 | `v.pop_back();` | O(1)，**无返回值** | `len--;` |
| 元素个数 | `v.size();` | 返回无符号的 `size_t` | 自己维护的 len |
| 判空 | `v.empty();` | 等价 `size() == 0`，推荐 | `len == 0` |
| 清空 | `v.clear();` | 只清元素，内存保留（6.7） | `len = 0;` |
| 改长度 | `v.resize(n);` / `v.resize(n, x);` | 变长补 0 / 补 x | 做不到 |
| 首元素 | `v.front();` | 等价 `v[0]` | `a[0]` |
| 尾元素 | `v.back();` | 等价 `v[v.size() - 1]` | `a[len - 1]` |
| 随机访问 | `v[i];` | 不检查越界（同 C，快） | `a[i]` |
| 带检查访问 | `v.at(i);` | 越界抛异常（慢） | 没有 |
| **删除中间元素** | `v.erase(it);` / `v.erase(f, l);` | ⚠️ **参数是迭代器**、O(n) 搬移（见下方补充） | 自己写循环搬 |

完整演示（手敲跑一遍，输出写在注释里）：

```cpp
#include <iostream>
#include <vector>
using namespace std;
int main() {
    vector<int> v;
    cout << v.size() << ' ' << v.empty() << '\n';     // 0 1
    v.push_back(10); v.push_back(20); v.push_back(30);
    cout << v.size() << ' ' << v.front() << ' ' << v.back() << '\n';  // 3 10 30
    v.pop_back();
    cout << v.back() << '\n';                         // 20
    v.resize(4, 7);                                   // 变长：补 7
    cout << v[3] << '\n';                             // 7
    v.resize(2);                                      // 变短：砍尾巴
    cout << v.size() << '\n';                         // 2
    v.clear();
    cout << v.size() << ' ' << v.empty() << '\n';     // 0 1
    return 0;
}
```

必读注释：

- **push_back 为什么放心用**：容量不够时它会申请一块更大的（一般翻倍）把旧元素搬过去——这一次是 O(n)，但隔很多次才发生一次，摊销下来就是"**均摊 O(1)**"（amortized）。循环 push_back n 次，总共 O(n)。（`v.capacity()` 能看到"已申请空间能装几个"，了解即可。）
- **pop_back 没有返回值**（想"取出并删除尾元素"就写两行：`int x = v.back(); v.pop_back();`）；**空 vector 上 back() / front() / pop_back() 都是未定义行为**——先 `if (!v.empty())`。
- **resize 不会重置已有元素**：变大补 0（或补指定值），变小砍尾巴，前面的元素原封不动；想"整体重来"用 `assign`（见 6.7）。

### ⚠️ size() 是无符号数——一个隐蔽的坑

```cpp
vector<int> v;
for (int i = 0; i <= v.size() - 1; i++) cout << v[i];   // ❌ 死循环
for (int i = 0; i < (int)v.size(); i++) cout << v[i];   // ✅ 先转 int 再比
```

`v.size()` 返回 `size_t`（无符号整数）。空 vector 时 `v.size() - 1` 不是 -1，而是下溢成 18446744073709551615——条件变成"i <= 天文数字"，循环直接失控。**记法：size() 和正数直接比没问题；做减法/混合运算前，先 `(int)v.size()` 或存进 int。**（C 里 `i < len` 从没这事，因为 len 是你自己定义的 int。）

### 📌 补充：erase —— 删除"中间"的元素（速查表里最容易漏的一条）

前面只讲了尾部的 `pop_back`，但"删除某个元素 / 删除连续一段"也是高频需求：

```cpp
vector<int> v = {10, 20, 30, 40, 50};

v.erase(v.begin() + 1);                  // 删除下标 1 的元素（20）→ {10, 30, 40, 50}

v.erase(v.begin() + 1, v.begin() + 3);   // 删除区间 [1, 3)：下标 1、2（30, 40）→ {10, 50}
```

**两条铁律**：

1. **参数是迭代器，不是下标**——这是从"数组思维"转过来最容易踩的坑：

```cpp
v.erase(1);                    // ❌ 编译错误！（int 不是迭代器）
v.erase(v.begin() + 1);        // ✅ 删下标 1 的元素
v.erase(v.begin() + l, v.begin() + r + 1);   // ✅ 删下标 l ~ r（含两端，右端写 r+1）
```

2. **区间同样是"左闭右开" `[first, last)`**（和 sort 一个规矩）：删下标 `l` 到 `r` 的元素，右端要写 `r + 1`。

**代价：O(n)**——删除位置之后的元素要**整体往前搬**（和 `pop_back` 的 O(1) 完全不同）。所以：

- 偶尔删一下：没问题；
- 循环里大量"删头部 / 删中间"：会退化到 O(n²)——这时要么**倒着遍历删**，要么换思路（比如"标记 + 最后统一清理"）。

> ⚠️ 循环里"边遍历边 erase"会导致**迭代器失效**（第 13 讲专讲）——初学阶段建议先倒着遍历删，或直接参考 13 讲的正确写法。

**最经典的组合（第 12 讲详讲）**：

```cpp
sort(v.begin(), v.end());                        // ① 先排序
v.erase(unique(v.begin(), v.end()), v.end());    // ② 去重三步走（unique + erase 是固定 CP）
```

---

## 6.4 遍历的三种方式：下标 / 范围 for / 迭代器

### 方式一：下标（C 思维直译，最稳）

```cpp
for (int i = 0; i < (int)v.size(); i++)
    cout << v[i] << ' ';
```

### 方式二：范围 for（range-based for，C++11）

```cpp
for (int x : v) cout << x << ' ';         // 只读：每个元素拷贝给 x
for (int &x : v) x *= 2;                  // 修改：加 & 才是引用到原元素（第 02 讲）
for (const int &x : v) cout << x << ' ';  // 只读不拷贝：元素是大对象时推荐
```

- 读法："**对 v 中的每个元素 x**"；C 里没有这个写法，等价于老老实实写 `for (int i = 0; i < n; i++) v[i]`。想修改元素必须带 `&`，否则改的是拷贝、白改（与 `auto` 的配合见第 04 讲）。
- ⚠️ 遍历过程中不要 push_back / pop_back（可能"迭代器失效"，见第 13 讲）。

### 方式三：迭代器（iterator）初步——它其实是"广义的指针"

先看你 C 里用指针遍历数组：

```c
int a[5] = {1, 2, 3, 4, 5};
for (int *p = a; p != a + 5; ++p)
    printf("%d ", *p);
```

C++ 给每个容器都配了"统一的指针"——**迭代器（iterator）**：

```cpp
vector<int> v = {1, 2, 3, 4, 5};
for (vector<int>::iterator it = v.begin(); it != v.end(); ++it)
    cout << *it << ' ';
```

逐行对照：

| C 指针 | C++ 迭代器 | 含义 |
|---|---|---|
| `int *p = a;` | `auto it = v.begin();` | 指向第一个元素 |
| `*p` | `*it` | 取出当前元素 |
| `++p` | `++it` | 走到下一个 |
| `p != a + 5` | `it != v.end()` | 没到终点就继续 |

⚠️ **`v.end()` 不指向任何元素**——它指向"最后一个元素的**下一格**"，是"到这里就停"的哨兵；这个区间记作**左闭右开** `[begin, end)`。C 里 `a + 5` 同样是"越界一格"的哨兵，你其实早就见过这个思想。

**为什么要有迭代器**：C 里数组和链表的遍历写法完全不同；STL 把所有容器的遍历统一成同一套 `begin / end / ++ / *` 语义。这样算法（排序、查找……）写一次就能通吃所有容器——你之后天天写的 `sort(v.begin(), v.end())`（见第 7 讲）就是最大的受益者。

**实战写法**：`vector<int>::iterator` 太长，竞赛里一律用 `auto it = v.begin();` 代劳（`auto` 细节见第 04 讲）；**小结**——日常遍历用"下标 + 范围 for"就够了，迭代器现在只需认识 `v.begin()` / `v.end()` 两个名字：它们主要是**喂给算法函数**用的，不是用来手写循环的。

---

## 6.5 vector 传参：必须用引用（第 02 讲落地）

```c
void f(int a[], int n);   /* 数组传参退化成指针：长度丢了，必须另传 n */
```

vector 自带长度，长度不用另传了；**但默认按值传参时，整个 vector 会被完整复制一份**：

```cpp
void f1(vector<int> v);         // ❌ 值传参：每次调用复制全部元素（O(n)）
void f2(vector<int> &v);        // ✅ 引用：不复制，且能修改调用者的 vector
void f3(const vector<int> &v);  // ✅ const 引用：不复制 + 函数内不许改（只读标配）
```

为什么 ❌ 是"小而后致命"的写法：

```cpp
long long sum(vector<int> v) {   // ❌ 每个调用点都把 1e6 个 int 搬一遍（约 4 MB）
    long long s = 0;
    for (int x : v) s += x;
    return s;
}
```

样例数据小的时候完全看不出问题；真上大数据，循环里调用上千次就是白搬几 GB，直接 TLE / MLE。**它语法完全合法、编译器一声不吭**——所以才危险。正确写法：

```cpp
long long sum(const vector<int> &v) {   // ✅ 只读 → const 引用
    long long s = 0;
    for (int x : v) s += x;
    return s;
}

void addOne(vector<int> &v) {           // ✅ 要改 → 普通引用
    for (int &x : v) x++;
}
```

用 C 的语法习惯对照：

| 需求 | C 写法 | C++ vector 写法 |
|---|---|---|
| 传副本 | `void f(struct Big b)` | `void f(vector<int> v)`（❌ 别用） |
| 不拷贝、能改原件 | `void f(struct Big *b)` → 用 `b->x` | `void f(vector<int> &v)` → 直接 `v.push_back(x)` |
| 不拷贝、只读 | `void f(const struct Big *b)` | `void f(const vector<int> &v)` |

**竞赛口诀：vector 传参必带 `&`；不改内容就加 `const`。**（第 02 讲铁律的重播——当时预告"从第 5 讲起你会看到满屏的它"，现在开始了。）

> 返回值不用纠结：直接 `return v;` 按值返回即可，编译器会做优化（移动 / 复制省略），不会白拷贝一遍；**千万别返回局部 vector 的引用**（悬垂引用，第 02 讲坑位清单第 2 条）。

---

## 6.6 赋值 = 深拷贝；vector 里装结构体

### C 的痛点：数组不能整体赋值

```c
int a[3] = {1, 2, 3}, b[3];
b = a;                     /* ❌ 编译错误：C 数组不能整体赋值 */
memcpy(b, a, sizeof(a));   /* 唯一出路，还得小心 sizeof 传没传对 */
```

### C++：一个等号搞定，而且是"深拷贝"

```cpp
vector<int> v1 = {1, 2, 3};
vector<int> v2 = v1;      // 拷贝
v2[0] = 100;
cout << v1[0] << '\n';    // 1 —— v1 纹丝不动！

vector<int> v3;
v3 = v1;                  // 赋值同样是深拷贝
```

- **深拷贝**（deep copy）：v2 拿到的是**每个元素各自独立的副本**，改 v2 不影响 v1（不是"两个名字指着同一份数据"）；代价 O(n)——**别在循环里无脑 `b = a;`**。
- 和第 03 讲接通：`memcpy` 是"按字节搬运"，元素里带 string/vector 就会搬出灾难；C++ 的拷贝懂类型——这就是第 03 讲"不能对它们 memcpy、直接赋值即可"背后的原理。

### vector 里装结构体（呼应第 03 讲）

```cpp
struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}   // 第 03 讲的构造函数
};

vector<Point> ps;
ps.push_back(Point(1, 2));
ps.push_back({3, 4});          // 花括号直接构造一个 Point（C++11）
ps.push_back(Point(5, 6));
cout << ps[1].x << '\n';       // 3 —— 元素是结构体，照常 . 访问成员
sort(ps.begin(), ps.end());    // 用第 03 讲重载的 operator< 排序（第 7 讲细讲）
```

- `vector<Point> ps(n);` 会把 n 个点全部初始化成 `Point(0, 0)`（调用构造函数）。
- 遍历、传参、排序的套路和 `vector<int>` 一模一样——**STL 容器对所有类型一视同仁**，这是模板的威力。

> 连带坑：`vector<Point> ps(n);` 要求 Point **能不给参数就构造**。第 03 讲带默认参数 `Point(int x = 0, int y = 0)` 的写法正好满足；若写成 `Point(int x, int y)` 不给默认值，这行会编译失败——不是 vector 的错，是"Point 造不出来"。

---

## 6.7 四个高发坑

### 坑 1：vector<bool> 是被"特殊处理"的异类

标准库给 `vector<bool>` 开了小灶：每个元素只占 **1 bit**（8 个挤一个字节）。代价是它的元素**不是真正的 bool**，而是"代理对象"，于是下面这些写法会炸：

```cpp
vector<bool> vb = {true, false, true};
bool *p = &vb[0];          // ❌ 编译错误：&vb[0] 不是真正的 bool*
for (bool &b : vb) { }     // ❌ 编译错误：绑不到"真 bool 的引用"上
```

- 当普通**开关数组**用基本无感；一旦要取地址、要 `bool&`，就会炸出看不懂的报错——嫌烦就直接换 `vector<char>`（行为与普通 vector 完全一致）；真要位压缩是 `bitset` 的领域（算法阶段再说）。

### 坑 2：v[i] 不检查越界（跟 C 一模一样）

```cpp
vector<int> v(3);
v[5] = 1;              // ❌ 不报错！未定义行为：可能崩、可能静默写坏别处
```

- 想"越界当场发现"：调试时用 `v.at(i)`——越界抛 `std::out_of_range`、运行到那行就停；**提交前改回 `v[i]`**（at 有检查开销）。最容易踩的其实是**空 vector 上 back() / pop_back() / front()**——先判空（6.3 说过）。
- 本地调试大杀器（本机实测可用）：编译命令加 `-D_GLIBCXX_ASSERTIONS`，`v[i]` 越界会在报错信息里直接指出文件和行号，程序当场停下（第 13 讲细讲）。

### 坑 3：二维 vector 的初始化

```cpp
vector<vector<int>> g(n, vector<int>(m));   // ✅ n 行 m 列
vector<vector<int>> g(n, m);                // ❌ 编译错误：第二个参数要求是"一行"
```

- 第二个参数是"**行模板**" `vector<int>(m)`，不是列数 m；每行长度不同就先 `vector<vector<int>> g(n);` 再逐行 `g[i].push_back(x)`。
- `g[i][j]` 越界同样静默（回到坑 2）；`g[i]` 是空行时 `g[i][0]` 直接炸。二维 vector 每行独立分配、行与行不相邻（了解即可）。

### 坑 4：clear / resize / assign——别把 resize 当"重置"

```cpp
vector<int> v = {1, 2, 3, 4, 5};
v.resize(3);      // {1, 2, 3}        —— 变小=砍尾巴，前面元素原封不动！
v.resize(5);      // {1, 2, 3, 0, 0}  —— 变大=补默认值，旧值还在
v.assign(3, 9);   // {9, 9, 9}        —— 全部推倒重来，这才是"重置"
v.clear();        // {}               —— 只清元素
```

- `clear()` 只清元素、**不把内存还给系统**（capacity 不变）→ 下一轮 push_back 不用重新申请，**这是优点**。真想归还内存：`vector<int>().swap(v);`（了解即可，竞赛极少用）。
- ⚠️ **多组测试数据**的题目：如果 vector 是全局的，别忘了每组数据开头 `clear()`（或 `assign`）——残留的上一组元素是经典 WA 来源。

---

## 6.8 本讲坑位清单

| # | 坑 | 正确做法 |
|---|---|---|
| 1 | `vector<int> a{5}` 当成"开 5 格" | 开长度用圆括号：`vector<int> a(5);` |
| 2 | 空 vector 上 `back()` / `pop_back()` / `front()` | 先 `if (!v.empty())` |
| 3 | `v.size() - 1` 无符号下溢、循环失控 | `(int)v.size()`，或先存进 int |
| 4 | vector 传参忘带 `&`，大数据 TLE | 只读 `const vector<int>&`；要改 `vector<int>&` |
| 5 | `v[i]` 越界不报错、静默出错 | 调试用 `v.at(i)`，或编译加 `-D_GLIBCXX_ASSERTIONS`（第 13 讲） |
| 6 | `vector<vector<int>> g(n, m);` | `vector<vector<int>> g(n, vector<int>(m));` |
| 7 | 遍历过程中 push_back / pop_back | 循环里只读，增删另行处理（第 13 讲） |
| 8 | `vector<bool>` 取地址 / 要 `bool&` | 换 `vector<char>` |
| 9 | 拿 `resize(n)` 当"重置成 n 个 0" | `v.assign(n, 0);` |
| 10 | 多组数据不清空全局 vector；循环里对大 vector 反复 `b = a;`（深拷贝） | 每组开头 `v.clear()`；想清楚拷贝是否必要，能用引用就引用 |

---

## 6.9 练习

> 要求手敲，不许复制粘贴；做完发给我批改。

**练习 1（热身）**：读入 n 个整数存进 `vector<int>`，**倒序**输出。提示：`while (!v.empty()) { cout << v.back() << ' '; v.pop_back(); }`——顺便体会"取出即删除"。

**练习 2（传参）**：写函数 `long long sum(const vector<int> &v)` 求元素之和、`int maxv(const vector<int> &v)` 求最大值（自己写循环，不用库函数）；main 里读入 n 个数并输出。提示：maxv 先令 `int mx = v[0];`（数据保证 n ≥ 1）。

**练习 3（修改实参）**：写函数 `void doubleAll(vector<int> &v)` 把 v 里每个元素翻倍（用范围 for + `&`）；再写 `vector<int> doubled(const vector<int> &v)` 返回"翻倍后的新 vector"、**不修改**入参。提示：前者 `for (int &x : v) x *= 2;`；后者先 `vector<int> r = v;` 再处理 r。

**练习 4（二维）**：读入 n、m，构造 n 行 m 列的二维 vector，令 `g[i][j] = i * m + j`，按行输出。提示：`vector<vector<int>> g(n, vector<int>(m));` + 双重循环。

**练习 5（找茬：综合所有坑）**：下面三段代码各有 1 个坑，分别指出来并改成正确写法：

```cpp
// (a) 想开 3 个格子装数据
vector<int> v{3};
v[0] = 1; v[1] = 2; v[2] = 3;

// (b) 统计和
long long f(vector<int> v) {
    long long s = 0;
    for (int x : v) s += x;
    return s;
}

// (c) 多组数据
vector<int> g;
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        for (int i = 0, x; i < n; i++) { cin >> x; g.push_back(x); }
        // 对 g 统计并输出……
    }
}
```

提示：(a) 看 6.2 的"圆括号 vs 花括号"；(b) 看 6.5；(c) 看 6.7 坑 4。
