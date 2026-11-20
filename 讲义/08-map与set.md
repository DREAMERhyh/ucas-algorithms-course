# 08 · map 与 set

> **本讲目标**：掌握竞赛里出现率最高的两个容器——`set`（有序去重集合）与 `map`（键值映射），以及哈希版 `unordered_*`；重点讲透 `mp[key]` 的行为、成员版二分与遍历删除的正确写法。
> **预计学习时间**：2~2.5 小时（含练习）
> **重要性**：★★★★★（往后几乎每场都有题目用到它）

---

## 8.1 从"查找"讲起：C 里的线性查找有多痛

想查一个数出现过没有，C 里只能从头扫（每次 O(n)，q 次查询 O(nq) 必超时）；或者先排序再二分——查询是快了 O(log n)，但数据变成了"死的"：插入一个新元素就要挪 O(n) 个位置。本质问题：**C 的数组只有"顺序"没有"结构"**。

```c
// C 的线性查找：每次 O(n)
int find(int *a, int n, int x) {
    for (int i = 0; i < n; i++)
        if (a[i] == x) return i;
    return -1;
}
```

C++ 把"有序 + 动态增删 + 快速查找"打成了现成工具：

```cpp
set<int> s;
s.insert(3); s.insert(1); s.insert(4); s.insert(1);  // 1 重复，自动忽略
if (s.count(3)) cout << "3 存在\n";
// 此刻 s = {1, 3, 4} —— 永远有序、永远无重复
```

`set` / `map` 底层是**平衡二叉搜索树（红黑树，red-black tree）**，核心操作全在 O(log n)——n = 100 万时 log n 只有约 20，"二十来步定位一个元素"。`set` 存单个元素，`map` 存"键 → 值"。

| 操作 | C 数组 | set / map |
|---|---|---|
| 查一个值在不在 | O(n) | **O(log n)** |
| 插入 / 删除一个值 | O(n)（挪动/重建） | **O(log n)** |
| 按顺序遍历 | 要先排序 | **天然有序** |

---

## 8.2 set：去重 + 有序

```cpp
#include <iostream>
#include <set>
using namespace std;

int main() {
    set<int> s;

    s.insert(3);
    s.insert(1);
    s.insert(4);
    s.insert(3);          // 已经存在，什么也不发生

    cout << s.size() << '\n';        // 3
    cout << s.count(4) << '\n';      // 1（存在）
    cout << s.count(2) << '\n';      // 0（不存在）

    s.erase(1);                      // 按"值"删除
    s.erase(999);                    // 删不存在的值：不报错，什么也不做

    for (int x : s) cout << x << ' ';   // 3 4    ← 升序
    cout << '\n';

    cout << *s.begin() << ' ' << *s.rbegin() << '\n';  // 最小 最大 → 3 4
    return 0;
}
```

| 操作 | 写法 | 复杂度 | 备注 |
|---|---|---|---|
| 插入 | `s.insert(x)` | O(log n) | 重复自动忽略；返回 `pair<迭代器, bool>`，bool 表示是否真插进去 |
| 删除 | `s.erase(x)` / `s.erase(it)` | O(log n) / 均摊 O(1) | 按值返回删除个数；按迭代器返回**下一个位置**（8.9 要用） |
| 存在性 / 查找 | `s.count(x)` / `s.find(x)` | O(log n) | count 返回 0 或 1；find 找不到返回 `s.end()` |
| 最小 / 最大值 | `*s.begin()` / `*s.rbegin()` | O(1) | 空容器上用是未定义行为 |
| 大小 / 清空 | `s.size()` / `s.clear()` | O(1) / O(n) | |
| 二分查找 | `s.lower_bound(x)` | O(log n) | 8.5 详讲 |

**和"排序数组 + 二分"的关系**：`set` = 会自动保持有序去重、随时能插删、自带二分的数组。数据**一次给全、只查不改** → 排序数组 + 二分仍更优（常数小、省内存，见第 07 讲）；要**边插边查** → 用它。示例——去重升序输出：

```cpp
int n; cin >> n;
set<int> s;
for (int i = 0; i < n; i++) { int x; cin >> x; s.insert(x); }
cout << s.size() << '\n';              // 不同数的个数
for (int x : s) cout << x << ' ';      // 升序去重序列
```

C 里等价的事要 `qsort` + 比较函数 + 手写去重循环（约 10 行，且之后想再插一个数就得重做）。想降序用 `set<int, greater<int>>`（`greater<int>` 在 `<functional>`，万能头已含）；`set<pair<int,int>>` 直接可用（pair 自带比较，第 07 讲）；自定义结构体也能装，前提是写好 `operator<`（8.9.3）。

