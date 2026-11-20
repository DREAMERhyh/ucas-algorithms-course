# 05 · string：告别 char[]

> **本讲目标**：认识你的第一个 STL 容器 `std::string`——会定义、会输入输出、会查常用成员函数，会与数字互转、与 `algorithm` 配合，并避开所有经典坑。
> **预计学习时间**：1.5~2 小时（含练习）
> **重要性**：★★★★★（从此字符串题不用再数着下标开数组了）

---

## 5.1 为什么 string 是必学的第一个 STL

STL（标准模板库，Standard Template Library）是 C++ 标准库里的一整套"现成数据结构 + 算法"。你要学的第一个不是 vector 也不是 sort，而是 `string`——因为 C 里最烦的字符串处理，它一上来全解决了。

先回忆 C 的 `char[]` 三大痛点：

### 痛点 1：大小固定——开多大要"猜"

```c
char s[100005];      /* 题目说长度最多 1e5，你得自己算 +5 防越界 */
char t[100005];      /* 每来一个字符串都要配套开一个数组 */
```

- 开小了 → 越界写坏内存；开大了 → 白占空间（多字符串题里经常开几十个数组）
- 复制必须先 `strcpy(t, s);`，且保证 `t` 装得下

### 痛点 2：不能用 `=` 赋值，也不能用 `==` 比较

```c
char a[10] = "hello", b[10] = "world";
b = a;                        /* ❌ 编译错误：数组名不能整体赋值 */
if (a == b) { }               /* ❌ 比的是两个数组的首地址，永远为假 */
if (strcmp(a, b) == 0) { }    /* ✅ 只能这样，但 strcmp 返回 0 才是相等，容易记反 */
```

### 痛点 3：库函数难记、易错

```c
strlen(s)          /* ✅ 但每次从头扫到 '\0'，是 O(n)；写进 for 条件就变成 O(n²) */
strcat(dst, src)   /* ✅ 但 dst 剩余空间不够就越界 */
strstr(s, t)       /* ✅ 但返回的是指针，得 if (p != NULL) 判空才知道找没找到 */
```

### C++ 的答案：`string`

```cpp
string a = "hello", b = "world";
b = a;                       // ✅ 直接赋值（内容整体复制）
if (a == b) { }              // ✅ 直接比内容
cout << a.size() << '\n';    // ✅ O(1) 求长度
```

同一件事，两种写法对照（这张表就是本讲的"总目录"）：

| 想做的事 | C（char[]） | C++（string） |
|---|---|---|
| 声明 | `char s[100005];` | `string s;` |
| 赋初值 | `strcpy(s, "hi");` | `string s = "hi";` |
| 复制 | `strcpy(b, a);` | `b = a;` |
| 比较相等 | `strcmp(a, b) == 0` | `a == b` |
| 求长度 | `strlen(s)`（O(n)） | `s.size()`（O(1)） |
| 拼接 | `strcat(a, b);` | `a += b;` |
| 取子串 | 手写循环 | `s.substr(pos, len)` |
| 查子串 | `strstr(s, t)` 返回指针 | `s.find(t)` 返回下标 |
| 读一个词 | `scanf("%s", buf);` | `cin >> s;`（见第 01 讲） |
| 读一整行 | `fgets(buf, n, stdin);` | `getline(cin, s);` |
| 输出 | `printf("%s", buf);` | `cout << s;` |

✅ 记住一句话：**凡是 C 里需要"手动数组 + 库函数"的字符串操作，string 里几乎都变成了一句自然代码。**

## 5.2 定义、初始化与输入输出

### 常用初始化（前四种背下来，后两种认识即可）

```cpp
string s;                 // 空串 ""
string s1 = "hello";      // 最常用：直接给内容
string s2("hello");       // 同上，写法不同
string s3 = s1;           // 复制（深拷贝：之后改 s3 不会影响 s1）
string s4(5, 'a');        // "aaaaa"：（个数, 字符）
string s5(s1, 2);         // "llo"：从下标 2 开始到结尾
string s6(s1, 1, 3);      // "ell"：从下标 1 开始，取 3 个
```

⚠️ `string s4(5, 'a')` 圆括号里是"**个数, 字符**"，别和 `string s7(65)`（65 个 '\0'）混为一谈。

### 输入输出（与 char[] 的差异）

