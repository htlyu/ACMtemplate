"""核对研究清单、实测样本、旧条目及当前真实导出，生成不参与排版的实验记录。"""

import argparse
import hashlib
import runpy
import os
import re
import shlex
import subprocess
from collections import Counter, defaultdict
from dataclasses import dataclass

from catalog import CATEGORIES, DOCS, catalog, migration, rows
from compare import (ARCHIVE, BATCHES, DATA, FLAGS, INDEX, MODES, RESULTS, STUDIES, baseline,
                     current, digest, milliseconds, read_archive, summarize, workload)
from docs import sources_by_algorithm
from paste import ROOT, body, environment, for_template, order, parts, snippet, sync
from problems import validate as verified_examples
from verify import sources
from trace_compare import TRACE

# 保留字面量内的斜杠和星号。数字中的分隔撇号不启动字符字面量。
TOKENS = re.compile(
    r'R"(?P<tag>[^()\\\s]{0,16})\(.*?\)(?P=tag)"|"(?:[^"\\]|\\.)*"'
    r"|(?<!\w)'(?:[^'\\\n]|\\.)+'|(?P<comment>//[^\n]*|/\*.*?\*/)", re.S)
ACCESS = re.compile(r"\b(?:private|public|protected)\s*:")
AGENTS = {"cedar", "saffron", "river"}
EXPERIMENTS = DOCS / "experiments"


def code(text):
    return TOKENS.sub(lambda m: " " if m["comment"] else m.group(), text)


def size(text):
    stripped = code(text)
    return sum(bool(s.strip()) for s in stripped.splitlines()), len("".join(stripped.split()))


def length(text):
    return "%d/%d" % size(text)


@dataclass
class Research:
    key: str
    batch: str
    group: str
    author: str
    review: str
    targets: str
    choice: str
    brief: str
    proof: str
    why: str
    workload: str
    tests: str
    reference: str
    examined: str

    @property
    def names(self):
        return self.targets.split()

    @property
    def name(self):
        return INDEX[self.key]["name"]

    @property
    def measured(self):
        return not self.workload.startswith("免计时")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def programs():
    by_id = defaultdict(list)
    for program, item in sources().items():
        require(item["ids"] and len(set(item["ids"])) == len(item["ids"]) and item["san"],
                f"{program} 的独立验证缺少编号或消毒用例")
        for key in item["ids"]:
            require(key in INDEX and key != "151", f"{program} 编号不符")
            by_id[key].append(program)
    return by_id


def census(research, entries):
    require(environment() == ARCHIVE["env"], "当前公共环境与实验快照不同")
    require(list(INDEX) == [f"{i:03}" for i in range(1, 180)], "基线原编号不连续")
    require([r.key for r in research] == list(INDEX), "研究清单缺项、重复或顺序错误")
    by_name = {e.name: e for e in entries}
    targets = Counter(n for r in research for n in r.names)
    require(set(by_name) == targets.keys() and max(targets.values()) == 1,
            f"新落点缺失或重复 {set(by_name) ^ targets.keys()} {targets.most_common(1)}")
    for r in research:
        require({r.author, r.review} < AGENTS and r.author != r.review,
                f"{r.key} 需要不同的研究与复核人员")
        require(r.choice in {"保留", "改写", "整理", "兼容"}, f"{r.key} 缺定稿结论")
        original = INDEX[r.key]
        blocks = [] if original["blocks"] == "-" else list(map(int, original["blocks"].split(",")))
        assigned = [i for n in r.names for i in by_name[n].ids]
        require(sorted(assigned) == sorted(blocks), f"{r.key} 旧代码块迁移不符")
        same = digest(snippet([r.name])) == original["paste"]
        if r.key == "151":
            require(not r.measured and r.choice == "兼容", "151 只复核既有功能")
            continue
        old = ARCHIVE["body"][r.name]
        new = body(r.name)
        norm = lambda text: "".join(ACCESS.sub("", code(text)).split())
        if r.choice == "改写":
            require(norm(old) != norm(new) or len(r.names) > 1,
                    f"{r.key} 仅改注释、排版或可见性不计改写")
        if r.choice == "保留":
            require(norm(old) == norm(new), f"{r.key} 保留项本体已改动")
        if same:
            require(r.choice != "改写", f"{r.key} 导出完全一致")
    for name in by_name:
        require(not ACCESS.search(code(body(name))), f"{name} 仍有访问限定")
    known = {p.stem for p in DATA.glob("*.inc")}
    require({r.key for r in research if r.measured} == {k[:3] for k in known},
            "计时覆盖与清单不符")
    require(all(k[:3] in known for k in known), "用途对照缺完整入口")
    need = set(INDEX) - {"151"}
    require(need == set(programs()), f"缺研究复核程序 {sorted(need - set(programs()))}")
    require(len(migration(entries)) == 229, "迁移数不符")
    return by_name