---

## 8.3 map：键值对

`map<Key, Value>`：每个元素是"键（key）→ 值（value）"的映射，按 key 升序、key 不重复；元素类型是 `pair<const Key, Value>`（key 是 const，8.9.2 有坑）。C 里做映射要么写上百行哈希表、要么每次 O(n) 找；C++ 里就是 `cnt["apple"] = 3;` 这么直接。竞赛第一用法——计数器：

```cpp
map<string, int> cnt;
int n; cin >> n;
for (int i = 0; i < n; i++) {
    string s; cin >> s;   // string 的读入见第 05 讲
    cnt[s]++;             // 出现次数 +1——没见过就自动建，见 8.4
}
for (auto &p : cnt)
    cout << p.first << ' ' << p.second << '\n';   // 按 key 升序输出
```

（`p.first` 是 key、`p.second` 是 value；更现代的拆包见 8.6。）

| 操作 | 写法 | 复杂度 | 备注 |
|---|---|---|---|
| 读 / 写 / 不存在则插入 | `mp[key]` | O(log n) | 8.4 重点讲 |
| 插入（不覆盖） | `mp.insert({k, v})` | O(log n) | key 已存在时不覆盖 |
| 存在性 / 查找 | `mp.count(k)` / `mp.find(k)` | O(log n) | find 返回迭代器：`it->first` / `it->second` |
| 删除 | `mp.erase(k)` / `mp.erase(it)` | O(log n) / 均摊 O(1) | 按 key 与按迭代器两个重载 |
| 大小 / 清空 | `mp.size()` / `mp.clear()` | O(1) / O(n) | |
| 二分（按 key） | `mp.lower_bound(k)` | O(log n) | 8.5 详讲 |

**`mp[k]` 与 `mp.insert` 的差别**：key 已存在时，`mp[k] = v` **覆盖**旧值，`mp.insert({k, v})` **忽略**新值。一句话记：**`[]` 霸道覆盖，`insert` 先到先得**；竞赛统计场景绝大多数用 `[]`。

---

## 8.4 【重点】`mp[key]` 的陷阱：不存在就"自动创建"

```cpp
map<string, int> mp;
cout << mp.size() << '\n';   // 0
mp["ghost"];                 // 看上去只是一次"读取"……
cout << mp.size() << '\n';   // 1 ！！凭空多出 "ghost" → 0
```

规则：**`mp[k]` 在 k 不存在时，会先"默认构造"一个值插进去，再返回它的引用。** 默认值：`int` → 0，`double` → 0.0，`string` → 空串，`vector<int>` → 空 vector，自定义 struct 用默认构造函数（第 03 讲）。

✅ 好处：代码极短——`cnt[s]++`、`sum[x] += v`、`g[u].push_back(v)` 全靠它。

❌ 坑：判断"出现过没有"不能用 `mp[x]`：

```cpp
// 假设 mp 里记录了一些数，x 是某个查询值（两种做法任选其一）
if (mp[x] == 0) cout << "没出现过\n";        // ❌ 哪怕 x 不存在，这一行也把 x 真的插进了 map
if (mp.count(x) == 0) cout << "没出现过\n";  // ✅ 只查，不动容器
```

后果三连：① `mp.size()` 悄悄变大；② 遍历时多出值为 0 的"幽灵数据"；③ 最严重——**遍历过程中 `mp[新key]` 等于边遍历边插入，新插入的元素会被卷进这次遍历**（只要新 key 排在当前位置之后；真实行为，测试过）。规矩：**遍历中只用 `find`，不碰 `[]`。**

另一条：`[]` 有插入副作用，所以 **const map 不能用 `[]`**。函数参数写 `const map<...> &mp`（第 02 讲）时用 `.find(x)`：

```cpp
void check(const map<string, int> &mp, const string &k) {
    // cout << mp[k];              // ❌ 编译错误（discards qualifiers）
    auto it = mp.find(k);          // ✅
    if (it != mp.end()) cout << it->second << '\n';
}
```

> 口诀：**要查用 `count` / `find`，要建要改用 `[]`。**

---

## 8.5 成员版 lower_bound / upper_bound

`set` / `map` 自带二分：`lower_bound(x)` 定位第一个 **≥ x** 的位置，`upper_bound(x)` 定位第一个 **> x** 的位置，找不到返回 `end()`。⚠️ **必须用成员版**：

