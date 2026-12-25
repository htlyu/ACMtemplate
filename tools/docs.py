"""从实测独立代码与说明表生成手册、迁移索引和例题目录。"""

import argparse
import hashlib
import html
import os
import re
import shutil
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from catalog import CATEGORIES, DOCS, ROOT, catalog, demo, migration, rows
from check import TESTS, includes, write_if_changed
from paste import body as core_body
from paste import ALGO, EXAMPLES, environment, example_parts, parts, snippet, sync

BUILD = ROOT / ".build/docs"
TITLE = "Algorithm-template"
BASELINE = "12064840ee111aa7cc34c33a207725d6ca19c047"
LEVELS = ("入门", "进阶", "高阶")
FIELDS = [("干什么用", "purpose"), ("怎么调用", "interface"), ("注意", "limits"),
          ("原理", "idea"), ("快慢", "complexity")]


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
        # 优化版紧跟在正常版后面，编号相同，末尾加 F。
        fast = e.stem.endswith("_fast")
        if fast and (not result or f"{result[-1][2].name}_fast" != e.name):
            raise ValueError(f"优化版应紧跟在正常版后面 {e.name}")
        indices[cat] += not fast
        no = f"{cat:02}.{indices[cat]:02}" + "F" * fast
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


def levels(entries):
    """每个条目的难度，以及读之前要先会什么。"""
    result = {}
    for name, level, before in rows(DOCS / "levels.tsv", 3):
        if level not in LEVELS or name in result:
            raise ValueError(f"难度有误或重复 {name}")
        result[name] = (level, before)
    if result.keys() != {e.name for e in entries}:
        raise ValueError(f"难度表与模板不一致 {result.keys() ^ {e.name for e in entries}}")
    return result


def fields(entry, notes, ranks):
    """说明中的字面量反斜杠 n 表示分条。"""
    def split(value):
        # 句末统一补句号。以冒号、问号结尾的不补。
        found = [s.strip() for s in value.split("\\n")]
        return [s if s.endswith(("。", "：", "？")) else s + "。" for s in found if s]

    level, before = ranks[entry.name]
    yield "难度", [level + ("。" if before == "无" else f"。先学：{before.removesuffix('。')}。")]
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


def tex_field(values, link):
    # 印刷版不用代码字体，去掉反引号。引用的模板后面补编号，可以点击。多条时逐条另起一行。
    def mark(word, i, no):
        return f"{word}\ue000{i}\ue001{no}\ue002"

    values = [tex(link(v, mark).replace("`", "")) for v in values]
    values = [re.sub("\ue000(.*?)\ue001(.*?)\ue002", r"（\\hyperref[item\1]{\2}）", v) for v in values]
    return values[0] if len(values) == 1 else r"\par ".join(["", *("·\\enspace " + v for v in values)])


def groups(src, first):
    """主要在完整语句后分段。空行缩为 5pt，长连续块最多保留八行。"""
    lines = [r"\BeginCode"]
    chunk = []
    gap = -1
    for i, row in enumerate(src.splitlines(), 1):
        s = row.strip()
        if not s:
            gap = 1
            continue
        if chunk:
            prev = chunk[-1].strip()
            boundary = (prev.endswith((";", "}")) and not prev.startswith("//")
                        and not s.startswith(("{", "}", ")", "]", "else", "#else", "#endif")))
            if gap == 1 or boundary or (len(chunk) >= 8 and s[0] != "{"):
                lines += [*chunk, r"\end{Verbatim}", r"\StopChunk"]
                chunk = []
        if not chunk:
            flag = 2 if first == i else gap
            lines += [rf"\StartChunk{{{flag}}}", r"\begin{Verbatim}"]
            gap = 0
        chunk.append(row)
    return lines + chunk + [r"\end{Verbatim}", r"\StopChunk", r"\EndCode"]