def validate(result, versions, counts=None):
    """锁定实际参测源、负载、公共测量器、基线和每个版本的重复次数。"""
    require(result["flags"] == FLAGS and result["seed"] == 20261224 and result["repeat"] >= 5,
            "参数不符")
    require(result["probe"] == digest((DATA / "probe.hpp").read_text()), "计时器已改变")
    hashes = defaultdict(dict)
    workloads = {}
    for tag, batch in versions.items():
        for key, source, work in batch:
            require(key[:3] in INDEX and key[:3] != "151", f"编号不符 {key}")
            if tag == "old":
                require(source.strip() == baseline(key).strip(), f"{key} 对照版本不符")
            require(tag not in hashes[key], f"{key} 重复测量 {tag}")
            require(workloads.setdefault(key, work) == work, f"{key} 输入代码不一致")
            hashes[key][tag] = digest(source + work)
    require(hashes == result["hashes"], "计时后源码、负载或候选已改变，请复测")
    measured = defaultdict(list)
    for sample in result["samples"]:
        key = sample["job"]
        require(key in hashes and sample["mode"] == len(measured[key]), f"{key} 工况次序错误")
        require(type(sample["checksum"]) is int and 0 <= sample["checksum"] < 1 << 64
                and sample["checksum"] != 14695981039346656037,
                f"{key} 结果校验为空")
        values = sample["samples"]
        require("old" in values and len(values) >= 2 and values.keys() == hashes[key].keys(),
                f"{key} 版本不完整")
        require(len({mid >= 0 for series in values.values() for _, mid, _ in series}) == 1,
                f"{key} 构造与查询分段不一致")
        for tag, series in values.items():
            require(len(series) == result["repeat"] and
                    all(type(total) is type(mid) is type(peak) is int and
                        -1 <= mid <= total and total > 0 and peak > 0 for total, mid, peak in series),
                    f"{key} {tag} 样本不全或取值不合法")
        measured[key].append(sample)
    for key in hashes:
        require(len(measured[key]) == (counts.get(key, 3) if counts is not None
                                       else len(measured[key])) and len(measured[key]) >= 3,
                f"{key} 缺少典型、大规模或退化样本")
    return measured


def trace_count(result):
    replay = read_archive(TRACE)
    require(all(result[k] == replay[k] for k in ("compiler", "flags", "hashes", "probe")),
            "逐字输出检查和计时的编译环境或源码不同，请重新记录")
    seen = replay["trace"]
    require(len(result["samples"]) == len(seen), "逐字输出工况数不同")
    for item in result["samples"]:
        key = f"{item['job']}/{item['mode']}"
        row = seen[key]
        times = BATCHES.get(item["job"])
        n = times[item["mode"]] if times else 1
        require(type(row["words"]) is int and row["words"] > 0 and row["words"] % n == 0
                and type(row["split"]) is bool and row["checksum"] == item["checksum"]
                and re.fullmatch(r"[0-9a-f]{64}", row["sha"])
                and row["sha"] != digest("")
                and all((mid >= 0) == row["split"] for series in item["samples"].values()
                        for _, mid, _ in series), f"{key} 逐字复验与计时不符")
    return sum(v["words"] for v in seen.values())


def coverage(research):
    notes = list(rows(EXPERIMENTS / "coverage.tsv", 3))
    expected = [r.key for r in research if r.key != "151"]
    require([key for key, _, _ in notes] == expected, "实验复核记录缺项或重复")
    lines = [
        "# 各负载核对了什么", "",
        "按原编号汇总正式工况。复读栏记录检查输入、计时分界及校验方法的人员。"
        "每组都在计时之外另跑一次。两版的输出字序列、分段位置以及计时开始时"
        "从生成器副本连续取出的 313 个字逐字节相同。"
        "字数只统计传给校验函数的 64 位字，含批量重放。部分多解问题先查可行性，再比较目标值。"
        "详情见[方法与复现](method.md)和[逐字记录](../../bench/compare/trace.json.xz)。", "",
        "151 仅沿用既有兼容性检查。其余不单独计时的项目在下表说明。", "",
        "| 原编号 | 复读 | 负载与工况数 | 输出字数 | 输入、结果与计时范围 |",
        "|---|---|---|---:|---|",
    ]
    trace = read_archive(TRACE)["trace"]
    counts = Counter(name.split("/")[0] for name in trace)
    words = Counter()
    for name, row in trace.items():
        words[name[:3]] += row["words"]
    by_id = {r.key: r for r in research}
    for key, reviewer, note in notes:
        require(reviewer in AGENTS and "|" not in note, f"{key} 复核记录格式不符")
        r = by_id[key]
        require(r.measured == (words[key] > 0), f"{key} 复核记录与计时范围不符")
        loads = "、".join(f"{k} × {n}" for k, n in sorted(counts.items()) if k.startswith(key))
        amount = f"{words[key]:,}" if r.measured else "—"
        cat = r.name.split("/")[0]
        link = f'<a id="load{key}"></a>[{key}]({cat}.md#id{key})'
        lines.append(f"| {link} | {reviewer} | {loads or '—'} | {amount} | {note} |")
    return lines