```cpp
string s;
cin >> s;              // 读一个"单词"：遇空格 / 换行 / Tab 停（等价 scanf("%s")）
getline(cin, s);       // 读一整行（可含空格），行末的换行符会被丢掉
cout << s << '\n';     // 直接输出，不用管长度
```

| 操作 | C（char[]） | C++（string） | 备注 |
|---|---|---|---|
| 读一个不含空格的词 | `scanf("%s", buf);` | `cin >> s;` | string 版长度自动管理，不会越界 |
| 读一整行 | `fgets(buf, n, stdin);` | `getline(cin, s);` | fgets 会把 `'\n'` 留在串里，getline 不会 |
| 输出 | `printf("%s", buf);` | `cout << s;` | printf 打印 string 要写 `s.c_str()`（见 5.3） |

✅ 两个最直观的升级：**长度不用你管**（读多长都安全）；**遇空格停**（含空格的整行必须用 `getline`）。

```cpp
// 场景 A：输入为一行 "hello world"
string a, b;
cin >> a >> b;             // a = "hello", b = "world"（按词读）
```

```cpp
// 场景 B：输入为一行 "hello world"
string line;
getline(cin, line);        // line = "hello world"（空格保留，按行读）
```

⚠️ `cin >>` 与 `getline` 混用有一个必踩的坑——留到 5.7 坑 2 专门讲。

## 5.3 常用成员函数速查表（本节是核心）

先过一遍表，再逐个配例子。

| 成员函数 | 作用 | C 里的对应 | 复杂度 |
|---|---|---|---|
| `s.size()` / `s.length()` | 长度（两写法等价，推荐 `size`） | `strlen()`（O(n)） | **O(1)** |
| `s.empty()` | 是否为空 | `s[0] == '\0'` | O(1) |
| `s.clear()` | 清空 | `s[0] = '\0'` | O(n) |
| `s.substr(pos, len)` | 从 pos 起取 len 个字符 | 手写循环 | O(len) |
| `s.find(t)` | t 首次出现的下标 | `strstr()` 做指针差 | 最坏 O(n·m)，了解 |
| `s.rfind(t)` | t 最后一次出现的下标 | 手写循环 | 同上 |
| `s.push_back(c)` | 末尾追加一个字符 | `s[n] = c; s[n+1] = '\0';` | 均摊 O(1) |
| `s.pop_back()` | 删掉末尾一个字符 | `s[--n] = '\0';` | O(1) |
| `s.front()` / `s.back()` | 首 / 末字符 | `s[0]` / `s[n-1]` | O(1) |
| `s += t` | 拼接 | `strcat()` | 均摊 O(len(t)) |
| `s1 == s2`（还支持 `<` `>` 等） | 比较内容 | `strcmp()` 三态 | O(n) |
| `s.c_str()` | 转为 `const char*` | ——（本身就是） | O(1) |

### 长度 / 判空 / 清空

```cpp
string s = "Hello World";
cout << s.size() << '\n';    // 11
cout << s.empty() << '\n';   // 0（false）
s.clear();                   // s 变为 ""
```

### substr：取子串

```cpp
string s = "Hello World";         // 下标：H=0 e=1 l=2 ...
cout << s.substr(0, 5) << '\n';   // "Hello"
cout << s.substr(6) << '\n';      // "World"（省略 len = 取到结尾）
cout << s.substr(6, 100) << '\n'; // "World"（len 超长自动截到结尾）
```

⚠️ `substr` 返回的是**新字符串**（复制一份），原串不动。
⚠️ `pos` 超出范围会直接抛异常（如 `s.substr(100)`）——它和 `s[i]` 不检查边界的行为相反（见 5.7 坑 4）。

### find / rfind：查找（找不到返回 string::npos）

```cpp
string s = "abcabc";
cout << s.find("bc") << '\n';       // 1（首次出现）
cout << s.rfind("bc") << '\n';      // 4（最后一次）
if (s.find("xyz") == string::npos)
    cout << "不存在\n";
```

- `string::npos` 是"找不到"时的专用返回值，固定写法，比较时就用它。
- `find` 可以带第二个参数指定起始位置——**循环找所有出现位置的标准模板**：

