# ICPC / CCPC 现场赛环境与评测机制调研报告

> **调研日期**：2026-10-01
> **数据来源**：ICPC 官方规则与文档、各赛站官方指南（横滨/香港/日本）、CCPC 官网、评测系统官方文档（DOMjudge / Hydro）、历年选手实地记录
> **⚠️ 核心提示**：各赛站环境差异极大，且 2026-27 赛季多数中国赛站尚未发布环境说明。本报告用于建立"预期范围"和备赛方向，**一切以当站最新《参赛手册/秩序册》为准**。
> **用途**：团队赛前学习与准备（可直接打印）

---

## 0. 结论速览（TL;DR）

| 问题 | 结论 |
|---|---|
| 机器系统？ | 绝大多数为 **Ubuntu**（英文界面）；个别赛站有差异 |
| 怎么编译运行？ | **终端手敲**：`g++ a.cpp -o a -std=gnu++20 -O2 -static` → `./a` |
| C++ 标准？ | 主流 **gnu++20**（WF/NAC/横滨/香港）；Hydro 2026 镜像为 gnu++23；CCPC 老赛站曾用 gnu++14。**不要假设 C++17**（但 C++17 代码在 C++20 下均可编译） |
| 有 IDE 吗？ | 有：VS Code / Code::Blocks / Geany / CLion / vim / emacs 等，但**入口常不显眼、插件情况不保证** |
| 有调试器吗？ | 官方镜像自带 gdb / valgrind，但**不保证在比赛机可用**（有赛站出过故障） |
| 能带纸质资料吗？ | **中国赛站普遍允许**；ICPC WF 反而禁纸质（只给 3 份 TRD）；CCPC 规则允许，个别站执行口径不一 |
| 打印代码？ | 普遍提供（打印代码静态排查是公认的主要调试手段） |
| 能带键鼠/外设吗？ | ❌ **不能**（CCPC 明文列为作弊；ICPC WF 明禁一切自带外设） |
| 能上网/带手机？ | ❌ 不能；WF 明确"无 root、无互联网"，禁止一切电子设备 |
| 能用 AI 工具吗？ | ❌ 明确禁止（2026 CCPC 点名：LLM / 智能补全 / 程序智能分析工具） |

---

## 1. ICPC 世界总决赛（WF2026 · 迪拜）

### 1.1 比赛规则要点

- 时间地点：**2026-11-15~20，迪拜**；
- 每队提供 1 台电脑，所有队伍设备等价（"Each team will be provided with one computer"）；
- 语言：Java、C、C++、Kotlin、Python3；比赛时长 5 小时；
- 排名：解题数 > 总用时 > 最后 AC 时刻；首次 AC 前每次错误提交罚 20 分钟（**CE 不罚**）；
- 被拒提交只有四类反馈：CE / RTE / TLE / WA；
- **不得携带**：印刷材料、机读软件或数据、自带电脑/终端/计算器/电子设备；只有赛前登记检查并放工位的物品可用；
- 每队 3 份 Team Reference Document（TRD）。

> 来源：《2026 ICPC World Finals Rules - Dubai》（Version 24 June 2026，25 July 2026 地点更正）
> https://icpc.global/worldfinals/rules

### 1.2 官方编程环境（逐项清单）

| 项目 | 内容 |
|---|---|
| 工作站 | 每队 1 台共享工作站 |
| 系统 | Ubuntu 24.04.03 LTS (64-bit, Xfce) |
| 编辑器 | vi/vim、gvim、emacs、gedit、geany、kate |
| IDE | Eclipse 4.33.0、IntelliJ IDEA CE 2024.2.3、CLion 2024.2.2、PyCharm CE 2024.2.3、Code::Blocks 20.03、**VS Code 1.93.1**（所有 IDE 内置 AI 工具被禁用） |
| C/C++ | **gcc/g++ 13.2.0**，编译参数 **`-x c++ -g -O2 -std=gnu++20 -static`** |
| 其他语言 | Java OpenJDK 21.0.4、PyPy3 7.3.15 / Python 3.9.18、Kotlin 1.9.24 |
| 提交系统 | PC² CCS |
| 参考材料 | 仅 JDK JavaDocs、C++ STL docs、PC² Team Guide 等 |

