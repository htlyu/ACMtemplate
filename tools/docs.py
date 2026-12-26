"""从实测独立代码与说明表生成手册、迁移索引和例题目录。"""

import argparse
import hashlib
import html
import os
import re
import shutil
import subprocess
import sys
import unicodedata
from collections import defaultdict
from pathlib import Path

from catalog import CATEGORIES, DOCS, ROOT, catalog, demo, is_fast, migration, rows
from check import TESTS, includes, write_if_changed
from paste import body as core_body
from paste import ALGO, EXAMPLES, environment, example_parts, parts, snippet, sync

BUILD = ROOT / ".build/docs"
TITLE = "Algorithm-template"
BASELINE = "12064840ee111aa7cc34c33a207725d6ca19c047"
FIELDS = [("干什么用", "purpose"), ("怎么调用", "interface"), ("注意", "limits"),
          ("原理", "idea"), ("快慢", "complexity")]
# 正文一栏的可用宽度，和代码、注释里每个字符的宽度，单位都是 pt。只用来判断注释能否排在代码右边。
COLUMN, CODE_CHAR, NOTE_CHAR, NOTE_HAN = 258, 3.8, 3.54, 7.0


def tex(value):
    mapping = {c: "\\" + c for c in "%&#_{}$"}
    mapping.update({"\\": r"\textbackslash{}", "~": r"\textasciitilde{}",
                    "^": r"\textasciicircum{}", '"': r"\textquotedbl{}", "'": r"\textquotesingle{}"})
    return "".join(mapping.get(c, c) for c in value)


def md(value):
    # 反引号内是代码，由 Markdown 原样显示，只转义其余文字。
    pieces = value.split("`")
    for i in range(0, len(pieces), 2):
        pieces[i] = (html.escape(pieces[i], quote=False)
                     .replace("|", "&#124;").replace("*", "&#42;"))
    return "`".join(pieces)


def number(entries):
    result = []
    indices = defaultdict(int)
    for serial, e in enumerate(entries, 1):
        cat = list(CATEGORIES).index(e.category) + 1
        # 优化版紧跟在正常版后面，两份合用一个编号。
        fast = is_fast(e)
        if fast and (not result or f"{result[-1][2].name}_fast" != e.name):
            raise ValueError(f"优化版应紧跟在正常版后面 {e.name}")
        indices[cat] += not fast
        no = f"{cat:02}.{indices[cat]:02}"
        code = snippet([e.name]) + "\n" + demo(e)
        result.append((serial, no, e, code))
    return result


def explanations(entries):
    names = {e.name for e in entries}
    notes = {}
    for name, value in rows(DOCS / "notes.tsv", 2):
        if name not in names or name in notes:
            raise ValueError(f"推导的模板名错误或重复 {name}")
        notes[name] = value
    return notes


def fields(entry, notes):
    """说明中的字面量反斜杠 n 表示分条。"""
    def split(value):
        # 句末统一补句号。以冒号、问号结尾的不补。
        found = [s.strip() for s in value.split("\\n")]
        return [s if s.endswith(("。", "：", "？")) else s + "。" for s in found if s]

    for label, attr in FIELDS:
        yield label, split(getattr(entry, attr))
    if entry.name in notes:
        yield "补充", split(notes[entry.name])


def picks(items):
    """速查表每行是大类、题面说法、模板，返回大类到若干（说法、序号、编号、标题）的映射。"""
    where = {e.name: (i, no, e.title) for i, no, e, _ in items}
    result = defaultdict(list)
    for kind, words, name in rows(DOCS / "pick.tsv", 3):
        if name not in where:
            raise ValueError(f"速查表的模板不存在 {name}")
        result[kind].append((words, *where[name]))
    return result


class References:
    """说明里用反引号写的模板名，印刷时补上编号，网页上变成链接。"""

    def __init__(self, items):
        self.where = {e.stem: (i, no) for i, no, e, _ in items}
        if len(self.where) != len(items):
            raise ValueError("不同分类里有同名模板，说明中的引用会有歧义")

    def __call__(self, entry, value, show):
        # 本条代码里出现过的名字多半是函数或变量，不当作引用。
        code = re.sub(r"//.*", "", core_body(entry.name))
        base = entry.stem.removesuffix("_fast")
        own = (set(re.findall(r"\w+", code)) | {entry.stem}) - ({base} - {entry.stem})
        pieces = value.split("`")
        for k in range(1, len(pieces), 2):
            word = pieces[k].split("/")[-1]
            if word in self.where and word not in own:
                pieces[k] = show(pieces[k], *self.where[word])
            else:
                pieces[k] = f"`{pieces[k]}`"
        return "".join(pieces)