```cpp
string s = "abcabcabc";
size_t pos = s.find("abc");
while (pos != string::npos) {
    cout << pos << ' ';               // 0 3 6
    pos = s.find("abc", pos + 1);     // 从 pos+1 继续往后找
}
```

> `size_t` 是"无符号整数"类型，当普通下标用即可；它和 `int` 的坑见 5.7 坑 3。

### push_back / pop_back / front / back：当字符栈用

```cpp
string s = "ab";
s.push_back('c');    // "abc"（末尾追加；尾部增删 O(1)，见第 09 讲）
s += 'd';            // "abcd"（单字符也能 +=）
s += "ef";           // "abcdef"（整串拼接）
s.pop_back();        // "abcde"（删掉末尾一个字符）
cout << s.front() << ' ' << s.back() << '\n';   // a e
```

### == 比较与字典序

```cpp
string a = "apple", b = "banana";
cout << (a == b) << '\n';    // 0
cout << (a < b) << '\n';     // 1（字典序在前）
```

- 字典序 = 逐字符比 ASCII：'a'(97) < 'b'(98)，一旦分出大小就结束；若一个是另一个的前缀，短的更小（"ab" < "abc"）。
- ⚠️ 大写字母 ASCII 全部小于小写字母（'A'=65 < 'a'=97），所以 "Apple" 排在 "apple" 前面。

### c_str()：string 与 C 函数之间的"桥"

```cpp
string s = "hello";
printf("%s\n", s.c_str());   // ✅ 给 printf / fopen / atoi 等 C 函数用，必须先 .c_str()
printf("%s\n", s);           // ❌ 编译能过（GCC 默认不报错、-Wall 仅警告）——运行时把 string 当 char* 读，乱码/崩溃（未定义行为）
```

✅ 原则：**平时一律 `cout << s`，只有必须调 C 函数时才写 `s.c_str()`**（第 12 讲会遇到个别只能用 C 函数的场合）。

## 5.4 遍历：下标法与范围 for

```cpp
string s = "hello";

// 方式一：下标遍历（和 C 数组一模一样的思路）
for (int i = 0; i < (int)s.size(); i++)
    cout << s[i];

// 方式二：范围 for（C++11 起，见第 04 讲）——更推荐
for (char c : s)
    cout << c;
```

| 遍历方式 | 写法 | 能否修改元素 | 适用场景 |
|---|---|---|---|
| 下标 | `for (int i = 0; i < (int)s.size(); i++)` | `s[i] = 'x';` 可以 | 需要下标（分奇偶、和相邻字符比较等） |
| 范围 for（值拷贝） | `for (char c : s)` | ❌ 改 `c` 不影响 s | 只读扫描 |
| 范围 for（引用） | `for (char &c : s)` | ✅ 改 `c` 就是改 s | 原地修改每个字符 |

```cpp
string s = "hello";
for (char &c : s)
    c = toupper(c);       // 全部变大写（toupper 在 <cctype>，万能头已包含，见第 12 讲）
cout << s << '\n';        // HELLO
```

- 末尾的 `&` 表示**引用**（见第 02 讲）：`char c` 是拷贝一份字符，改它没用；`char &c` 才是"操作原字符"（用下标 `s[i]` 改也一样）。

✅ 结论：**只读用 `for (char c : s)`，要改用 `for (char &c : s)`**，这两行覆盖 90% 的字符扫描场景。

## 5.5 与数字互转：to_string 与 stoi 家族

这是 char[] 时代最烦的事情之一（`sprintf` + `atoi` 配着用），string 里有现成的。

### 数字 → 字符串：`to_string`

```cpp
int n = 12345;
string s = to_string(n);        // "12345"

long long m = 123456789012LL;
string t = to_string(m);        // "123456789012"

double x = 3.5;
string u = to_string(x);        // "3.500000" ⚠️ 默认保留 6 位小数
cout << to_string('A') << '\n'; // "65"（char 会按整数转，别用它"转字符"）
```

### 字符串 → 数字：`stoi` / `stoll` / `stod`

```cpp
string s = "123";
int a = stoi(s);                         // 123
long long b = stoll("99824435399824");   // 99824435399824
double c = stod("3.14");                 // 3.14
```

命名规律：**st + o + 类型**——`stoi` = string to **i**nt，`stoll` = string to **l**ong **l**ong，`stod` = string to **d**ouble（还有 stol / stoul / stof 等一族）。