> ⚠️ 页面自注 "plans subject to change"；且**环境页文字与其官方镜像的软件版本不一致**（镜像更新），以现场为准。
> 来源：https://docs.icpc.global/worldfinals-programming-environment/ ；https://icpc.global/worldfinals/programming-environment

### 1.3 官方明文"不提供 / 不允许"

- **无 root 权限、无互联网连接**（"your machine ... will NOT have root access or an Internet connection"）；
- **不得自带一切外设**（"teams may not substitute keyboards or other peripherals"）；
- 所有 IDE 内置 **AI 工具禁用**；
- 官方提醒：自建练习镜像时用到的 sudo / 联网权限在现场都没有。

> 来源：https://docs.icpc.global/worldfinals-programming-environment/（引文逐字核对）

### 1.4 官方比赛镜像（可下载，自带调试器）

官方公开了完整比赛镜像（约 7.7 GiB，Ubuntu 24.04.3）及 apt 包清单：

- **含 gdb 15.0.50、strace 6.8、valgrind 3.22.0**、geany-debugger/scope 插件；
- VS Code 1.105.1、CLion 2025.2.1、IntelliJ IDEA CE 2025.2.1、PyCharm 2025.2.1.1；
- OpenJDK 21.0.8、Python 3.12.3、GCC 13.3.0/14.2.0 等。

> 即：**官方环境是带调试工具的**（与"现场没有调试"的传言不符），但镜像版本比环境页文字新，报名以现场为准。
> 来源：https://image.icpc.global/wf2026/filesystem.manifest.amd64.txt ；https://image.icpc.global/wf2026/ImageBuildInstructions.html

---

## 2. 评测机制（ICPC 系）

### 2.1 官方编译命令（固定、与评测机一致）

```
C++:  g++ -x c++ -g -O2 -std=gnu++20 -static
C:    gcc -x c -g -O2 -std=gnu11 -static
```

本地练习脚本：ICPC 提供 `compileg++` / `run` 等脚本（不含沙箱限时限额）。

### 2.2 判题限制（TechNotes）

- 标准输入输出；**stderr 可打印、不计入判题**；
- 沙箱运行、绑定单 CPU；默认 **2GB 内存**（含解释器运行时）；
- **提交源码总量上限 256KB**；
- 样例数据在 `~/Desktop/samps`；赛前机器重置。

> 来源：ICPC TechNotes（NAC 版 2025-04-12；EUC 版 2025-02-08）
> https://image.icpc.global/wf2026/doc/TechNotes.pdf

### 2.3 判题细则（ICPC 日本 2025，最详尽）

- 总内存 2GB（所有语言一致）；**C/C++ 栈不单独限制但受总内存约束**；
- 提交须 UTF-8、总量 ≤256KB；编译 ≤30 秒 / 2GB；**stdout 上限 8MB**；
- **禁止文件读写**（触发即 RUN-ERROR）；程序必须以退出码 0 结束；
- Python 仅语法错误算 CE，运行期错误算 RUN-ERROR 且计罚时。

### 2.4 判题备注（WF2024）

- 没有 Presentation Error / Format Error——**格式错误直接 WA**；
- 合理多余空白可接受；浮点按题面容差接受；**大小写一般不敏感**（除非题面指明）；
- 编译错误不计罚时；程序可能被跑多个输入文件（TLE 与 WA 都可能成为判罚）。

> 来源：《2024 Judging Notes》 https://docs.icpc.global/wp-content/uploads/2024/08/2024-JudgingNotes.pdf

---

## 3. 评测系统（各站不统一）