def tex_field(label, values, link):
    # 印刷版不用代码字体，去掉反引号。引用的模板后面补编号，可以点击。多条时每条前面加小方块。
    def mark(word, i, no):
        return f"{word}\ue000{i}\ue001{no}\ue002"

    def cuts(found):
        # 长的调用写法放不下时，在下划线、逗号、点和左括号后面折行，不加连字符。
        return re.sub(r"([_,.(]|::)(?=[^)])", "\\1\ue003", found[0])

    values = [link(v, mark).replace("`", "") for v in values]
    values = [tex(re.sub(r"[!-~]{12,}", cuts, v)).replace("\ue003", r"\Cut{}") for v in values]
    values = [re.sub("\ue000(.*?)\ue001(.*?)\ue002", r"（\\hyperref[item\1]{\2}）", v) for v in values]
    if len(values) == 1:
        return rf"\Field{{{label}}}{{{values[0]}}}"
    items = "".join(rf"\NumberItem{{{v}}}" if re.match(r"\d+\. ", v) else rf"\Item{{{v}}}" for v in values)
    return rf"\FieldList{{{label}}}{{{items}}}"


def arrange(code):
    """印刷时短的单行注释排到下一行代码的右边。每行返回（缩进、代码、注释、前面是否空行）。"""
    out, blank = [], False
    lines = code.rstrip().splitlines()
    for i, line in enumerate(lines):
        s = line.strip()
        if not s:
            blank = True
            continue
        indent = len(line) - len(line.lstrip())
        note = ""
        if s.startswith("//"):
            s, note = "", s
        elif (out and not blank and not out[-1][1] and (len(out) == 1 or out[-1][3] or out[-2][1])
              and s[0] not in "{}#" and "//" not in s and s != "signed main()" and not s.endswith("\\")):
            width = sum(NOTE_HAN if unicodedata.east_asian_width(c) in "WF" else NOTE_CHAR
                        for c in out[-1][2])
            if (indent + len(s) + 2) * CODE_CHAR + width <= COLUMN:
                note, blank = out[-1][2], out[-1][3]
                out.pop()
        out.append((indent, s, note, blank))
        blank = False
    return out


def printed(code):
    """印在纸上的代码，只有注释的位置和空行与源码不同。"""
    return "".join(" " * n + "  ".join(s for s in (text, note) if s) + "\n"
                   for n, text, note, _ in arrange(code))


def row(indent, text, note):
    if text in ("{", "}", "};"):
        return rf"\Brace{{{indent}}}{{{tex(text)}}}"
    return rf"\Row{{{indent}}}{{{tex(text).replace(' ', chr(92) + ' ')}}}{{{tex(note)}}}"


def listing(code, core=None):
    """逐行排代码。两行之间注明能否换栏，数字越大越不愿意在那里换。core 是本体第一行的序号。"""
    found = arrange(code)
    main = next(i for i, r in enumerate(found) if r[1] == "signed main()")
    lines = []
    for i, (indent, text, note, blank) in enumerate(found):
        if i == main:
            lines.append(r"\MainStart{%d}" % (150 if len(found) - main > 12 else 60))
        elif i:
            prev = found[i - 1][1]
            done = prev.endswith((";", "}")) and not text.startswith(("{", "}", ")", "]", "else", "#else", "#endif"))
            if i > main:
                # 短示例整块换栏。长示例只在中间换，两边都至少留四行。
                free = done and len(found) - main > 12 and main + 4 <= i <= len(found) - 4
                lines.append(r"\Next{250}" if free else r"\Stay")
            elif blank:
                lines.append(r"\Gap" if done else r"\GapStay")
            else:
                # 注释要跟着下面的代码，左大括号要跟着上一行。
                free = prev and text[:1] not in ("{", "}")
                lines.append(rf"\Next{{{40 + 20 * indent}}}" if done else r"\Next{2000}" if free else r"\Stay")
        if i == core:
            lines.append(r"\CoreMark")
        lines.append(row(indent, text, note))
    return [*lines, r"\MainEnd"]