| 方向 | C 的写法 | C++ 的写法 |
|---|---|---|
| int → 串 | `sprintf(buf, "%d", n);` | `to_string(n)` |
| long long → 串 | `sprintf(buf, "%lld", n);` | `to_string(n)` |
| double → 串 | `sprintf(buf, "%f", x);` | `to_string(x)`（注意 6 位小数） |
| 串 → int | `atoi(s)` / `sscanf(s, "%d", &x)` | `stoi(s)` |
| 串 → long long | `atoll(s)` / `sscanf(s, "%lld", &x)` | `stoll(s)` |
| 串 → double | `atof(s)` / `sscanf(s, "%lf", &x)` | `stod(s)` |

细节（了解）：

- `stoi` 从开头解析，**遇到非数字字符就停**：`stoi("12abc")` → 12；但开头就不是数字（`stoi("abc")`）会抛异常——竞赛数据通常规范，不慌。
- 要转的串超出 `int` 范围时必须用 `stoll`，否则抛异常。

- 典型用法：数字逐位处理（数位统计、回文数）先 `to_string` 成串再用循环；超过 long long 的大数用 string 存（算法阶段再说）。

## 5.6 与 algorithm 配合：reverse / sort / count

`string` 和其他容器一样，用"**迭代器（iterator）**"来操作。先建立概念：

- 迭代器是"**容器里的广义指针**"：`s.begin()` 指向第 0 个字符，`s.end()` 指向**最后一个字符的后一个位置**（不指向任何真实字符）。
- 用迭代器表示的区间是**左闭右开** `[begin, end)`：含 begin、不含 end。这条规则所有 STL 容器统一（第 06 讲讲 vector 时会再出现，第 07 讲讲 sort 时会解释它和数组指针的关系）。

```cpp
string s = "hello";
reverse(s.begin(), s.end());                 // "olleh"（原地反转）
sort(s.begin(), s.end());                    // "ehllo"（按 ASCII 升序）
sort(s.begin(), s.end(), greater<char>());   // "ollhe"（降序）
int cnt = count(s.begin(), s.end(), 'l');    // 2（数某个字符出现几次）
```

- `reverse`：回文判断、大数加法的必备前半步；
- `sort` 对 string 排序 = 按字符 ASCII 升序，配合 `greater<char>()` 降序（第 07 讲细讲排序）；
- `count`：数出现次数。要统计**每种**字符各出现几次，配合数组或 map（第 08 讲）。

完整小例子：

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
int main() {
    string s = "competitive";
    reverse(s.begin(), s.end());
    cout << s << '\n';                               // evititepmoc
    cout << count(s.begin(), s.end(), 't') << '\n';  // 2
    return 0;
}
```

## 5.7 常见坑（考试和上机都会遇到）

### 坑 1：`cin >> s` 遇空格就停

```cpp
string s;
cin >> s;          // 输入: hello world
                   // 结果: s == "hello"！"world" 还留在输入缓冲区里
```

这是**特性不是 bug**（和 `scanf("%s")` 一致）。要读含空格的整行：

```cpp
string line;
getline(cin, line);   // "hello world"
```

### 坑 2：`getline` 与 `cin >>` 混用（最经典的坑，没有之一）

```cpp
int n;
string s;
cin >> n;             // 输入行: 3
getline(cin, s);      // ❌ s 直接变成空串！
```

原因：`cin >> n` 读完数字 `3` 就停下，**换行符 `'\n'` 还留在缓冲区**；`getline` 一上场正好遇到这个 `'\n'`，就认为"这一行读完了"，于是读到空串。

正确做法——夹一行 `cin.ignore();` 把它吃掉：

```cpp
cin >> n;
cin.ignore();         // 吃掉残留的 1 个字符（正好是 '\n'）
getline(cin, s);      // ✅ 现在读到的是真正的下一行
```

> 备选：`getline(cin >> ws, s);` 跳过前导空白；`cin.ignore(1000, '\n')` 可吃掉整行残留（了解）。

### 坑 3：`s.size()` 返回的是无符号数（标注：了解）

```cpp
for (int j = 0; j < s.size(); j++) { }   // ⚠️ 有符号/无符号比较警告（不致命）
```

真正的危险在减法：

```cpp
string s = "";                        // 空串
cout << s.size() - 1 << '\n';         // ❌ 不是 -1！是 18446744073709551615（2^64-1）
```

原因：`size()` 的返回类型是**无符号整数 `size_t`**，无符号数做减法，0−1 会"回绕"成一个天文数字。

- 防御写法：**先转 int 再运算**——`int n = s.size();`，之后 `n - 1` 就正常了；
- 循环条件统一写 `for (int i = 0; i < (int)s.size(); i++)`，把警告消灭在源头。

### 坑 4：下标越界**不检查**

```cpp
string s = "abc";
cout << s[10] << '\n';    // ❌ 编译通过、运行不报错，输出的是垃圾内存内容（未定义行为）
s[10] = 'x';              // ❌ 更狠：写坏内存，程序可能当场崩溃
```

- `s[i]` 和数组一样**不做边界检查**；想检查得用 `s.at(i)`（越界抛异常）——竞赛里几乎不用。
- **最常见的导火索**：`find` 返回 `npos`（一个巨大的无符号数）后，顺手拿去当下标：

```cpp
size_t p = s.find("x");
if (p != string::npos)        // ✅ 用之前必须先判断
    cout << s[p] << '\n';