def timings():
    result = read_archive(RESULTS)
    paths = sorted(DATA.glob("*.inc"))
    versions = {tag: [(p.stem, src(p.stem), workload(p.stem)) for p in paths]
                for tag, src in [("old", baseline), ("new", current)]}
    measured = validate(result, versions, MODES)
    experiments = defaultdict(list)
    studies = read_archive(STUDIES)
    for name, study in studies.items():
        cases, record = study["cases"], study["result"]
        validate(record, cases)
        for key, tags in record["hashes"].items():
            experiments[key[:3]].append((name, key, ", ".join(t for t in tags if t != "old")))
    expected = {k[:3] for k in measured}
    require(set(experiments) == expected, f"候选实验与正式负载覆盖不同 {expected ^ experiments.keys()}")
    return result, measured, experiments, studies


def figures(s):
    med, high, peak, phases = summarize(s)
    suffix = f" ({milliseconds(phases[0])}+{milliseconds(phases[1])})" if phases else ""
    return f"{milliseconds(med)}/{milliseconds(high)}{suffix}", f"{peak:.2f}"


def program_timings():
    whole = runpy.run_path(str(DATA / "whole.py"))
    studies = read_archive(DATA / "lis_study.json.xz")
    labels = {
        "graph_colored_matching": ("顶点、边", ["多条同色链", "一条长链", "高次星形"]),
        "graph_spaced_cover": ("顶点、边", ["匹配加奇数起点边", "大匹配加奇数起点边", "星形"]),
        "graph_coprime_cards": ("卡片、最大值", ["随机数和 1", "复用七个质因子", "两面强制相同因子"]),
        "graph_lis": ("长度、组数", ["随机排列", "双层完全相连", "双层交错"]),
    }
    lines = [
        "# 整题端到端对照", "", "[总表](../optimization.md) · [独立整题对拍](problems.md) · "
        "[负载与校验](../../bench/compare/whole.py)", "",
        "单位为毫秒和 MiB。时间从调用 Linux 的 `/usr/bin/time` 前计到进程退出，包含启动、"
        "完整读写和多测清理。峰值 RSS 取被测程序所有正式轮次的最大值。预热一次，"
        "每轮循环移动首个运行的版本，同一输入运行所有版本。小输入会受进程启动波动影响。", "",
        "染色匹配检查选择方案与最大权。覆盖题校验独立推导的间距。卡片题检查可行性。"
        "LIS 校验删点集合、代价和剩余最长上升子序列长度，核对每一项输出与基线相同。"
        "双层构造还要达到不交匹配给出的下界。随机小图的独立最优解检查见整题对拍。", "",
        "```sh", "python3 bench/compare/whole.py --repeat 6",
        "python3 bench/compare/whole.py --study --repeat 14",
        "python3 bench/compare/whole.py --show shared-queue", "```", "",
    ]
    for study, filename in [(False, "whole_results"), (True, "lis_study_results")]:
        record = read_archive(DATA / (filename + ".json.xz"))
        jobs = ["graph_lis"] if study else list(whole["SOURCE"])
        require(set(record["sources"]) == set(jobs) and record["repeat"] >= 5
                and record["flags"] == FLAGS and record["seed"] == whole["SEED"],
                f"{filename} 的程序或运行参数不完整")
        want = [(job, i) for job in jobs for i in range(3)]
        got = [(r["job"], r["mode"]) for r in record["results"]]
        require(got == want, f"{filename} 的工况不完整")
        title = "LIS 选型过程" if study else "定稿与原版"
        lines.extend([f"## {title}", "", f"[逐次样本](../../bench/compare/{filename}.json.xz) · "
                      f"{record['compiler']} · `{' '.join(record['flags'])}` · 核心 {record['cpu']} · "
                      f"种子 {record['seed']} · 预热后 {record['repeat']} 轮", ""])
        for job in jobs:
            code = {"old": whole["original"](job)}
            code.update(studies if study else {"new": (ROOT / "examples" / (job + ".cpp")).read_text()})
            require(record["sources"][job] == {t: digest(src) for t, src in code.items()},
                    f"{filename} 的 {job} 已改动，请重新计时")
            units, modes = labels[job]
            lines.extend([f"### [{job}](../../examples/{job}.cpp)", "",
                          f"| 输入 | {units} | 版本 | 中位/最慢 ms | RSS MiB |",
                          "|---|---|---|---:|---:|"])
            for r in record["results"]:
                if r["job"] != job:
                    continue
                mode = r["mode"]
                raw, _, size, expected = whole["data"](job, mode)
                require(r["input"] == hashlib.sha256(raw).hexdigest() and
                        list(size) == r["size"] and r["expected"] == expected and
                        code.keys() == r["samples"].keys() == r["output"].keys(),
                        f"{job} 工况 {mode} 输入、答案或版本不符")
                hashes = set(r["output"].values())
                require(all(re.fullmatch(r"[0-9a-f]{64}", stamp) for stamp in hashes) and
                        (job != "graph_lis" or len(hashes) == 1), f"{job} 工况 {mode} 输出异常")
                for tag in code:
                    series = r["samples"][tag]
                    require(len(series) == record["repeat"] and
                            all(n > 0 and mid == -1 and peak > 0 for n, mid, peak in series),
                            f"{job} 工况 {mode} 的 {tag} 缺少样本")
                    ms, rss = figures(series)
                    lines.append(f"| {modes[mode]} | {size[0]}、{size[1]} | {tag} | {ms} | {rss} |")
            lines.append("")
    return lines