def balance(blocks, columns):
    """把（标题、续栏标题、各行）依次放进几栏，尽量等高。标题按两行算，不会单独留在栏底。"""
    total = sum(2 + len(found) for _, _, found in blocks)
    height = total / columns
    out, used, done = [[]], 0, 0
    for head, again, found in blocks:
        if used and used + 4 > height and len(out) < columns:
            out.append([])
            done, used = done + used, 0
            height = (total - done) / (columns - len(out) + 1)
        out[-1].append(head)
        used += 2
        for k, line in enumerate(found):
            if used + .5 > height and len(out) < columns and k + 1 < len(found):
                out.append([again])
                done, used = done + used, 2
                total += 2
                height = (total - done) / (columns - len(out) + 1)
            out[-1].append(line)
            used += 1
    return out


def index(items):
    """目录占一页四栏，公共环境印在末尾。各栏撑到同样高。"""
    blocks = []
    for k, (cat, label) in enumerate(CATEGORIES.items(), 1):
        found = [rf"\IndexRow{{{i}}}{{{no.split('.')[1]}}}{{{tex(e.title)}}}"
                 for i, no, e, _ in items if e.category == cat and not is_fast(e)]
        blocks.append((rf"\IndexCat{{{k:02}}}{{{label}}}", rf"\IndexCat{{{k:02}}}{{{label}（续）}}", found))
    env = [row(n, text, note) for n, text, note, _ in arrange(environment())]
    # 公共环境不能拆开，先留出位置，再接在最后一栏后面。
    columns = balance([*blocks, ("", "", [""] * len(env))], 4)
    columns[-1] = [s for s in columns[-1] if s] + [r"\IndexEnvironment", *env]
    return [line for col in columns for line in (r"\ColumnStart", *col, r"\ColumnEnd")]


def pick_page(items):
    """目录后面单独一页，按题面说法查模板，分三栏。"""
    table = picks(items)
    if sum(len(v) + 2 for v in table.values()) > 230:
        raise ValueError("速查表超过一页，请删减 docs/pick.tsv")
    blocks = [(rf"\PickCat{{{tex(kind)}}}", rf"\PickCat{{{tex(kind)}（续）}}",
               [rf"\PickRow{{{i}}}{{{no}}}{{{tex(words)}}}" for words, i, no, _ in found])
              for kind, found in table.items()]
    return [r"\PickStart", *(line for col in balance(blocks, 3)
                             for line in (r"\ColumnStart", *col, r"\ColumnEnd")), r"\PickEnd"]


GENERATOR = """// 前面照抄公共环境。脚本每次输入一个不同的种子
signed main()
{
  int seed;
  cin >> seed;
  mt19937_64 rng(seed);
  int n = rng() % 5 + 1;
  cout << n << endl;
  for (int i = 1; i <= n; ++i) cout << rng() % 9 << ' ';
}
"""


def script():
    """赛场脚本逐行排，注释用灰色。返回每行的（缩进、代码、注释、前面是否空行）。"""
    out, blank = [], False
    for line in (ROOT / "run.sh").read_text().splitlines():
        s = line.strip()
        if s:
            note = s.startswith("#") and not s.startswith("#!")
            out.append((len(line) - len(line.lstrip()), "" if note else s, s if note else "", blank))
        blank = not s
    return out


def onsite_page():
    """第 3 页：左边是编译运行脚本，右边是赛场上的做法。"""
    lines = [r"\OnsiteStart", r"\ColumnStart", r"\ColumnHead{编译运行脚本\hfil\normalfont\texttt{run.sh}}\vskip 2pt"]
    for found in (script(), arrange(GENERATOR)):
        optional = False
        for i, (indent, text, note, blank) in enumerate(found):
            # 注释写着“可以不抄”的那一段到空行为止，换颜色印。
            if blank and optional:
                lines.append(r"\OptionalEnd")
                optional = False
            lines += [r"\Gap"] * (blank and i > 0)
            if "可以不抄" in note:
                lines.append(r"\OptionalStart")
                optional = True
            lines.append(row(indent, text, note))
        if found[0][1].startswith("#!"):
            lines.append(r"\ColumnHead{造数据的程序\hfil\normalfont\texttt{gen.cpp}}\vskip 2pt")
    # 第一节接在左栏脚本下面，其余排在右栏。
    for k, (title, text) in enumerate(rows(DOCS / "onsite.tsv", 2)):
        if k == 1:
            lines += [r"\ColumnEnd", r"\ColumnStart"]
        lines.append(rf"\ColumnHead{{{title}\hfil}}\vskip 3pt\OnsiteText")
        for s in re.split(r"(?<!\\)\\n", text):
            # 命令用等宽字体，两边留空格。
            pieces = [tex(v.replace(r"\\", "\\")) for v in s.split("`")]
            pieces[1::2] = [r"\texttt{%s}" % v.replace(" ", r"\ ") for v in pieces[1::2]]
            if not re.match(r"\d+\. ", s):
                pieces.insert(0, r"\Dot{}")
            words = "".join(pieces).replace(r" \texttt", r"\ \texttt").replace("} ", r"}\ ")
            lines.append(rf"\OnsiteItem{{{words}}}")
    return [*lines, r"\ColumnEnd", r"\OnsiteEnd"]