| 系统 | 使用情况 |
|---|---|
| **DOMjudge** | 开源；WF 22-23、NAC 2024、横滨 2025、香港 2025 使用；中国区域赛常见 Hydro 部署的 DOMjudge。默认编译：`g++ -x c++ -Wall -O2 -static -pipe`（自带 -O2/-static，默认无 -std=/-g）；CE 默认不计罚时；判定类型 CORRECT/CE/TLE/RUN-ERROR/NO-OUTPUT/OUTPUT-LIMIT/WA/TOO-LATE |
| **PC²** | WF2026、NAC 2025 使用；命令行 `pc2submit` + WTI 网页界面；AutoJudging 先标 Preliminary 后人工 Final |
| **Hydro Contest OS** | 东亚区区域赛技术支持方（2026-27 计划用于"部分 ICPC 亚洲东部区域赛"）；镜像基于 WF 环境定制：Ubuntu 24.04.5 + GCC 14.2.0（**C++ 默认 -std=gnu++23**）+ VS Code 1.114 + CLion/IDEA 2025.2.x；AI 插件禁用；ISO 与包清单公开 |
| **PTA / CCPCOJ / 其他** | CCPC 各站混用（2021 广州=PTA、2024 济南=CCPCOJ、2025-26 网络赛=PTA） |

> **重点**："ICPC 和 CCPC 用同一套评测系统"不成立；"评测机一定是 C++17"也不成立。应以当站技术说明为准。
> 来源：https://www.domjudge.org/docs/manual/9.0/team.html ；https://contest.hydro.ac/zh/contest-os/ ；CCPC 官网各站文档

---

## 4. 中国赛站实际情况（历年选手记录汇总）

以下为**多来源一致的选手实地记录**（非官方承诺，供建立预期）：

1. **系统**：现场赛机以 Ubuntu 为主、英文界面（2023 CCPC 深圳、2024 CCPC 长春、2024 ICPC 上海、2025 吉林/河南、2026 深圳等）；习惯 Windows + Dev-C++ 的选手会明显不适应。
2. **编辑器/IDE**：VS Code / Code::Blocks / Geany 等有提供，但 **VS Code 入口常不在显眼处**（2024 上海"找了半天问志愿者才知道点左上角"；2025 郑州"找了半天没找到"；2026 深圳"工具都更新到了左下角，好些队伍没找到"）；流畅度因站而异（有站"电脑好卡"、有站"VSCode 掉帧"）。
3. **打印代码**：普遍提供打印服务，**WA/RE 后打印代码静态排查是主流调试手段**（多站记录：2024 上海/大连、2024 EC Final、2025 浙江/沈阳、2026 深圳）。
4. **热身赛的意义**：热身赛评测/网络容易出问题（排队、pending、打印系统崩溃等），组织方通常正式赛前修复——**热身赛的真正用途是暴露问题 + 测速 + 熟悉提交链路**，不是算分。
5. **外设**：键盘手感/布局不适应、键鼠故障常见，靠志愿者更换；**对键鼠敏感的要有心理准备，但不能自带**（见差异表）。
6. **纸质板子**：选手普遍自行打印模板/板子带入场（2025 沈阳 56 页、2024 EC Final 打印店等）。

---

## 5. CCPC 专题

### 5.1 基本规则（2026-03-01 生效）

- 5 小时；上机编程、实时评测、实时排名；每队共用 1 台计算机；
- 竞赛语言"至少支持 C、C++、Java 三种"；
- 每次错误提交罚 20 分钟（**原文未提 CE 豁免**，与 ICPC WF 明文 CE 不计罚不同）；
- 最后一小时封榜；**可带纸质资料**，禁带任何电子设备与通讯工具，须用承办方键鼠；
- 全文未列 IDE/软件清单，未点名评测系统。

> 来源：https://ccpc.io/post/376

### 5.2 违规与处罚规定（纪律红线）⭐

明确列为**作弊**的行为包括：

- 携带未被许可的电子设备（电子词典/通讯工具/U盘/耳机）；
- **线下比赛时使用自带键盘鼠标**；
- 使用未被许可的软件、电子翻译、访问未被许可的网站、打开未被许可的电子文档；
- 拒绝监考检查、擅自关闭监控。

处罚：通报、取消成绩、取消当年/下一年度资格等。规则**未给出"许可软件白名单"**（清单外可理解为未许可）。

> 来源：https://ccpc.io/api/archive/375（2026-03-01 生效）

### 5.3 现场赛方案（环境总纲）

- 每队相同规格比赛计算机（组委会定参数）；
- 每台须装 **Ubuntu 22.04** 与"组委会指定的比赛支持软件和浏览器等"；
- "不允许安装或存有除编程环境自带帮助文档以外的其他技术类文档、代码或模板"；
- **官方只承诺"指定软件"，未公开逐项清单**——具体 IDE 名单只能等当站手册/秩序册。