def trial_lengths(studies):
    """复用同一套 clang-format 规则统计历史候选，原始参测源码仍按字节保留。"""
    unique = dict.fromkeys(code for s in studies.values() for rows in s["cases"].values()
                           for _, code, _ in rows)
    fmt = ROOT / ".build/tools/usr/bin/clang-format"
    tool = shlex.split(os.getenv("CLANG_FORMAT", str(fmt) if fmt.is_file() else "clang-format"))
    marker = "// ACM_COMPARE_SNIPPET_BREAK"
    codes = list(unique)
    # 分批避免启动数千个 clang-format 进程。分隔符独占一行，不计入长度。
    for i in range(0, len(codes), 64):
        chunk = codes[i:i + 64]
        text = ("\n" + marker + "\n").join(for_template(c) for c in chunk)
        output = subprocess.check_output([*tool, "--style=file", "--assume-filename=study.cpp"],
                                         input=text, text=True, cwd=ROOT)
        for key, part in zip(chunk, output.split(marker), strict=True):
            unique[key] = length(part)
    return unique


def cautions(group, key, work):
    """早期淘汰稿的计时不作为同功能比较依据。按实际测量的程序判定口径。"""
    notes = []
    times = re.search(r"constexpr int repeats\[\] = \{([0-9, ]+)\}", work)
    if times:
        notes += ["每份样本按工况顺序分别含 " + times[1].replace(", ", "、") + " 次完整运行。"]
    if key in ("012", "012a", "012r") and group.startswith("chainmix"):
        notes += ["这里的输入序列固定，部分候选在进程启动或建表时按时钟取乘数。"
                  "定稿在表外另行固定生成器种子，随机常数只作抽样比较。"]
    if key == "012r" and "round < 3" in work:
        notes += ["三档各做 3 轮插入、查询、清空。定稿把最短的第三档增至 36 轮，"
                  "请在同一组内比较。"]
    if key in ("040p", "040v", "040d", "040x"):
        empty = {"signedmerge15": "active", "signedmerge16": "active",
                 "signedmerge17": "active、join、flat、contig、raw、deque、dual、fast、window",
                 "signedmerge18": "raw、short"}
        if group in empty:
            notes += [empty[group] + " 使用 rend()−1，输入连占位都没有时迭代器越界。"
                      "本组输入均含占位，不能据此推出空数组也安全。"]
    if key in ("047", "047w") and "watch.stop()" not in work:
        notes += ["这一轮只核查询输出。末次查询后的修改另由定稿停表后逐点重建，见 blocks-whole。"]
    if group in ("knap140", "knap140b") and key == "140e":
        notes += ["校验失效。旋转异或使工况 0 和 1 整段抵消，这两组数据作废。"
                  "替换为旋转加并重测，见 check140e 与 submask-mutations。"]
    if key in ("109", "109m") and "随机二分图可有多个完美匹配" not in work:
        notes += ["工况 0 的最大匹配不唯一，初始有 1068 条边的流量不同。"
                  "该工况仅供回溯，公平比较见固定对角满流的 flowreturn10 与定稿。"]
    if key == "101t" and "MinCostFlow<long double> f(n);" in work:
        notes += ["此轮按各自默认容差调用，不能把版本间的默认值差异计作提速。"
                  "显式同为零见 pricecommon 与定稿。"]
    if group in ("pricelast1", "pricelast2", "pricelast3") and key.startswith("101"):
        notes += ["早期移价和浮点逐项判等只作筛选。叶端移价须同步修正首轮价格，"
                  "同值的展开也可能不同。正容差下可能改变送流或负环结果，见 fee-initial-case、"
                  "fee-initial-cycle 与 fee-equality-case。"]
    if key in ("091", "091f", "093", "093q") and "q.emplace(d[1] = 0" in work:
        notes += ["仅用点 1 校验可达部分，091f 的工况 2 只到自身。定稿停表后用多源重验全部原点。"]
    if key in ("144", "144m", "144d") and work.find("LowerHull h;") < work.find("watch.start();"):
        notes += ["此轮空包构造在表外，旧 deque 首次分配漏计。构造移入计时后另测 check144。"]
    if key in ("178", "178s", "178w") and "watch.stop()" not in work:
        notes += ["含整表哈希和析构。定稿与 closerows5 在返回可达行后立即停表。"]
    if key == "128b":
        notes += ["该压力只检查不同子串数、根和第一层。另有 128h 将每条 Trie 边重放到深层并核对闭式计数。"]
    if key in ("121", "122"):
        notes += ["工况 1 主要为未命中，另见同规模植入命中的 " + key + "h。"]
    if re.fullmatch(r"cost[1-7]", group) and key.startswith("101"):
        notes += ["前期选型只适用于本组价域。不能由此推到 i128 两端、极端抵消或一般实数环。"]
    if group == "cost8":
        notes += ["plus、precise、fast、merge 限定两个分量，嵌套抵消下均错选 35 组、误拒 22 组。"
                  "不可据此选实数费用流。见 cost-counterexamples。"]
    if group == "cost9":
        notes += ["本组只测整数上下界组合，plus、precise 的实数核均已被反例淘汰。"]
    if group in ("cost10", "cost13", "cost15", "cost17", "cost19", "costexact",
                 "costguard", "costprice"):
        notes += ["历史展开实验。仅过本组输入不足以保证舍入中点、近最大值比较及乘法残差的正确性。"
                  "极限约束及淘汰过程见方法页的费用流反例。"]
    if group in ("costedge", "costloop", "costself") and key not in ("101", "101b"):
        notes += ["thin 在先付负最大值再付正乘积时可能溢出，整批须拆半夹住残差。"
                  "只处理已到达点的溢出也会错判负自环，见 price-loop 与 price-fifo。"]
    if group.startswith("priceshort") and group in ("priceshort2", "priceshort3"):
        notes += ["只追单路的短版在三段各 2048 条同价弧上要反复求路。"
                  "见 price-shorter-ops 中的逐次计数。"]
    if group == "segmentaudit1":
        notes += ["lift、tight、packed 的差量可能超过 64 位。五个数、两次区间加即可触发，见 segment-power。"]
    if group == "div59":
        notes += ["flat 和 short 在未被查询的大容量也会计算窄和，合法输入可能触发有符号溢出。见 divide-final。"]
    if group == "search166r":
        notes += ["只保存上次前驱的迭代可能漏掉零代价路线。四点即可出错。"]
    if group in ("search166rb", "search166rc"):
        notes += ["修复零代价特例还不足以保护相邻正比值。CDQ 与李超树依赖单交点，浮点舍入下证据不足。"]
    if key == "145w" and "2 * (i % 2)" not in work:
        notes += ["工况 1 路径虽整段传播，但答案恒为 8。另测 check145，修改后逐次为 8 或 9。"]
    if group == "io171":
        notes += ["部分缓冲尾界曾触发 GCC 15 的潜在越界警告。后续版本为分隔符显式预留末格。"]
    if group == "io172":
        notes += ["pick、split 用临时输入流，提取器重定向到另一条流时把 42 读成 7。仅 move 采用命名流。"]
    if group == "invdeep8":
        notes += ["signed 用有符号减法代替精确下整，1 和 2 交替会使分区退化为平方级，见 inversions-floor。"]
    if group == "tables178n":
        notes += ["pending、promise、paid、delay 的整行合并不满足传递约简界，见 closure-bound。"]
    if group == "zpress1":
        notes += ["put 在赋值两侧同时读写下标。GNU++20 有顺序保证，仍可能触发编译警告，定稿避免这一写法。"]
    return [x for note in notes for x in [note, ""]]