def manual(items, notes):
    deps = parts()
    refer = References(items)
    fast = sum(is_fast(e) for _, _, e, _ in items)
    count = f"{len(items) - fast} 种算法，{fast} 份优化版"
    lines = [rf"\IndexStart{{{count}}}{{{len(list(EXAMPLES.glob('*.cpp')))}}}", *index(items),
             r"\IndexEnd", *pick_page(items), *onsite_page(), r"\renewcommand{\PageEntries}{%"]
    for i, no, e, _ in items:
        lines.append(rf"\OnPage{{{i}}}{{{no}}}{{{tex(e.title)}}}%")
    lines += ["}", r"\twocolumn", r"\BodySize"]
    for i, no, e, code in items:
        cat, offset = no.split(".")
        if offset == "01" and not is_fast(e):
            lines.append(rf"\Chapter{{{cat}}}{{{CATEGORIES[e.category]}}}")
        core, stem = None, rf"\texttt{{{tex(e.stem)}}}"
        if deps.get(e.name):
            core = len(arrange(code[:code.rindex(core_body(e.name))]))
            stem = rf"\hyperlink{{core{i}}}{{{stem}}}"
        title = tex(e.title.removesuffix("·优化版"))
        head = rf"\FastEntry{{{i}}}" if is_fast(e) else rf"\Entry{{{i}}}{{{no}}}"
        lines.append(rf"{head}{{{title}}}{{{stem}}}")
        for label, values in fields(e, notes):
            lines.append(tex_field(label, values, lambda v, show: refer(e, v, show)))
        lines += [r"\BeginCode", *listing(code, core), rf"\label{{end{i}}}"]
    return "\n".join(lines) + "\n"


def sources_by_algorithm():
    suites, programs = defaultdict(list), defaultdict(list)
    for f in sorted(TESTS.glob("*.cpp")):
        for path in includes(f):
            if path.is_relative_to(ALGO):
                suites[path.relative_to(ALGO).with_suffix("").as_posix()].append(f)
    deps = parts()
    for path in sorted(EXAMPLES.glob("*.cpp")):
        for name in deps[path.relative_to(ROOT).as_posix()]:
            programs[name].append(path)
    return suites, programs


def links(paths):
    return " · ".join(f"[{p.stem}]({p.relative_to(ROOT).as_posix()})" for p in paths)


