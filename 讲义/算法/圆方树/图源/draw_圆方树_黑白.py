# -*- coding: utf-8 -*-
"""圆方树专题讲义 · 黑白打印版配图（用线型/灰阶/双圈区分类别，输出到 ../图/黑白版/）"""
import subprocess
import os

DOT = r'D:\Program Files\Graphviz\bin\dot.exe'
HERE = os.path.dirname(os.path.abspath(__file__))
OUTDIR = os.path.join(HERE, '..', '图', '黑白版')
os.makedirs(OUTDIR, exist_ok=True)


def render(name: str, src: str) -> None:
    dp = os.path.join(HERE, name + '.dot')
    png = os.path.join(OUTDIR, name + '.png')
    with open(dp, 'w', encoding='utf-8') as f:
        f.write(src)
    subprocess.run([DOT, '-Tpng', '-Gdpi=300', dp, '-o', png], check=True)
    print('渲染完成:', name)


# ── 01 例题原图（本来就是黑白，重渲染保证尺寸一致）────────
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

# ── 02 点双分解：实线 vs 点线，割点双圈 ────────────────
render('02-点双分解', r'''
graph G {
  bgcolor="white";
  layout=neato;
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.68, fixedsize=true, penwidth=1.7];
  edge [penwidth=2.6];

  1 [pos="0,1.3!"];
  2 [pos="-1.05,0!"];
  3 [pos="0,0!", peripheries=2, penwidth=2.8];
  4 [pos="1.45,0!"];

  1 -- 2 [style=solid];
  2 -- 3 [style=solid];
  3 -- 1 [style=solid];
  3 -- 4 [style=dotted, penwidth=2.4];

  label="粗实线 = 点双 A {1,2,3}　点线 = 点双 B {3,4}\n双圈点 3 = 割点：同时属于两个点双";
  labelloc="b"; labeljust="c";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 03 圆方树：方点灰底，割点双圈 ─────────────────────
render('03-圆方树', r'''
digraph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.7, arrowhead=none];

  A [label="A", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.7, fixedsize=true, penwidth=1.7];
  B [label="B", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.7, fixedsize=true, penwidth=1.7];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=2.6, peripheries=2];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];

  A -> 1; A -> 2; A -> 3;
  B -> 3; B -> 4;

  { rank=same; 1; 2; 3; }

  label="灰底方框 = 点双，圆圈 = 原图的点\n双圈 3 连着两个方点 → 割点（一眼可见！）";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 04 链的例子：割点双圈 ────────────────────────────
render('04-链例子', r'''
graph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.68, fixedsize=true, penwidth=1.7];
  edge [penwidth=1.7];

  1 -- 2; 2 -- 3; 3 -- 4;

  2 [peripheries=2, penwidth=2.6];
  3 [peripheries=2, penwidth=2.6];

  label="链 1-2-3-4：每条边各自成一个点双；双圈 2、3 是割点";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 05 链的圆方树：方点灰底，割点双圈 ─────────────────
render('05-链的圆方树', r'''
digraph G {
  bgcolor="white";
  rankdir=LR;
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.7, arrowhead=none];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];
  a [label="a", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.6, fixedsize=true, penwidth=1.7];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=2.6, peripheries=2];
  b [label="b", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.6, fixedsize=true, penwidth=1.7];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=2.6, peripheries=2];
  c [label="c", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.6, fixedsize=true, penwidth=1.7];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=1.7];

  1 -> a -> 2 -> b -> 3 -> c -> 4;

  label="链的圆方树还是链：圆点—方点—圆点…交替";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 06 核心定理：路径粗线，支路点线，路径节点灰底 ──────
render('06-核心定理-路径高亮', r'''
digraph G {
  bgcolor="white";
  node [fontname="Times New Roman", fontsize=16];
  edge [penwidth=1.6, arrowhead=none];

  A [label="A", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.7, fixedsize=true, penwidth=2.2];
  B [label="B", shape=box, style="rounded,filled", fillcolor="#d9d9d9",
     width=.7, fixedsize=true, penwidth=2.2];

  1 [shape=circle, width=.68, fixedsize=true, penwidth=2.6,
     style=filled, fillcolor="#a6a6a6"];
  2 [shape=circle, width=.68, fixedsize=true, penwidth=1.4,
     fontcolor="#808080", color="#808080"];
  3 [shape=circle, width=.68, fixedsize=true, penwidth=2.6,
     style=filled, fillcolor="#a6a6a6"];
  4 [shape=circle, width=.68, fixedsize=true, penwidth=2.6,
     style=filled, fillcolor="#a6a6a6"];

  // 高亮路径 1-A-3-B-4：粗实线
  A -> 1 [penwidth=3.2];
  A -> 3 [penwidth=3.2];
  B -> 3 [penwidth=3.2];
  B -> 4 [penwidth=3.2];

  // 支路（不在路径上）：细点线
  A -> 2 [color="#808080", style=dotted, penwidth=1.4];

  { rank=same; 1; 2; 3; }

  label="查询 s=1, t=4：路径 1—A—3—B—4（粗线）上的圆点 = {1, 3, 4}\n去掉端点 s,t 后剩 {3} —— 正是原图上 1 到 4 的必经点！";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

# ── 07 样例 1 解答：答案点灰底双圈 ────────────────────
render('07-样例1解答', r'''
graph G {
  bgcolor="white";
  layout=neato;
  node [fontname="Times New Roman", fontsize=17, shape=circle,
        width=.75, fixedsize=true, penwidth=1.7];
  edge [penwidth=1.7];

  1 [pos="0,0!"];
  2 [pos="1.3,0!", style=filled, fillcolor="#a6a6a6", peripheries=2, penwidth=2.2];
  3 [pos="2.6,0!", style=filled, fillcolor="#a6a6a6", peripheries=2, penwidth=2.2];
  4 [pos="3.9,0!"];

  1 -- 2; 2 -- 3; 3 -- 4;

  label="样例 1 查询 (1,4)：删 2 或 3 都会切断 —— 答案 2\n（灰底双圈 = 答案点；题目要求 v ≠ s,t，所以 1、4 不算）";
  labelloc="b";
  fontname="Microsoft YaHei"; fontsize=14;
  pad=0.3;
}
''')

print('\n全部完成！输出目录:', os.path.abspath(OUTDIR))