```cpp
set<int> s = {1, 4, 6};
auto it  = s.lower_bound(3);                     // ✅ O(log n)：指向 4
auto it2 = lower_bound(s.begin(), s.end(), 3);   // ❌ 能编译但性能灾难：O(n)
```

原因：algorithm 版靠"随机访问"（一步跳中间）才能二分，而 set 的迭代器是**双向迭代器（bidirectional iterator）**，只支持 `++`/`--`，套进去只能线性爬。**容器自己带二分的，用成员版。**

### 竞赛必备套路：前驱 / 后继

- **后继**（≥ x 的最小值）：`s.lower_bound(x)`
- **前驱**（< x 的最大值）：`s.lower_bound(x)` 再退一格（先判边界！）

```cpp
set<int> s = {1, 4, 6};

auto it = s.lower_bound(4);                      // 指向 4
if (it != s.end()) cout << *it << '\n';          // 后继：4

it = s.lower_bound(5);                           // 指向 6
if (it != s.begin()) { --it; cout << *it << '\n'; }   // 退一格 → 前驱：4
// ⚠️ 必须判 it != s.begin()：没有元素 < 5 时 lower_bound 返回 begin()，再退就出界
```

推而广之：`upper_bound(x)` 的前一格 = **≤ x 的最大值**。map 完全同理，接的是 `it->first` / `it->second`。

### 完整小例：动态集合的后继查询

（`1 x` 插入；`2 x` 查询"≥ x 的最小值"，不存在输出 -1）

```cpp
#include <iostream>
#include <set>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);                       // 加速两行（第 01 讲）
    int q; cin >> q;
    set<int> s;
    while (q--) {
        int op, x; cin >> op >> x;
        if (op == 1) s.insert(x);
        else {
            auto it = s.lower_bound(x);      // 第一个 >= x
            if (it == s.end()) cout << -1 << '\n';
            else cout << *it << '\n';
        }
    }
    return 0;
}
```

---

## 8.6 遍历：迭代器与结构化绑定

迭代器（iterator）是"泛型指针"：`*it` 取值、`++it` 走下一个（对照表见第 06、13 讲）。set 的遍历：

```cpp
for (auto it = s.begin(); it != s.end(); ++it)
    cout << *it << ' ';
```

⚠️ `set` / `map` 的迭代器是**双向迭代器**：支持 `++it` / `--it`，**不支持 `it + 1`**；要相邻位置写 `next(it)` / `prev(it)`（来自 `<iterator>`）。

map 的元素是 pair：`it->first` 是 key，`it->second` 是 value。

```cpp
map<string, int> cnt = {{"banana", 2}, {"apple", 5}};
for (auto it = cnt.begin(); it != cnt.end(); ++it)
    cout << it->first << ' ' << it->second << '\n';
// apple 5 / banana 2   ← 按 key 升序，不是插入顺序！
```

C++17 起有更漂亮的**结构化绑定（structured binding）**：

```cpp
for (auto &[k, v] : cnt)     // k = key（只读），v = value 的引用（可改）
    cout << k << ' ' << v << '\n';
```

- `auto &` 用引用接、不拷贝（value 是大对象时尤其重要，见第 02 讲）；`k` 只读、`v` 可直接改（`v *= 2;` 合法）
- 语法细节第 04、07 讲已展开；暂不方便用时，等价的 `for (auto &p : cnt)` + `p.first / p.second` 写法一样能干活

⚠️ **本机环境提醒**：结构化绑定是 C++17 语法，而 MinGW GCC 8.1.0 在 `-std=c++17` 下会撞上 `<filesystem>` 老 bug（详见第 04 讲"环境自查"）。① 推荐升级 MinGW-w64；② 暂时用默认标准 + `auto &p` 写法，功能等价。

---

## 8.7 unordered_map / unordered_set：平均 O(1) 的哈希版

底层换成**哈希表（hash table）**，放弃排序，换"平均 O(1)"：

| | `set` / `map` | `unordered_set` / `unordered_map` |
|---|---|---|
| 底层结构 | 平衡树（红黑树） | 哈希表 |
| 单次操作 | 稳定 O(log n) | 平均 O(1)，最坏 O(n) |
| 有序性 / 前驱后继 | ✅ | ❌（没有 lower_bound） |
| 常数 / 内存 | 偏大 | 通常更快更省 |
| CF 上被 hack | 不可能 | **可能**（见下） |

用法只是改声明类型，`insert / erase / count / find / size` 全都有（`[]` 仅 `unordered_map` 有）；差别两条：**没有 `lower_bound`；遍历顺序不保证**（换编译器/数据规模都可能变）——要按顺序输出就别用它。