> 来源：https://ccpc.io/post/308（2025-03-13）

### 5.4 网络赛对 AI 的禁令（逐年细化）

- 2025：笼统"禁止使用任何形式的人工智能（AI）辅助工具"；
- 2026：点名禁止"**任何达到或超出编程初学者水平的辅助功能——包括但不限于各类大语言模型（LLM）、非词典查询类的智能补全工具、程序智能分析工具等**"。

> 来源：http://ccpc.io/uploads/20260909/2026CCPC参赛手册20260828.pdf ；http://ccpc.io/uploads/20250916/[赛前公告]2025年CCPC网络预选赛.pdf

---

## 6. 赛站差异对照表（务必注意）

| 维度 | 差异情况 |
|---|---|
| **评测系统** | WF2026=PC²；WF 22-23/NAC 2024=DOMjudge；中国区域赛=Hydro/DOMjudge/PTA/CCPCOJ 混用 |
| **C++ 标准** | WF/NAC/横滨/香港=gnu++20；Hydro 2026=gnu++23；CCPC 2018=gnu++14；DOMjudge 默认不带 -std= |
| **IDE 清单** | 逐站不同：横滨/香港提供 VSCodium（非 VS Code 品牌）；Hydro 2026=VS Code 1.114；CCPC 现场赛不公开统一清单 |
| **纸质资料** | ICPC WF=禁纸质（3 份 TRD）；ICPC 区域赛=各站自定（NCNA/横滨/香港均允许大量纸质）；CCPC=允许，个别站执行不一 |
| **自带键鼠** | CCPC=明文作弊；ICPC WF=明禁；个别非 CCPC 体系赛事曾有自带记录——**别赌，按当站规定** |
| **CE 罚时** | ICPC WF=不罚；DOMjudge 默认不罚；CCPC 基本规则未提豁免 |
| **调试工具** | 官方镜像普遍自带 gdb/valgrind，但 2019 厦门曾 gdb 故障、2026 深圳有 CLion 配置问题——"一定有/一定没有"都不准确 |
| **操作系统** | 绝大多数 Ubuntu；2024 CCPC 北京站有 Windows 记录；CCPC 2020 疫情方案曾用 Windows+监考客户端 |
| **机器性能** | 选手实测 1.75e8~2e8 次简单运算/秒（2025 武汉、2024 EC Final）到官方云机不等 |
| **打印规则** | 香港 2025=单次≤5 页 A4；WF=printfile 由 runner 递送；个别站曾打印系统崩溃 |

---

## 7. 目前尚无官方明确说明的问题（截至 2026-10-01）

1. **2026-27 中国各 ICPC 区域赛**（西安、成都、武汉、南京、沈阳、上海、南昌等）当站实际软件/IDE 清单与评测系统——已发布的指南均不含环境信息；
2. **2026 CCPC 各现场赛**的机器配置、软件清单与评测系统——官网目前只有邀请函；
3. CCPC 是否存在统一的"许可软件白名单"；
4. 现场是否提供 Code Runner 或常用 VS Code 插件（无官方说明；选手记录矛盾）；
5. WF2026 实际比赛机的最终硬件型号（官方标注 To Be Determined）；
6. CCPC 对 CE 是否豁免罚时；
7. TRD 打印份数的最终执行口径（官方两处口径不一致）。

> **结论**：与其猜，不如**赛前读当站手册**，并在**热身赛**现场确认。

---

## 8. 备战建议（团队向）