```

### 坑 5（附加）：两个字符串字面量不能直接相加

```cpp
string s1 = "abc" + "def";    // ❌ 编译错误（两个 const char[] 相加 = 指针相加）
string a = "abc";
string s2 = a + "def";        // ✅ 至少一边是 string 变量
```

## 5.8 本讲坑位清单

| # | 坑 | 正确做法 |
|---|---|---|
| 1 | `cin >> s` 想读一句却只读到第一个词 | 含空格整行用 `getline(cin, s)` |
| 2 | `cin >> n` 后紧跟 `getline` 读到空串 | 中间加 `cin.ignore();` |
| 3 | 空串上算 `s.size() - 1` 得到 2^64-1 | 先 `int n = s.size();` 再运算 |
| 4 | `s[i]` 越界不报错、写坏内存 | `find` 的结果先与 `string::npos` 比较再当下标 |
| 5 | `"abc" + "def"` 编译错误 | 至少一边是 `string` 变量 |
| 6 | `printf("%s", s);` 编译能过、运行乱码（把 string 当 char* 用） | `printf("%s", s.c_str());` 或改用 `cout` |
| 7 | `for (char c : s) c = ...;` 修改无效 | 要改内容用 `for (char &c : s)` |

## 5.9 练习

> 要求全部手敲，不许复制粘贴。做完发给我批改。

**练习 1（热身）**
读入一个不含空格的字符串 `s`，输出三行：长度、首字符、末字符。
（提示：`size` / `front` / `back`。）

**练习 2（整行 + 反转 + 修改）**
读入一整行（可能含空格）。
先输出它**反转后**的结果（提示：先 `string t = s;` 复制一份再 `reverse(t.begin(), t.end())`，否则原串会被改掉）；
再输出把原串里所有字符 `'a'` 替换成 `'b'` 后的结果（提示：下标或 `char &c` 范围 for）。

**练习 3（find 循环）**
读入两个不含空格的字符串 `s` 和 `t`。
输出 `t` 在 `s` 中首次出现的下标（找不到输出 `-1`）；
进阶：再输出 `t` 在 `s` 中出现的总次数。
（提示：`s.find(t)`、`s.find(t, pos + 1)`、`string::npos`；注意 `npos` 打印出来不是 -1，要手动转成题目要求的 -1。）

**练习 4（数字 ↔ 字符串）**
读入一个非负整数 `n`（0 ≤ n ≤ 10^9），输出它的二进制表示（只含 0 和 1）。
（提示：除二取余——`n % 2` 是最低位，每次把余数 `push_back` 进 string，最后整体 `reverse`；别忘了 `n == 0` 要特判输出 "0"。）

**练习 5（综合，选做）**
读入一行英文（单词之间恰好一个空格，无多余空格），把**每个单词内部**字母反转后原位输出。
例：输入 `hello world`，输出 `olleh dlrow`。
（提示：用 `size_t end = s.find(' ', start);` 找下一个空格，取 `s.substr(start, end - start)` 得到单词并 `reverse`；注意处理**最后一个单词后面没有空格**的情况——那时 `find` 返回 `npos`，要把 `end` 修正为 `s.size()`。）