```cpp
unordered_set<int> us;
us.insert(3);
if (us.count(3)) cout << "有\n";

unordered_map<string, int> um;
um["apple"]++;                    // 用起来和 map 一模一样
```

### 【CF 实战坑】哈希被构造数据卡掉（简介）

Codeforces 有 **hack 机制**：出题人或对手可提交专门构造的数据"刺杀"你的代码。标准库对整数的 `std::hash<int>` 基本是"原样映射"、可预测——有人能让一批数**全挤进同一个桶**，把"平均 O(1)"打成 O(n)，n 次操作变 O(n²) 直接 TLE（俗称 "blowing up unordered_map"）。

对策：① **默认用 `map` / `set`**（O(log n) 在 10⁵~10⁶ 量级够用，永不被卡）；② 确实要哈希速度，就配**带随机种子的自定义哈希**（CF 社区标准防卡写法，收藏）：

```cpp
struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
unordered_map<int, int, CustomHash> mp;   // 第三个模板参数换成它即可
```

原理：种子每次运行随机化，出题人无法预先构造"必然碰撞"的数据（被卡主要是整数 key）。③ 顺手 `mp.reserve(n);` 预留桶，避免反复扩容。

⚠️ 另外：unordered 容器**扩容（rehash）会让所有迭代器失效**——别边遍历边插入；map/set 无此问题。

---

## 8.8 选择指南

三个问题：**① 要不要有序？② 存"在不在"还是"键 → 值"？③ 静态还是动态？**

| 场景 | 首选 | 理由 |
|---|---|---|
| 去重 + 有序输出；动态增删 + 查找 | `set` | 自动去重有序，动态 O(log n) |
| "出现过没有 / 出现几次"的字典 | `map` | 键值映射 + 按 key 有序遍历 |
| 只要快、不要顺序，能接受风险 | `unordered_*` | 平均 O(1)；CF 上配防卡哈希 |
| 数据一次给全、只查不改 | **排序数组 + 二分** | 常数小得多、省内存（第 07 讲） |
| key 是小范围整数（值域 ≤ 10⁶） | **普通数组** `cnt[x]` | 真 O(1)，胜过一个容器 |
| "第 k 小 / 排名 / 按下标访问" | 都没有 | set/map 不支持，进阶内容，先别硬试 |

> ⚠️ 别把 map 当数组用：key 是 0~10⁶ 小整数时 `int cnt[1000005] = {};` 才是正解。内存提醒：map/set 每元素有几十字节额外开销，10⁵ 无感、10⁶ 要留意。

---

## 8.9 常见坑与坑位清单

### 8.9.1 遍历时删除元素（最高频）

❌ 范围 for 里直接删——当前元素被删、迭代器失效：

```cpp
for (auto &[k, v] : mp)
    if (v == 0) mp.erase(k);      // ❌
```

✅ 用**迭代器版 erase 的返回值**（返回"下一个位置"）：

```cpp
for (auto it = mp.begin(); it != mp.end(); ) {
    if (it->second == 0) it = mp.erase(it);   // 删除；it 自动落到下一个
    else ++it;                                // 没删才手动前进
}
```

注意 `for` 的第三格是空的——"前进"恰好由 erase 返回值或 `else` 负责一次。set 同理：`if (*it < 0) it = s.erase(it);`。更完整的迭代器失效专题见第 13 讲。

### 8.9.2 map 的 key 不可变

key 参与排序，改了就破坏有序性，所以标准库焊死了它：`it->first = "abc";` ❌ 编译错误（first 是 const）；`it->second = 42;` ✅ value 随便改。改 key 只能**删旧插新**：`int v = it->second; mp.erase(it); mp["abc"] = v;`。`set` 元素同理（`*it = 5;` ❌）。**在 set 里"修改"一个值 = 删旧 + 插新。**

### 8.9.3 自定义类型作 key：得自带排序规则（呼应第 03 讲）

容器会问"两个 Node 怎么比大小"——用 `operator<` 回答（模板见第 03 讲）：

```cpp
struct Node {
    int x, y;
    bool operator<(const Node &o) const {
        if (x != o.x) return x < o.x;   // 第一关键字
        return y < o.y;                 // 第二关键字
    }
};

set<Node> s;        // ✅ 有了 operator< 就能用
map<Node, int> mp;  // ✅ 也可以
```