def markdown(items, notes):
    refer = References(items)

    def text(entry, value):
        # 先转义，再换成链接，链接里的方括号不会被改动。
        return refer(entry, md(value), lambda word, i, no: f"[`{word}`](#a{i})")

    suites, programs = sources_by_algorithm()
    lines = [
        "# ACM / ICPC 竞赛算法手册", "",
        f"**GNU++20** · {len(items)} 份算法模板 · [A4 打印版](Algorithm-template.pdf) · "
        "[新手指南](docs/beginner.md) · [整题索引](examples/README.md) · [迁移与验证记录](docs/migration.md) · "
        "[性能记录](docs/benchmarks.md) · [赛场速查](docs/contest.md)", "",
        "## 公共环境", "",
        "每份程序只在开头写一次下面的代码。算法条目保留所需实现和最小 `signed main()`。"
        "已有[比赛模板](template.cpp)时，在 `solve()` 前粘贴算法，按需把示例调用放进 `solve()`。", "",
        "```cpp", environment().rstrip(), "```", "",
        "`make paste NAME=graph/dinic` 只导出算法。合用多个算法时，"
        "`make paste NAME=\"tree/hld tree/lca_rmq\"` 自动去重。"
        "`make demo NAME=graph/dinic` 可直接导出带公共环境和最小主函数的完整程序。", "",
        "数组、树、图从 1 起，普通区间为闭区间 `[l,r]`。字符串从 0 起，取 `[l,r)`。"
        "按输入顺序存放的边表、查询列表和结果列表一般没有占位项。"
        "`int` 统一扩展为有符号 64 位。注意移位、乘法和累加的中间结果。", "",
        "每项的测试链接列出引用该实现的测试程序。各算法所用的独立参考、边界和限制见迁移记录及测试源码。"
        "示例程序均为可以直接提交的单文件版本。", "",
        "## 分类索引", "",
    ]
    for cat, label in CATEGORIES.items():
        rows = [(i, no, e) for i, no, e, _ in items if e.category == cat and not is_fast(e)]
        lines += [f"### {label} · {len(rows)}", "",
                  "　".join(f"[{no} {md(e.title)}](#a{i})" for i, no, e in rows), ""]
    lines += ["## 按题面查找", "",
              "先看题目像哪一句，再点进去看“干什么用”确认。术语看不懂时查[新手指南](docs/beginner.md)。", "",
              "| 大类 | 题面怎么说 → 用哪个模板 |", "|---|---|"]
    for kind, found in picks(items).items():
        cells = "<br>".join(f"{md(words)} → [{no} {md(title)}](#a{i})" for words, i, no, title in found)
        lines.append(f"| {md(kind)} | {cells} |")
    lines.append("")
    for i, no, e, code in items:
        if no.endswith(".01") and not is_fast(e):
            lines += [f'<a id="{e.category}"></a>', "", f"## {CATEGORIES[e.category]}", ""]
        if not suites[e.name]:
            raise ValueError(f"{e.name} 缺少配套测试")
        heading = (f"#### 优化版：{md(e.title.removesuffix('·优化版'))}" if is_fast(e)
                   else f"### {no}　{md(e.title)}")
        lines += [f'<a id="a{i}"></a>', "", heading, "",
                  f"[`{e.name}.hpp`](algo/{e.name}.hpp) · {len(code.splitlines())} 行（含主函数）"
                  " · [公共环境](#公共环境) · [返回索引](#分类索引)", ""]
        for label, values in fields(e, notes):
            if len(values) == 1:
                lines.append(f"- **{label}**　{text(e, values[0])}")
            else:
                lines += [f"- **{label}**", *(f"  - {text(e, v)}" for v in values)]
        lines.append(f"- **测试**　{links(suites[e.name])}")
        if programs[e.name]:
            lines.append(f"- **整题**　{links(programs[e.name])}")
        lines += ["", "```cpp", code.rstrip(), "```", ""]
    return "\n".join(lines)


def migration_md(rows):
    original = f"https://github.com/htlyu/ACMtemplate/blob/{BASELINE}/Algorithm-template.tex"
    out = ["# 原手册迁移与验证清单", "",
           f"基线为 [原版 LaTeX]({original}) 中顺序排列的 {len(rows)} 个 C++ 代码块。"
           "行号不含代码环境的起止行。相同实现可对应多个旧块。每行给出主要落点及这部分的验证方法。"
           "“迁移说明”记录的是当时的写法。之后正常版改成了课本写法，那些加速手段多半移到了同名的 `_fast` 优化版。", "",
           "在本地可用 `git show " + BASELINE[:12] + ":Algorithm-template.tex` 查看原文。"
           "旧例题见[整题索引](../examples/README.md)，测试文件位于 [tests](../tests/)。"
           "覆盖说明描述已执行的检查，随机对拍不能证明对一切输入都正确。", ""]
    prior, last = "", 0
    for i, extent, section, target, note, tests in rows:
        cat, title = section.split(" / ", 1)
        if cat != prior:
            out += [f"## {cat}", "", "| 序号 | 原位置 | 原章节 | 现实现 | 迁移说明 | 验证范围 |",
                    "|---:|---|---|---|---|---|"]
            prior = cat
        start, end = map(int, extent.split("-"))
        if not last < start <= end:
            raise ValueError(f"原行号有误 {extent}")
        last = end
        link = f"[{extent}]({original}#L{start}-L{end})"
        now = "已删除" if target == "删除" else f"[{Path(target).name}](../{target})"
        out.append(f"| {i} | {link} | {md(title)} | {now} | {md(note)} | {md(tests)} |")
        if i == len(rows) or not rows[i][2].startswith(cat + " / "):
            out.append("")
    return "\n".join(out)


