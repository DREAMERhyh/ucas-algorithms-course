# -*- coding: utf-8 -*-
"""圆方树专题讲义 · 全套配图（Graphviz 渲染，输出到 ../图/）"""
import subprocess
import os

DOT = r'D:\Program Files\Graphviz\bin\dot.exe'
HERE = os.path.dirname(os.path.abspath(__file__))
OUTDIR = os.path.join(HERE, '..', '图')
os.makedirs(OUTDIR, exist_ok=True)

# 通用片段
CIRCLE = 'shape=circle, width=.62, fixedsize=true, penwidth=1.6'
BOX = 'shape=box, style="rounded,filled", fillcolor="#cfe6ff", width=.66, fixedsize=true, penwidth=1.6'
RED = 'color="#cc0000", fontcolor="#cc0000", penwidth=2.8'


def render(name: str, src: str) -> None:
    dp = os.path.join(HERE, name + '.dot')          # .dot 源文件放「图源」
    png = os.path.join(OUTDIR, name + '.png')       # 成品图放「图」
    svg = os.path.join(OUTDIR, name + '.svg')
    with open(dp, 'w', encoding='utf-8') as f:
        f.write(src)
    subprocess.run([DOT, '-Tpng', '-Gdpi=170', dp, '-o', png], check=True)
    subprocess.run([DOT, '-Tsvg', dp, '-o', svg], check=True)
    print('渲染完成:', name)


# ── 01 例题原图（三角形 + 尾巴）────────────────────────
render('01-例题原图', r'''
graph G {
  bgcolor="white";
  layout=neato;
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.68, fixedsize=true, penwidth=1.7];
  edge [penwidth=1.7];

  1 [pos="0,1.3!"];
  2 [pos="-1.05,0!"];
  3 [pos="0,0!"];
  4 [pos="1.45,0!"];

  1 -- 2; 2 -- 3; 3 -- 1;
  3 -- 4;
}
''')

# ── 02 点双分解（边染色 + 割点标红）────────────────────
render('02-点双分解', r'''
graph G {
  bgcolor="white";
  layout=neato;
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.68, fixedsize=true, penwidth=1.7];
  edge [penwidth=2.6];

  1 [pos="0,1.3!"];
  2 [pos="-1.05,0!"];
  3 [pos="0,0!", color="#cc0000", fontcolor="#cc0000", penwidth=3.0];
  4 [pos="1.45,0!"];

  1 -- 2 [color="#1e88e5"];
  2 -- 3 [color="#1e88e5"];
  3 -- 1 [color="#1e88e5"];
  3 -- 4 [color="#2e7d32"];

  label="蓝边 = 点双 A {1,2,3}　绿边 = 点双 B {3,4}\n红点 3 = 割点：同时属于两个点双";
  labelloc="b"; labeljust="c";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 03 圆方树（构造结果）──────────────────────────────
render('03-圆方树', r'''
digraph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.7, arrowhead=none];

  A [label="A", shape=box, style="rounded,filled", fillcolor="#cfe6ff",
     width=.7, fixedsize=true, penwidth=1.7];
  B [label="B", shape=box, style="rounded,filled", fillcolor="#cfe6ff",
     width=.7, fixedsize=true, penwidth=1.7];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=3.0,
     color="#cc0000", fontcolor="#cc0000"];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];

  A -> 1; A -> 2; A -> 3 [penwidth=1.7];
  B -> 3; B -> 4;

  { rank=same; 1; 2; 3; }

  label="方点 A = 点双 {1,2,3}　方点 B = 点双 {3,4}\n割点 3 连着两个方点（一眼可见！）";
  labelloc="b"; fontloc="s";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 04 链的例子（原图，割点标红）──────────────────────
render('04-链例子', r'''
graph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.68, fixedsize=true, penwidth=1.7];
  edge [penwidth=1.7];

  1 -- 2; 2 -- 3; 3 -- 4;

  2 [color="#cc0000", fontcolor="#cc0000", penwidth=3.0];
  3 [color="#cc0000", fontcolor="#cc0000", penwidth=3.0];

  label="链 1-2-3-4：每条边各自成一个点双；红色 2、3 是割点";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 05 链的圆方树（还是链！）──────────────────────────
render('05-链的圆方树', r'''
digraph G {
  bgcolor="white";
  rankdir=LR;
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.7, arrowhead=none];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  a [label="a", shape=box, style="rounded,filled", fillcolor="#cfe6ff",
     width=.6, fixedsize=true, penwidth=1.7];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=3.0,
     color="#cc0000", fontcolor="#cc0000"];
  b [label="b", shape=box, style="rounded,filled", fillcolor="#cfe6ff",
     width=.6, fixedsize=true, penwidth=1.7];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=3.0,
     color="#cc0000", fontcolor="#cc0000"];
  c [label="c", shape=box, style="rounded,filled", fillcolor="#cfe6ff",
     width=.6, fixedsize=true, penwidth=1.7];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];

  1 -> a -> 2 -> b -> 3 -> c -> 4;

  label="链的圆方树还是链：圆点—方点—圆点…交替";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 06 核心定理：s-t 路径高亮 ─────────────────────────
render('06-核心定理-路径高亮', r'''
digraph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.6, arrowhead=none];

  A [label="A", shape=box, style="rounded,filled", fillcolor="#ffe0b2",
     width=.7, fixedsize=true, penwidth=2.4, color="#e65100"];
  B [label="B", shape=box, style="rounded,filled", fillcolor="#ffe0b2",
     width=.7, fixedsize=true, penwidth=2.4, color="#e65100"];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=2.8,
     color="#cc0000", fontcolor="#cc0000"];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=1.6,
     fontcolor="#999999", color="#999999"];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=2.8,
     color="#cc0000", fontcolor="#cc0000"];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=2.8,
     color="#cc0000", fontcolor="#cc0000"];

  // 高亮路径 1-A-3-B-4
  A -> 1 [color="#cc0000", penwidth=3.2];
  A -> 3 [color="#cc0000", penwidth=3.2];
  B -> 3 [color="#cc0000", penwidth=3.2];
  B -> 4 [color="#cc0000", penwidth=3.2];

  // 支路（不在路径上）
  A -> 2 [color="#bbbbbb", style=dashed, penwidth=1.2];

  { rank=same; 1; 2; 3; }

  label="查询 s=1, t=4：路径 1—A—3—B—4 上的圆点 = {1, 3, 4}\n去掉端点 s,t 后剩 {3} —— 正是原图上 1 到 4 的必经点！";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 07 样例 1 解答（链，答案 = 2、3）──────────────────
render('07-样例1解答', r'''
graph G {
  bgcolor="white";
  layout=neato;
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.75, fixedsize=true, penwidth=1.7];
  edge [penwidth=1.7];

  1 [pos="0,0!"];
  2 [pos="1.3,0!", color="#cc0000", fontcolor="#cc0000", penwidth=3.0];
  3 [pos="2.6,0!", color="#cc0000", fontcolor="#cc0000", penwidth=3.0];
  4 [pos="3.9,0!"];

  1 -- 2; 2 -- 3; 3 -- 4;

  label="样例 1 查询 (1,4)：删 2 或 3 都会切断 —— 答案 2\n（红色 = 答案点；题目要求 v ≠ s,t，所以 1、4 不算）";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

print('\n全部完成！输出目录:', os.path.abspath(OUTDIR))