1. **核心练"裸终端"能力**：在 Ubuntu 终端手敲 `g++` 编译（建议用与评测接近的 `-std=gnu++20 -O2 -static` 组合模拟）、`./a` 运行、`./a < in.txt` 喂输入、`↑` 复用命令。不要依赖任何 IDE 插件。
2. **练"无/弱调试器"工作流**：`cerr` 打印调试、**打印代码静态排查**（多站公认的主要手段）、小数据对拍、`assert`；有余力背几条 gdb 基础命令（官方镜像普遍自带，但不能全指望）。
3. **至少熟练两种编辑器/IDE**（如 VS Code + Code::Blocks/Geany，或 vim），并知道"工具可能在桌面左下角等不显眼处"。
4. **打印纸质模板/板子/讲义**（多数中国赛站允许纸质；ICPC WF 反而禁纸质——两种规则都了解）。
5. **热身赛必做三件事**：① 跑测速程序估算机器性能 ② 完整走一遍提交链路 ③ 找到编辑器/IDE 的位置并跑通编译命令。
6. **纪律红线**：不带电子设备、不用 AI 补全/LLM 工具、不自带键鼠；比赛电脑设置不得擅自修改。
7. **时效提醒**：不要用 2018/2021 年的资料推断今天（PC²、gnu++14、Ubuntu 16.04 等均已过时）；一切以当站最新通知为准。

---

## 9. 赛前 Checklist（打印版）

- [ ] 已读当站《参赛手册/秩序册》：OS、IDE 清单、评测系统、C++ 标准、打印规则、资料/键鼠政策
- [ ] 已打印纸质模板 + 板子 + 讲义（装订）
- [ ] 已熟悉 Ubuntu 最小操作：`ls` / `cd` / `cat` / `./a` / `↑` / 基础 vim
- [ ] 已在本地用 `-std=gnu++20 -O2` 模拟编译过一遍自己的板子
- [ ] 热身赛：测速 ✅ / 提交链路 ✅ / 找到 IDE ✅
- [ ] 纪律检查：无电子设备、无自带键鼠、无 AI 工具

---

## 附：完整来源列表

**ICPC 官方**
- 2026 ICPC World Finals Rules（Dubai）：https://icpc.global/worldfinals/rules
- ICPC WF 编程环境页：https://docs.icpc.global/worldfinals-programming-environment/ ；https://icpc.global/worldfinals/programming-environment
- WF2026 官方镜像清单：https://image.icpc.global/wf2026/filesystem.manifest.amd64.txt
- ICPC TechNotes（NAC 2025-04-12 / EUC 2025-02-08）：https://image.icpc.global/wf2026/doc/TechNotes.pdf
- 2024 Judging Notes：https://docs.icpc.global/wp-content/uploads/2024/08/2024-JudgingNotes.pdf
- ICPC Regional Rules 2026/27：https://icpc.global/regionals/rules
- ICPC 日本 2025 Judging Notes：https://storage.googleapis.com/files.icpc.jp/regional2025/judging-notes.pdf
- 横滨 2025 官方 Contest Information：https://icpc.jp/2025/docs/contest-information.pdf
- 香港 2025 官方 Guidance：https://cse.hkust.edu.hk/icpc2025/assets/pdf/guidance.pdf
- ICPC 亚洲 EC 网络赛 2025 手册：https://icpc.pku.edu.cn/docs/2025-08/e5fdf711ffd846f594d3e1517f008ae5.pdf

**评测系统官方**
- DOMjudge Team Manual 9.0：https://www.domjudge.org/docs/manual/9.0/team.html
- DOMjudge 默认比较器源码：https://github.com/DOMjudge/domjudge/blob/main/sql/files/defaultdata/compare/compare.cc
- Hydro Contest OS（2026-27 中国区域赛拟定环境）：https://contest.hydro.ac/zh/contest-os/
- ICPC CCS 规范：https://ccs-specs.icpc.io/

**CCPC 官方**
- CCPC 基本规则（2026-03-01 生效）：https://ccpc.io/post/376
- CCPC 违规与处罚规定：https://ccpc.io/api/archive/375
- CCPC 命题与裁判：https://ccpc.io/api/archive/370
- CCPC 现场赛方案：https://ccpc.io/post/308
- 2026 CCPC 网络赛参赛手册：http://ccpc.io/uploads/20260909/2026CCPC参赛手册20260828.pdf

**选手实地记录（多来源交叉）**
- 各年各站选手游记与总结（知乎/博客园/CSDN/Codeforces），覆盖 2019-2026 年 ICPC/CCPC 各赛站。

---

> 📌 **使用建议**：本报告建立"预期范围"，**不替代当站通知**。赛前请以当站《参赛手册》为准，并在热身赛现场逐项确认。
> 整理日期：2026-10-01