def index(items):
    """目录每页三栏，按行数装满再换栏，最后一页三栏等高。公共环境印在第一栏末尾。"""
    fast = {no[:-1]: i for i, no, *_ in items if no.endswith("F")}
    entries = [(i, no, e) for i, no, e, _ in items if not no.endswith("F")]
    height = 80
    room = [height - 24 - len(environment().splitlines()), height, height]
    # 每行高度为 1，小标题约占 2 行，换栏后还要重印一次小标题。
    left = len(entries) + 2 * len({e.category for *_, e in entries}) + 4 - sum(room)
    if left > 0:
        room += [left // 3 + 3] * 3
    lines, column, used = [], 0, 0

    def turn():
        nonlocal column, used
        if column == 0:
            lines.extend([r"\IndexEnvironment", r"\begin{Verbatim}", environment().rstrip(),
                          r"\end{Verbatim}"])
        column, used = column + 1, 0

    last = ""
    for i, no, e in entries:
        fresh = e.category != last
        if column + 1 < len(room) and used + 1 + 3 * fresh > room[column]:
            turn()
            lines.append(r"\IndexPage" if column % 3 == 0 else r"\IndexBreak")
        if fresh or not used:
            suffix = "" if fresh else "（续）"
            lines.append(rf"\IndexCat{{{no.split('.')[0]}}}{{{CATEGORIES[e.category]}{suffix}}}")
            used += 2
        lines.append(rf"\IndexRow{{{i}}}{{{no.split('.')[1]}}}{{{tex(e.title)}}}{{{fast.get(no, '')}}}")
        used, last = used + 1, e.category
    if column == 0:
        turn()
    return lines


def printed(items):
    """印刷顺序。正常版在前，优化版集中放在书末，不打算带优化版时可以少印这部分。"""
    return sorted(items, key=lambda x: x[1].endswith("F"))


def pick_page(items):
    """目录后面单独一页，按题面说法查模板，分三栏。"""
    table = picks(items)
    height = -(-sum(len(v) + 2 for v in table.values()) // 3) + 2
    if height > 80:
        raise ValueError("速查表超过一页，请删减 docs/pick.tsv")
    lines, used, column = [r"\PickStart"], 0, 0
    for kind, found in table.items():
        if column < 2 and used + min(len(found), 3) + 2 > height:
            lines.append(r"\IndexBreak")
            used, column = 0, column + 1
        lines.append(rf"\PickCat{{{tex(kind)}}}")
        used += 2
        for words, i, no, _ in found:
            if column < 2 and used >= height:
                lines += [r"\IndexBreak", rf"\PickCat{{{tex(kind)}（续）}}"]
                used, column = 2, column + 1
            lines.append(rf"\PickRow{{{i}}}{{{no}}}{{{tex(words)}}}")
            used += 1
    return [*lines, r"\PickEnd"]


def manual(items, notes, ranks):
    deps = parts()
    refer = References(items)
    faster = {no[:-1]: (i, no) for i, no, *_ in items if no.endswith("F")}
    fast = sum(no.endswith("F") for _, no, *_ in items)
    count = f"{len(items) - fast} 种算法，{fast} 份优化版"
    lines = [rf"\IndexStart{{{count}}}{{{len(list(EXAMPLES.glob('*.cpp')))}}}", *index(items),
             r"\IndexEnd", *pick_page(items), r"\renewcommand{\PageEntries}{%"]
    for i, no, e, _ in printed(items):
        lines.append(rf"\OnPage{{{i}}}{{{no}}}{{{tex(e.title)}}}%")
    lines += ["}", r"\twocolumn", r"\BodySize"]
    appendix = False
    for i, no, e, code in printed(items):
        cat, offset = no.split(".")
        if no.endswith("F") and not appendix:
            appendix = True
            lines.append(r"\Chapter{F}{优化版}")
        if offset == "01":
            lines.append(rf"\Chapter{{{cat}}}{{{CATEGORIES[e.category]}}}")
        first = 0
        if deps.get(e.name):
            first = code.count("\n", 0, code.rindex(core_body(e.name))) + 1
            lines.append(rf"\CoreLine={first}")
        lines.append(rf"\Entry{{{i}}}{{{no}}}{{{tex(e.title)}}}{{{tex(e.stem)}}}{{%")
        for label, values in fields(e, notes, ranks):
            text = tex_field(values, lambda v, show: refer(e, v, show))
            lines.append(rf"\Field{{{label}}}{{{text}}}%")
        if no in faster:
            j, other = faster[no]
            lines.append(rf"\Field{{优化版}}{{\hyperref[item{j}]{{{other}，第 \pageref*{{item{j}}} 页。}}}}%")
        # 示例整体换栏，避免签名单独留在页底或右花括号落在下一页。
        body, call = code.rstrip().rsplit("\nsigned main()", 1)
        lines += ["}", *groups(body.rstrip(), first),
                  r"\vskip 2pt\vbox\bgroup", r"\begin{Verbatim}", "signed main()" + call,
                  r"\end{Verbatim}", r"\egroup", rf"\label{{end{i}}}"]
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


def markdown(items, notes, ranks):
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
        rows = [(i, no, e) for i, no, e, _ in items if e.category == cat]
        lines += [f"### {label} · {len(rows)}", "",
                  "　".join(f"[{no} {md(e.title)}](#a{i})" for i, no, e in rows), ""]
    lines += ["## 按题面查找", "", "先看题目像哪一句，再点进去看“干什么用”确认。", "",
              "| 大类 | 题面怎么说 → 用哪个模板 |", "|---|---|"]
    for kind, found in picks(items).items():
        cells = "<br>".join(f"{md(words)} → [{no} {md(title)}](#a{i})" for words, i, no, title in found)
        lines.append(f"| {md(kind)} | {cells} |")
    lines += ["", "## 按难度查找", "",
              "第一次学就从入门开始，每个条目的“难度”一行写了要先学什么。"
              "术语看不懂时查[新手指南](docs/beginner.md)。", ""]
    for level in LEVELS:
        picked = [(i, e) for i, _, e, _ in items if ranks[e.name][0] == level]
        lines += [f"**{level}（{len(picked)} 项）**　"
                  + " · ".join(f"[{md(e.title)}](#a{i})" for i, e in picked), ""]
    for i, no, e, code in items:
        if no.endswith(".01"):
            lines += [f'<a id="{e.category}"></a>', "", f"## {CATEGORIES[e.category]}", ""]
        if not suites[e.name]:
            raise ValueError(f"{e.name} 缺少配套测试")
        lines += [f'<a id="a{i}"></a>', "", f"### {no}　{md(e.title)}", "",
                  f"[`{e.name}.hpp`](algo/{e.name}.hpp) · {len(code.splitlines())} 行（含主函数）"
                  " · [公共环境](#公共环境) · [返回索引](#分类索引)", ""]
        for label, values in fields(e, notes, ranks):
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
        out.append(f"| {i} | {link} | {md(title)} | [{Path(target).name}](../{target}) | "
                   f"{md(note)} | {md(tests)} |")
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


def inspect_pdf(pdf, items):
    env = dict(os.environ, LC_ALL="C")
    info = subprocess.check_output(["pdfinfo", pdf], env=env)
    if b"(A4)" not in info:
        raise ValueError("手册纸张不是 A4")
    text = subprocess.check_output(["pdftotext", "-layout", pdf, "-"]).decode()
    pages = [p for p in text.split("\f") if p.strip()]
    heads = (i for i, p in enumerate(pages) if items[0][1] in p.lstrip().splitlines()[0])
    start = next(heads, 0)
    # 目录之后还有一页速查表。
    if start != index(items).count(r"\IndexPage") + 2:
        raise ValueError("目录页数与预计不符，正文没有从速查表后一页开始")
    for i, page in enumerate(pages[1:], 2):
        header = "".join(page.lstrip().splitlines()[0].split())
        if "回到目录" not in header or not header.endswith(str(i)):
            raise ValueError(f"第 {i} 页页眉或页码缺失")
    targets = subprocess.check_output(["pdfinfo", "-dests", pdf]).decode()
    anchors = {line.split('"')[1]: line.split('"')[0].split()
               for line in targets.splitlines() if '"' in line}
    for i, no, *_ in items:
        pos = anchors.get(f"algo{i}.1")
        if not pos:
            raise ValueError(f"PDF 模板书签缺失 {no}")
        if no.endswith(".01") and anchors.get(f"chapter{no[:2]}.0") != pos:
            raise ValueError(f"PDF 章节书签没有对准首项 {no}")
    # 144 dpi 下 A4 宽约 1191 像素。公共环境单独印在目录第一栏。
    first = subprocess.check_output(["pdftotext", "-layout", "-l", "1", "-r", "144",
                                     "-W", "395", "-H", "1684", pdf, "-"]).decode()
    if "".join(environment().split()) not in "".join(first.split()):
        raise ValueError("PDF 目录缺少公共环境")
    # 跳过目录和页眉，逐页按左右栏还原阅读顺序。
    columns = []
    for x in (0, 595):
        cmd = ["pdftotext", "-layout", "-f", str(start + 1), "-r", "144", "-x", str(x),
               "-y", "69", "-W", "595", "-H", "1572", pdf, "-"]
        columns.append(subprocess.check_output(cmd).decode().split("\f"))
    # PDF 阅读器会重建空白，逐段按正文顺序核对其余字符。
    chunks = ["".join(col.split()) for pair in zip(*columns, strict=True) for col in pair]
    cuts = [0]
    for col in chunks:
        cuts.append(cuts[-1] + len(col))
    body = "".join(chunks)
    if "#include<bits/stdc++.h>" in body or body.count("signedmain()") != len(items):
        raise ValueError("PDF 正文重复公共环境或模板数与源码不符")
    pos = 0
    for _, no, entry, code in printed(items):
        expected = "".join(code.split())
        pos = body.find(expected, pos)
        if pos < 0:
            raise ValueError(f"PDF 与源码不符 {no} {entry.name}")
        pos += len(expected)
        call = pos - len(expected) + expected.rindex("signedmain()")
        if any(call < b < pos for b in cuts):
            raise ValueError(f"PDF 调用示例跨栏 {no} {entry.name}")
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
    ranks = levels(entries)
    output = {
        ROOT / (TITLE + ".md"): markdown(items, notes, ranks),
        DOCS / "migration.md": migration_md(migration(entries)),
        EXAMPLES / "README.md": examples_md(),
    }
    text = manual(items, notes, ranks)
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