def examples_md():
    files = sorted(EXAMPLES.glob("*.cpp"))
    out = ["# 完整例题", "",
           f"共 {len(files)} 个 GNU++20 单文件程序。头部注释说明输入输出。"
           "将整份源文件交给编译器即可。带校验器的题按合法性与目标值判定，允许不同的正确构造。", "",
           "```sh", "g++ -std=gnu++20 -O2 graph_antichain.cpp -o /tmp/antichain",
           "/tmp/antichain < graph_antichain/1.in", "```", "",
           "| 整题 | 题意与接口 | 测试输入 | 判定方式 |", "|---|---|---:|---|"]
    for path in files:
        intro, _ = example_parts(path)
        name = path.stem
        desc = "".join(line.removeprefix("//").strip() for line in intro.splitlines())
        folder = path.with_suffix("")
        checks = f"[校验器]({name}/checker.py)" if (folder / "checker.py").exists() else "对照输出"
        count = len(list(folder.glob("*.in")))
        if not desc or count < 2:
            raise ValueError(f"{path} 缺少题面说明或测试")
        out.append(f"| [{name}]({path.name}) | {md(desc)} | [{count}]({name}/) | {checks} |")
    return "\n".join(out) + "\n"


def pdf_notes(text):
    # 部分 Noto CJK 字体让两对标点共用字形。只还原行注释，保留代码和字面量。
    return re.sub(r'(?:"(?:\\.|[^"\\\n])*"|\x27(?:\\.|[^\x27\\\n])*\x27)|//[^\n\f]*',
                  lambda m: m[0].replace("⋯", "…").replace("・", "·")
                  if m[0].startswith("//") else m[0], text)


def inspect_pdf(pdf, items):
    env = dict(os.environ, LC_ALL="C")
    info = subprocess.check_output(["pdfinfo", pdf], env=env)
    if b"(A4)" not in info:
        raise ValueError("手册纸张不是 A4")
    text = subprocess.check_output(["pdftotext", "-layout", pdf, "-"]).decode()
    pages = [p for p in text.split("\f") if p.strip()]
    heads = (i for i, p in enumerate(pages) if items[0][1] in p.lstrip().splitlines()[0])
    start = next(heads, 0)
    if start != 3:
        raise ValueError("目录、速查表和赛场流程应各占一页，正文从第 4 页开始")
    left = subprocess.check_output(["pdftotext", "-raw", "-f", "3", "-l", "3", "-r", "144",
                                    "-x", "0", "-y", "0", "-W", "595", "-H", "1684", pdf, "-"]).decode()
    if "".join("".join(r[1:3]) for r in script()).replace(" ", "") not in "".join(left.split()):
        raise ValueError("PDF 第 3 页的脚本与 run.sh 不符")
    for i, page in enumerate(pages[1:], 2):
        header = "".join(page.lstrip().splitlines()[0].split())
        if "回到目录" not in header or not header.endswith(str(i)):
            raise ValueError(f"第 {i} 页页眉或页码缺失")
    targets = subprocess.check_output(["pdfinfo", "-dests", pdf]).decode()
    anchors = {line.split('"')[1]: line.split('"')[0].split()
               for line in targets.splitlines() if '"' in line}
    for i, no, e, _ in items:
        if is_fast(e):
            continue
        pos = anchors.get(f"algo{i}.1")
        if not pos:
            raise ValueError(f"PDF 模板书签缺失 {no}")
        if no.endswith(".01") and anchors.get(f"chapter{no[:2]}.0") != pos:
            raise ValueError(f"PDF 章节书签没有对准首项 {no}")
    # 144 dpi 下 A4 宽约 1191 像素。公共环境印在目录最后一栏。
    first = subprocess.check_output(["pdftotext", "-layout", "-l", "1", "-r", "144",
                                     "-x", "880", "-y", "0", "-W", "311", "-H", "1684", pdf, "-"]).decode()
    if "".join(environment().split()) not in "".join(first.split()):
        raise ValueError("PDF 目录缺少公共环境")
    # 跳过目录和页眉，逐页按左右栏还原阅读顺序。-raw 按排版顺序读，不会把行尾注释读到代码前面。
    columns = []
    for x in (0, 595):
        cmd = ["pdftotext", "-raw", "-f", str(start + 1), "-r", "144", "-x", str(x),
               "-y", "69", "-W", "595", "-H", "1572", pdf, "-"]
        columns.append(pdf_notes(subprocess.check_output(cmd).decode()).split("\f"))
    # PDF 阅读器会重建空白，逐段按正文顺序核对其余字符。
    chunks = ["".join(col.split()) for pair in zip(*columns, strict=True) for col in pair]
    cuts = [0]
    for col in chunks:
        cuts.append(cuts[-1] + len(col))
    body = "".join(chunks)
    if "#include<bits/stdc++.h>" in body or body.count("signedmain()") != len(items):
        raise ValueError("PDF 正文重复公共环境或模板数与源码不符")
    pos = 0
    for _, no, entry, code in items:
        expected = "".join(printed(code).split())
        pos = body.find(expected, pos)
        if pos < 0:
            raise ValueError(f"PDF 与源码不符 {no} {entry.name}")
        pos += len(expected)
        call = pos - len(expected) + expected.rindex("signedmain()")
        short = len(arrange(code[code.rindex("signed main()"):])) <= 12
        if short and any(call < b < pos for b in cuts):
            raise ValueError(f"PDF 短示例跨栏 {no} {entry.name}")
    print(f"共 {len(pages)} 页 A4，页眉、书签与 {len(items)} 段印刷代码通过检查")