def trials(studies):
    widths = trial_lengths(studies)
    files = {}
    for group, study in studies.items():
        result = study["result"]
        cases = study["cases"]
        loads = {k: w for k, _, w in cases["old"]}
        lengths = {(key, tag): widths[code] for tag, jobs in cases.items()
                   for key, code, work in jobs}
        for key, tags in result["hashes"].items():
            cat = INDEX[key[:3]]["name"].split("/")[0]
            path = EXPERIMENTS / "candidates" / (cat + ".md")
            if path not in files:
                files[path] = [
                    f"# {CATEGORIES[cat]}候选对照", "",
                    f"[定稿和选型](../{cat}.md) · [测量方法](../method.md) · "
                    "[实验存档](../../../bench/compare/studies.json.xz)", "",
                    "此处保留各轮实测时的接口与依赖。old 始终是冻结的原始实现，"
                    "pick 是当轮主候选。选型和最终数据以定稿表为准。工况从 0 开始。"
                    "时间为中位数/最慢值，括号内为分阶段中位数。峰值内存含输入和校验。"
                    "完整片段按排版后的非空代码行/非空白字符计。", "",
                    "在仓库根目录运行下列命令。把 GROUP、KEY、TAG 分别换成标题中的实验名、"
                    "负载编号和表内版本名，省去 --history 即可重新计时。", "",
                    "```sh", "python3 tools/compare.py --study GROUP --history KEY",
                    "python3 tools/compare.py --study GROUP --show TAG KEY", "```", ""]
            lines = files[path]
            lines.extend([f'<a id="{group}-{key}"></a>', "", f"## {group} · {key}", "",
                          f"[原编号 {key[:3]}](../{cat}.md#id{key[:3]}) · "
                          f"{result['compiler']} · 预热后交替 {result['repeat']} 次", "",
                          *cautions(group, key, loads[key]),
                          "| 版本 | 完整片段 | 工况 | ms | MiB | 校验值 |",
                          "|---|---:|---:|---:|---:|---:|"])
            for row in result["samples"]:
                if row["job"] != key:
                    continue
                for tag in tags:
                    ms, rss = figures(row["samples"][tag])
                    lines.append(f"| {tag} | {lengths[key, tag]} | {row['mode']} | "
                                 f"{ms} | {rss} | {row['checksum']} |")
            lines.append("")
    return files