- `operator<` 必须满足**严格弱序（strict weak ordering）**：`a < a` 为假、`a < b` 与 `b < a` 不同时为真。按第 03 讲"多关键字 if 链"写就天然满足；写成 `return x <= o.x;` 会违反规则，容器行为可能错乱。
- `pair<int, int>` 不需要任何额外工作；自定义 struct 进 unordered 容器反而要自定义哈希 + `==`，竞赛里直接换 `set / map`。

### 8.9.4 顺带一提：multiset

要存重复元素用 `multiset`；注意它的 `erase(x)` 会**删光所有**等于 x 的元素，只删一个要 `erase(ms.find(x))`。

### 本讲坑位清单

| # | 坑 | 正确做法 |
|---|---|---|
| 1 | 用 `mp[x] == 0` 判断 key 存在性 | `mp.count(x)` 或 `mp.find(x) != mp.end()` |
| 2 | 遍历中用 `mp[新key]`（边遍历边插入） | 遍历中只 find；新键先记录、统一插 |
| 3 | const map 上用 `mp[x]` 编译报错 | `.at(x)` 或 `.find(x)` |
| 4 | 范围 for 里 `mp.erase(k)` / `s.erase(x)` | 显式迭代器循环：`it = mp.erase(it);` |
| 5 | 想改 key：`it->first = ...` | 先 erase 再 insert |
| 6 | 对 set 用 `lower_bound(s.begin(), s.end(), x)` → O(n) 超时 | 成员版 `s.lower_bound(x)` |
| 7 | 找前驱忘了判 `it == s.begin()` | 退格前先判边界，否则未定义行为 |
| 8 | unordered_* 在 CF 被 hack 卡成 O(n²) | 默认用 map/set；要用就配自定义随机哈希 + reserve |
| 9 | 依赖 unordered_* 的遍历顺序 | 要顺序就换 map/set |
| 10 | 自定义类型没写 `operator<` 就塞进 set/map | 按第 03 讲模板补上（严格弱序） |
| 11 | 值域小的整数计数也上 map | 直接开数组 `cnt[x]` |
| 12 | multiset 里 `erase(x)` 想删一个却全删了 | `erase(ms.find(x))` |
| 13 | 本机 GCC 8.1 用 `-std=c++17` + 万能头报 `<filesystem>` | 升级 MinGW；或默认标准 + `p.first/p.second`（第 04 讲） |

---

## 8.10 练习

> 全部手敲，不许复制粘贴。做完发我批改。

**练习 1（set 入门）** 输入 n 个整数（可能重复）：第一行输出**不同整数的个数**，第二行按升序输出这些不同的整数。提示：`s.insert(x)` 自动去重排序；`s.size()` 就是个数。

**练习 2（map 计数）** 输入 n 个只含小写字母的单词，输出每个不同单词及出现次数，按**字典序**（每行 `单词 次数`）。提示：`cnt[s]++`；map 按 key 升序遍历天然是字典序。

**练习 3（前驱与后继）** 集合初始为空，处理 q 次操作（每行 `op x`）：`1 x` 插入；`2 x` 删除（不存在忽略）；`3 x` 输出 **≥ x 的最小值**；`4 x` 输出 **< x 的最大值**；不存在输出 -1。提示：操作 3 = `lower_bound(x)`；操作 4 = `lower_bound(x)` 退一格（先判 `begin` 边界）。做完想想：求"≤ x 的最大值"用 `upper_bound` 怎么写？

**练习 4（map 应用）** 输入 n 条"姓名 分数"记录（姓名全小写，分数 0~100，同一人可多次出现）：每人只留**最高分**，最后按姓名字典序输出 `姓名 最高分`。提示：先想"第一次出现"怎么判——用 `count`，或先赋值再 `max`。另想想：分数都 ≥ 0 时，`mp[name] = max(mp[name], score);` 一行为什么也行？（回 8.4 看 `mp[name]` 的初值。）

**练习 5（找 bug，思考题）** 下面两段各有问题，指出错误、说明原因并改正：

```cpp
// 片段 A：想删掉所有"出现次数为 0"的键
for (auto &[k, v] : mp)
    if (v == 0) mp.erase(k);
```
```cpp
// 片段 B：查询 x 有没有出现过（mp 里存着一些数）
if (mp[x] == 0) cout << "没出现过\n";
else cout << "出现过 " << mp[x] << " 次\n";
```

提示：A 想"边遍历边删"；B 虽然输出看着没错，但后台悄悄发生了一件事——想想 q 次查询全部 miss 之后，`mp.size()` 和遍历结果会变成什么样。