def render_pdf(engine, text, items):
    BUILD.mkdir(parents=True, exist_ok=True)
    write_if_changed(BUILD / "manual.tex", text)
    cmd = [engine, "-no-shell-escape", "-interaction=nonstopmode", "-file-line-error",
           "-halt-on-error", "-output-directory=.build/docs", TITLE + ".tex"]
    env = dict(os.environ, SOURCE_DATE_EPOCH="1798041600", FORCE_SOURCE_DATE="1", TZ="UTC")
    aux = BUILD / (TITLE + ".aux")
    for turn in range(1, 5):
        previous = aux.read_bytes() if aux.exists() else None
        print(f"XeLaTeX 第 {turn} 遍排版", flush=True)
        proc = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True)
        stdout = (proc.stdout + proc.stderr).decode(errors="replace")
        (BUILD / f"pass-{turn}.log").write_text(stdout)
        if proc.returncode:
            raise RuntimeError("\n".join(stdout.splitlines()[-32:]))
        if aux.read_bytes() == previous and "Rerun to get" not in stdout:
            break
    else:
        raise RuntimeError("连续四次排版交叉引用未收敛")
    errors = [line for line in stdout.splitlines() if any(msg in line for msg in
              ("Missing character:", "Overfull ", "undefined references", "multiply defined"))]
    if errors:
        raise RuntimeError("手册排版异常，请检查 .build/docs/ 中的日志\n" + "\n".join(errors[:20]))
    pdf = BUILD / (TITLE + ".pdf")
    inspect_pdf(pdf, items)
    shutil.copyfile(pdf, ROOT / pdf.name)


def fingerprints(text):
    sources = hashlib.sha256((ROOT / (TITLE + ".tex")).read_bytes() + text.encode())
    pdf = hashlib.sha256((ROOT / (TITLE + ".pdf")).read_bytes())
    return f"{sources.hexdigest()}  TeX+manual\n{pdf.hexdigest()}  {TITLE}.pdf\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="只校验现有手册及 PDF 指纹")
    parser.add_argument("--xelatex", default="xelatex")
    args = parser.parse_args()
    sync()
    entries = catalog()
    items = number(entries)
    notes = explanations(entries)
    output = {
        ROOT / (TITLE + ".md"): markdown(items, notes),
        DOCS / "migration.md": migration_md(migration(entries)),
        EXAMPLES / "README.md": examples_md(),
    }
    text = manual(items, notes)
    if not args.check:
        render_pdf(args.xelatex, text, items)
    output[DOCS / "manual.sha256"] = fingerprints(text)
    if args.check:
        bad = [p.name for p, data in output.items() if not p.is_file() or p.read_text() != data]
        if bad:
            raise ValueError(f"手册过期，请运行 make docs，涉及 {bad}")
    else:
        for path, data in output.items():
            write_if_changed(path, data)
    print(f"手册与公共环境、{len(entries)} 份算法模板、229 条迁移记录及全部例题一致")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, RuntimeError, OSError, subprocess.SubprocessError) as exc:
        sys.exit(str(exc))
