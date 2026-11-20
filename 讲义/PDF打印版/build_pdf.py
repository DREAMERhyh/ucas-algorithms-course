# -*- coding: utf-8 -*-
"""把讲义的全部 markdown 合并导出为黑白打印版 PDF。

用法：python build_pdf.py
输出：./C++竞赛基础讲义-黑白打印版.pdf
"""
import os
import re
import subprocess
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")

BASE = os.path.dirname(os.path.abspath(__file__))   # 讲义/PDF打印版
ROOT = os.path.dirname(BASE)                        # 讲义/

# 章节顺序（不含《待修正清单.md》——内部维护文档）
FILES = [
    "00-学习指南与路线图.md",
    "01-程序骨架与输入输出.md",
    "02-引用、函数重载与函数进阶.md",
    "03-结构体升级与运算符重载.md",
    "04-现代语法糖.md",
    "05-string-告别char数组.md",
    "06-vector-告别手写动态数组.md",
    "07-pair-sort与自定义排序.md",
    "08-map与set.md",
    "09-stack-queue-priority_queue.md",
    "10-输入输出优化与快读.md",
    "11-竞赛模板与常用宏.md",
    "12-常用库函数速查.md",
    "13-STL常见坑与调试技巧.md",
    "14-断点调试与VSCode配置.md",
    "15-命令行编译运行与现场赛工作流.md",
    "速查-常用头文件与函数.md",
    "附录-ICPC与CCPC现场环境说明.md",
    "附录-参考资料.md",
    "算法/README.md",
    "算法/圆方树/圆方树专题.md",
]

# emoji → 黑白字体里有的符号（全文替换，代码块内也安全）
EMOJI_MAP = {
    "⚠️": "※",   # ⚠️
    "⚠": "※",         # ⚠
    "✅": "√",         # ✅
    "❌": "×",         # ❌
    "✓": "√",         # ✓
    "\U0001f4cc": "◆",     # 📌
    "⭐": "★",         # ⭐
    "\U0001f4a1": "※",     # 💡
    "\U0001f504": "※",     # 🔄
    "\U0001f4b0": "※",     # 💰
    "\U0001f550": "※",     # 🕐
    "\U0001f947": "【1】", # 🥇
    "\U0001f948": "【2】", # 🥈
    "\U0001f949": "【3】", # 🥉
}

# 代码块内（Consolas 渲染）可用的替代符号
CODE_MAP = {
    "⚠️": "!", "⚠": "!",
    "✅": "√", "❌": "×", "✓": "√",
    "\U0001f4cc": "*",     # 📌
    "⭐": "*", "★": "*", "☆": "*",
    "\U0001f4a1": "!",     # 💡
    "\U0001f504": "*",     # 🔄
    "\U0001f4b0": "*",     # 💰
    "\U0001f550": "*",     # 🕐
    "\U0001f947": "1",     # 🥇
    "\U0001f948": "2",     # 🥈
    "\U0001f949": "3",     # 🥉
}

# 字体没有的数学符号 → LaTeX 数学（只在代码块外替换）
MATH_MAP = {
    "⟺": r"$\Longleftrightarrow$",  # ⟺
    "⇒": r"$\Rightarrow$",          # ⇒
    "⌊": r"$\lfloor$",              # ⌊
    "⌋": r"$\rfloor$",              # ⌋
    "ᵢ": r"$_{i}$",                 # ᵢ
}


def preprocess(text: str) -> str:
    """符号替换 + 给无语言代码块补 text 标记。"""
    out = []
    in_code = False
    for line in text.split("\n"):
        m = re.match(r"^(\s*)```", line)
        if m:
            if not in_code and re.match(r"^\s*```\s*$", line):
                line = line + "text"          # 无语言标注 → text（获得框线）
            in_code = not in_code
            out.append(line)
            continue
        if in_code:
            for old, new in CODE_MAP.items():
                line = line.replace(old, new)
        else:
            for old, new in EMOJI_MAP.items():
                line = line.replace(old, new)
            for old, new in MATH_MAP.items():
                line = line.replace(old, new)
        out.append(line)
    return "\n".join(out)


def fix_images(text: str) -> str:
    """圆方树图片 → 黑白版路径（相对于讲义根目录）。"""
    def repl(m: re.Match) -> str:
        alt, path = m.group(1), m.group(2)
        if path.startswith("图/"):
            return f"![{alt}](算法/圆方树/图/黑白版/{path[2:]})"
        return m.group(0)

    return re.sub(r"!\[([^\]]*)\]\(([^)]+)\)", repl, text)


def main() -> int:
    chunks = []
    for rel in FILES:
        path = os.path.join(ROOT, rel)
        with open(path, encoding="utf-8") as f:
            text = f.read()
        chunks.append(fix_images(preprocess(text)).strip())

    merged = "\n\n".join(chunks) + "\n"
    merged_path = os.path.join(BASE, "_merged.md")
    with open(merged_path, "w", encoding="utf-8") as f:
        f.write(merged)

    out_pdf = os.path.join(BASE, "C++竞赛基础讲义-黑白打印版.pdf")
    cmd = [
        "pandoc", merged_path, "-o", out_pdf,
        "--pdf-engine=xelatex",
        "--top-level-division=chapter",
        "--lua-filter", os.path.join(BASE, "filters", "br.lua"),
        "--syntax-highlighting=monochrome",
        "--toc", "--toc-depth=2",
        "--include-in-header", os.path.join(BASE, "header.tex"),
        "--include-before-body", os.path.join(BASE, "cover.tex"),
        "-V", "documentclass=ctexbook",
        "-V", "classoption=openany",
        "-V", "fontsize=11pt",
        "-V", "mainfont=Times New Roman",
        "-V", "monofont=Consolas",
        "-V", "linestretch=1.25",
        "-V", "geometry=a4paper,margin=2.2cm,top=2.4cm,bottom=2.4cm",
        "-V", "colorlinks=true",
        "-V", "linkcolor=black",
        "-V", "urlcolor=black",
        "-V", "toccolor=black",
        "-V", "filecolor=black",
        "-V", "lang=zh-CN",
    ]
    print("正在编译（约 1~3 分钟）...")
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True,
                          encoding="utf-8", errors="replace")
    if proc.returncode != 0:
        print("编译失败！")
        print(proc.stdout[-3000:])
        print(proc.stderr[-6000:])
        return 1

    for line in proc.stderr.splitlines():
        if "WARNING" in line:
            print(line)

    size_mb = os.path.getsize(out_pdf) / 1024 / 1024
    print(f"\n完成：{out_pdf}  ({size_mb:.1f} MB)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