def change(r):
    name = r.name
    if r.key == "151":
        old, full = INDEX[r.key]["core_size"], INDEX[r.key]["paste_size"]
    else:
        old = length(ARCHIVE["body"][name])
        full = length(for_template(baseline(r.key)))
    return old, length(body(name)), full, length(snippet([name]))


def table(items, key):
    title = [f"**[{key}](../../bench/compare/{key}.inc)**", "",
             "| 工况 | 原 ms | 现 ms | 原 MiB | 现 MiB | 校验值 |",
             "|---|---:|---:|---:|---:|---:|"]
    for row in items:
        a, b = (figures(row["samples"][v]) for v in ("old", "new"))
        title.append(f'| {row["mode"]} | {a[0]} | {b[0]} | {a[1]} | {b[1]} | {row["checksum"]} |')
    return title + [""]


def problem_index(report):
    """整题涉及的内嵌依赖也能定位到各自的真值程序。"""
    lines = [
        "# 整题独立对拍", "",
        "[逐项实验](../optimization.md) · [整题索引](../../examples/README.md) · "
        "[输入与校验代码](../../tests/problems) · [源码指纹及执行次数](../../bench/compare/programs.json)", "",
        "每个种子重新生成输入，启动完整可提交程序。固定答案按空白分词核对，"
        "多解题由真值程序检验可行性和目标值。表中次数是实际进程调用数，"
        "含同一随机输入的变换、重排等重复核验。每道题每个种子至少执行一次。", "",
        "单组可运行 `make problems GROUPS=beats ROUNDS=1000`。"
        "指定种子可用 `python3 tools/problems.py beats --seed 20261224 --rounds 1`。"
        "失败输入、实际输出和标准错误写入 `.build/problems/组名/种子.json`。", "",
        "| 整题 | 独立真值 | 起始种子 | 轮数 | 调用次数 |",
        "|---|---|---:|---:|---:|",
    ]
    graph = parts()
    groups = defaultdict(set)
    for group, stats in sorted(report.items()):
        for name, count in sorted(stats["runs"].items()):
            path = f"examples/{name}.cpp"
            for n in order(graph[path], graph):
                groups[n].add(group)
            lines.append(f'| [{name}](../../{path}) | [{group}](../../tests/problems/{group}.py) | '
                         f'{stats["seed"]} | {stats["rounds"]} | {count} |')
    return lines, groups


def entry(r, by_name, suites, measured, experiments, checks, groups):
    e = by_name[r.name]
    a, b, c, d = change(r)
    targets = "、".join(f"[`{n}`](../../algo/{n}.hpp)" for n in r.names)
    files = sorted({p for n in r.names for p in suites[n]})
    tests = "、".join(f"[{f.stem}](../../tests/{f.name})" for f in files)
    blocks = INDEX[r.key]["blocks"]
    out = [f'<a id="id{r.key}"></a>', "", f"## {r.key}　{e.title}", "",
           f"第 {r.batch} 批 · {r.group} · {r.author} 研究 · {r.review} 复核 · "
           f"原块 {blocks} · {targets}", "",
           f"**{r.choice}**　{r.brief}。本体 {a} → {b}，原入口完整导出 {c} → {d}。", "",
           f"{e.purpose.rstrip('。')}。{e.limits.rstrip('。')}。{e.complexity.rstrip('。')}。", "",
           f"**接口**　{e.interface.rstrip('。')}。", "",
           f"**思路**　{r.proof}", "", f"**取舍**　{r.why}", "",
           f"**独立复核**　{r.examined}", "",
           f"**验证**　{r.tests}　{tests}", "",
           f"**输入**　{r.workload}", ""]
    if r.key in checks:
        names = " ".join(sorted(checks[r.key]))
        out.extend([f"[负载、分段与输出核验](coverage.md#load{r.key})", ""])
        out.extend([f"独立重放 `make verify GROUPS=\"{names}\"`。", ""])
    tests = sorted(set().union(*(groups[n] for n in r.names)))
    if tests:
        out.extend([f'[整题对拍](problems.md) `make problems GROUPS="{" ".join(tests)}"`。', ""])
    if len(r.names) > 1:
        out.extend([f"按上述入口一起导出并去重依赖，共 {length(snippet(r.names))}。", ""])
    for n in r.names[1:]:
        x = by_name[n]
        out.extend([f"新增 `{n}`，本体 {length(body(n))}，含依赖 {length(snippet([n]))}。"
                    f"{x.purpose.rstrip('。')}。{x.limits.rstrip('。')}。{x.complexity.rstrip('。')}。",
                    "", f"{x.interface.rstrip('。')}。{x.idea.rstrip('。')}。", ""])
    for key in sorted(k for k in measured if k.startswith(r.key)):
        total = length(for_template(current(key)))
        if total != d:
            out.extend([f"负载 {key} 实际参测片段含依赖为 {total}。", ""])
        if key in BATCHES:
            times = "、".join(map(str, BATCHES[key]))
            out.extend([f"负载 {key} 各工况每份样本依次为 {times} 次完整运行的计时之和。", ""])
        out.extend(table(measured[key], key))
    if r.key in experiments:
        cat = r.name.split("/")[0]
        items = "、".join(f"[{g} · {key}](candidates/{cat}.md#{g}-{key})"
                          for g, key, tags in experiments[r.key])
        out.extend([f"**候选实验**　{items}。", ""])
    if not r.reference.startswith("自推") or len(r.reference) > 4:
        out.extend([f"**来源**　{r.reference}", ""])
    return out


def movement(left, right):
    # 按原始纳秒和 KiB 作整数比较，恰好增减一成仍算在一成内。
    def twice_median(series):
        times = sorted(t for t, _, _ in series)
        return times[(len(times) - 1) // 2] + times[len(times) // 2]

    old, new = twice_median(left), twice_median(right)
    flag = "slow" if 10 * new > 11 * old else "fast" if 10 * new < 9 * old else "close"
    peak = 10 * max(t[2] for t in right) > 11 * max(t[2] for t in left)
    return flag, peak


def overview(research, entries, result, measured, experiments, report):
    counts = Counter(r.choice for r in research)
    timed = sum(r.measured for r in research)
    versions = {trial[0] for samples in experiments.values() for trial in samples}
    movements = Counter()
    for tests in measured.values():
        for row in tests:
            flag, _ = movement(row["samples"]["old"], row["samples"]["new"])
            movements[flag] += 1
    summary = "、".join(f"{kind} {counts[kind]}" for kind in ["改写", "保留", "整理", "兼容"])
    total = sum(sum(s["runs"].values()) for s in report.values())
    programs = sum(len(s["runs"]) for s in report.values())
    old_sizes = [tuple(map(int, change(r)[0].split("/"))) for r in research]
    new_sizes = [size(body(e.name)) for e in entries]
    def combined(sizes):
        return "/".join(f"{sum(column):,}" for column in zip(*sizes))
    lines = [
        "# ICPC 模板逐项实验", "",
        f"原始 {len(research)} 项逐一对应 {len(entries)} 个入口，{summary}。"
        f"逐项计时 {timed} 项，含不同用途共 {len(measured)} 组负载、"
        f"{len(result['samples'])} 个工况，另保存 {len(versions)} 组候选实验。"
        f"另有[逐字比对](../bench/compare/trace.json.xz)共 {trace_count(result):,} 个 64 位输出字。"
        f"[{programs} 道整题](experiments/problems.md)共完成 {total:,} 次进程对拍。"
        "原编号与 [229 个旧代码块](migration.md)的编号分开记录。", "",
        "[实验方法、重放与反例](experiments/method.md) · [逐项负载复核](experiments/coverage.md) · "
        "[整题计时](experiments/program-timings.md) · [接口变动](experiments/interfaces.md) · [研究清单](research.tsv) · "
        "[候选存档](../bench/compare/studies.json.xz) · [原始样本](../bench/compare/results.json.xz)", "",
        f"在 {result['model']}，{result['compiler']}，`-std=gnu++20 -O2` 上固定核心 {result['cpu']}。"
        f"预热后交替运行 {result['repeat']} 次，逐次检查结果。下表列工况 0 的中位总耗时和最高 RSS。"
        "点击原编号可查其余工况、最慢样本、构造与查询分项、证明、反例、作者及独立复核。", "",
        "长度按非空代码行/非空白字符计，不含公共环境和注释。粘贴列按原入口实际导出，计入依赖。"
        "若工况 0 使用了不同的定稿片段，在粘贴列括号里另列其实际长度。"
        "功能拆开后的组合成本详见对应条目。箭头由原版指向定稿。"
        f"各入口本体只计一次，全库合计 {combined(old_sizes)} → {combined(new_sizes)}，含拆出的辅助实现。", "",
        f"在所有工况中，{movements['fast']} 个中位耗时下降超过一成，"
        f"{movements['close']} 个变化在一成内，{movements['slow']} 个上升超过一成。"
        "这个阈值只用于筛查，较小差异可能来自系统波动，不能据此认定统计显著。"
        "[查看回退清单](experiments/regressions.md)。", "",
        "| 原编号 | 原入口 | 结论 | 本体 | 粘贴 | ms | MiB |",
        "|---|---|---|---:|---:|---:|---:|",
    ]
    for r in research:
        a, b, c, d = change(r)
        ms = rss = "见验证"
        if r.measured:
            used = length(for_template(current(r.key)))
            if used != d:
                d += f"（参测 {used}）"
            x, y = (summarize(measured[r.key][0]["samples"][v]) for v in ("old", "new"))
            ms = f"{milliseconds(x[0])}→{milliseconds(y[0])}"
            rss = f"{x[2]:.2f}→{y[2]:.2f}"
        cat, name = r.name.split("/")
        lines.append(f"| [{r.key}](experiments/{cat}.md#id{r.key}) | `{name}` | "
                     f"{r.choice} · {r.brief} | {a}→{b} | {c}→{d} | {ms} | {rss} |")
    return lines


def regressions(measured):
    lines = ["# 回退工况", "", "只筛查中位总耗时或峰值 RSS 增加超过 10% 的工况。"
             "标为重叠表示两版的最小到最大耗时区间相交。"
             "耗时未超过 1 ms 的样本受计时与进程噪声影响较大。原编号链接到选型与完整数据。", "",
             "| 编号与工况 | 原 ms | 现 ms | 原 MiB | 现 MiB | 耗时区间 |",
             "|---|---:|---:|---:|---:|---|"]
    for key, cases in sorted(measured.items()):
        for row in cases:
            left, right = (row["samples"][v] for v in ("old", "new"))
            flag, peak = movement(left, right)
            if flag != "slow" and not peak:
                continue
            x, y = summarize(left), summarize(right)
            overlap = min(max(a[0] for a in z) for z in (left, right)) >= max(
                min(a[0] for a in z) for z in (left, right))
            cat = INDEX[key[:3]]["name"].split("/")[0]
            lines.append(f"| [{key}/{row['mode']}]({cat}.md#id{key[:3]}) | {milliseconds(x[0])} | "
                         f"{milliseconds(y[0])} | {x[2]:.2f} | {y[2]:.2f} | "
                         f"{'重叠' if overlap else '分离'} |")
    return lines


def documents(research, entries, result, measured, experiments, studies):
    suites, _ = sources_by_algorithm()
    report = verified_examples()
    examples, groups = problem_index(report)
    by_name = {e.name: e for e in entries}
    pages = {DOCS / "optimization.md": overview(research, entries, result, measured, experiments, report),
             EXPERIMENTS / "coverage.md": coverage(research),
             EXPERIMENTS / "regressions.md": regressions(measured),
             EXPERIMENTS / "problems.md": examples,
             EXPERIMENTS / "program-timings.md": program_timings()}
    pages.update(trials(studies))
    checks = programs()
    for category, title in CATEGORIES.items():
        lines = [f"# {title}逐项实验", "",
                 "[总表](../optimization.md) · [方法与命令](method.md) · [接口](interfaces.md)", "",
                 "行数/字符数已排除注释与空白。计时列为中位数/最大值，括号内为前后两阶段各自的中位数。"
                 "内存取所有计时轮的最高 RSS。工况从 0 起，与输入说明按序对应。", ""]
        for r in research:
            if r.name.startswith(category + "/"):
                lines += entry(r, by_name, suites, measured, experiments, checks, groups)
        pages[EXPERIMENTS / f"{category}.md"] = lines
    return {path: "\n".join(lines).rstrip() + "\n" for path, lines in pages.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="只比较，不写回生成结果")
    args = parser.parse_args()
    sync()
    entries = catalog()
    research = [Research(*row) for row in rows(DOCS / "research.tsv", 14)]
    census(research, entries)
    result, measured, experiments, studies = timings()
    pages = documents(research, entries, result, measured, experiments, studies)
    for path, text in pages.items():
        if args.check:
            require(path.is_file() and path.read_text() == text, f"实验记录过期 {path}")
        else:
            path.parent.mkdir(exist_ok=True)
            path.write_text(text)
    kinds = Counter(r.choice for r in research)
    print(f"覆盖 {len(research)} 个原编号，{len(entries)} 个现入口，{len(migration(entries))} 个旧块，"
          f"{len(measured)} 组负载，{len(result['samples'])} 个工况")
    print("，".join(f"{k} {n}" for k, n in sorted(kinds.items())))


if __name__ == "__main__":
    main()
