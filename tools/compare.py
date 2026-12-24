"""按原编号公平复测。一份输入、一个实现、一个独立进程，先编译再串行运行。"""

import argparse
import contextlib
import fcntl
import hashlib
import json
import lzma
import os
import platform
import shlex
import statistics
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from paste import ROOT, body, environment, for_template, parts, render, sync

DATA = ROOT / "bench/compare"
BUILD = ROOT / ".build/compare"
ARCHIVE = json.loads(lzma.decompress((DATA / "baseline.json.xz").read_bytes()))
INDEX = {f"{e['id']:03}": e for e in ARCHIVE["index"]}
ORIGINAL = {e["name"]: e["deps"] for e in INDEX.values()}
FLAGS = ["-std=gnu++20", "-O2", "-Wall", "-Wextra"]
MODES = {"001": 4, "002": 4, "003": 4, "006": 4, "011": 4, "012": 4,
         "123": 6, "125": 7}
# 一次样本内同一输入的执行次数。阶段计时逐次相加，校验覆盖每一次。
BATCHES = {
    "005": (1, 1, 3),
    "005a": (1, 1, 4),
    "006": (1, 1, 3, 1),
    "012": (1, 1, 16, 1),
    "012r": (8, 24, 1),
    "020": (1, 1, 3),
    "027": (3, 1, 1),
    "035": (12, 4, 1),
    "035o": (6, 4, 1),
    "056w": (1, 1, 3),
    "059s": (8, 6, 8),
    "059w": (1, 4, 1),
    "062": (3, 1, 1),
    "075h": (1, 1, 6),
    "077": (1, 1, 20),
    "077b": (24, 24, 24),
    "077c": (24, 12, 16),
    "077d": (32, 8, 1),
    "077e": (12, 8, 12),
    "077g": (8, 1, 1),
    "077s": (1, 1, 16),
    "077x": (1, 12, 16),
    "078": (1, 1, 3),
    "078c": (1, 1, 3),
    "079r": (1, 3, 3),
    "080k": (1, 8, 24),
    "081": (1, 1, 12),
    "081d": (4, 1, 1),
    "081g": (4, 192, 1),
    "094": (1, 1, 16),
    "095": (3, 2, 3),
    "095a": (2, 3, 12),
    "096": (1, 1, 12),
    "096s": (12, 12, 1),
    "097": (1, 1, 6),
    "100": (1, 1, 16),
    "101": (1, 6, 1),
    "101b": (12, 12, 1),
    "101f": (1, 7, 1),
    "101h": (1, 4, 1),
    "101r": (1, 4, 1),
    "101t": (1, 6, 1),
    "101w": (1, 6, 1),
    "102": (1, 16, 1),
    "103": (1, 1, 8),
    "103d": (8, 2, 8),
    "104": (24, 18, 18),
    "105p": (1, 1, 4),
    "105t": (6, 1, 1),
    "106": (4, 2, 72),
    "107": (1, 20, 5),
    "108": (10, 8, 12),
    "109": (6, 4, 16),
    "109b": (48, 8, 16),
    "109h": (16, 6, 6),
    "109m": (4, 24, 16),
    "109q": (8, 4, 4),
    "112b": (1, 1, 6),
    "116m": (16, 5, 16),
    "117t": (1, 1, 3),
    "128b": (5, 1, 1),
    "128h": (5, 1, 1),
    "132": (8, 2, 2),
    "134p": (8, 8, 1),
    "138": (1, 1, 32),
    "138a": (1, 6, 4),
    "138w": (1, 6, 4),
    "140": (12, 1, 16),
    "140e": (4, 1, 4),
    "140h": (16, 1, 1),
    "140w": (8, 1, 1),
    "141": (48, 32, 32),
    "141a": (4, 1, 1),
    "141n": (8, 1, 1),
    "141r": (1, 8, 8),
    "141w": (32, 32, 32),
    "142": (2, 1, 12),
    "148k": (4, 2, 3),
    "148w": (4, 1, 1),
    "155": (3, 1, 1),
    "158": (16, 4, 2),
    "160": (1, 6, 1),
    "161": (1, 4, 1),
    "163": (2, 1, 2),
    "164p": (12, 12, 12),
    "165": (1, 1, 3),
    "165b": (5, 1, 1),
    "165e": (1, 1, 6),
    "165r": (1, 3, 3),
    "166": (4, 1, 1),
    "166f": (3, 1, 1),
    "166r": (6, 1, 1),
    "168": (1, 1, 16),
    "168c": (1, 24, 16),
    "168r": (1, 8, 16),
    "169": (1, 1, 5),
    "169s": (6, 2, 5),
    "176w": (1, 1, 3),
    "178": (4, 1, 1),
    "178w": (1, 1, 3),
    "179a": (1, 1, 3),
}
SELECT = {**dict.fromkeys(("040p", "040v", "040x", "040d"), "data_structure/purchase_counts"),
          "042l":"data_structure/dynamic_lca","101l":"graph/integer_cost_flow","166r":"misc/ratio_route","166p":"misc/ratio_route","167i":"misc/argmin_int","167d":"misc/argmin_int","153p":"math/positive_solutions","077q":"graph/spfa","140h":"dp/partition_cost","140x":"dp/partition_cost","137h":"dp/knapsack_group","137":"dp/knapsack_bounded","140":"dp/partition_cost","140w":"dp/partition_cost","101":"graph/integer_cost_flow","101b":"graph/integer_cost_flow","105h":"graph/profit_cut","051":"data_structure/distinct_with_updates","052s":"data_structure/equal_span","052p":"data_structure/max_frequency_product","053":"data_structure/path_distinct","053w":"data_structure/path_distinct","105p":"graph/profit_cut","078": "graph/min_cycle", "078c": "graph/min_cycle",
          "078u": "graph/min_cycle", "079m": "graph/min_plus", "077s": "graph/spfa", "075d": "graph/distances", "112p": "string/prefix_function"}
EXTRA = {"166f":["misc/ratio_route"],"167f":["misc/argmin_int"],"153":["math/positive_solutions"],"137g":["dp/knapsack_group"],"051w":["data_structure/distinct_with_updates"],"052":["data_structure/equal_span","data_structure/max_frequency_product"],"065":["graph/weighted_graph"],"065w":["graph/weighted_graph"],"119": ["tree/hld"], "119h": ["tree/hld"], "077x": ["graph/spfa"], "005t": ["data_structure/sliding_window_2d"], "075w": ["graph/weighted_graph"], "005": ["data_structure/sliding_window_2d"], "061h": ["tree/hld"], "123k": ["string/suffix_info"], "123h": ["string/kasai"]}
RESULTS = DATA / "results.json.xz"
STUDIES = DATA / "studies.json.xz"


def read_archive(path):
    return json.loads(lzma.decompress(path.read_bytes()))


def archive(path, data):
    raw = json.dumps(data, ensure_ascii=False, separators=(",", ":"))
    path.write_bytes(lzma.compress(raw.encode()))


def digest(text):
    return hashlib.sha256(text.encode()).hexdigest()


def baseline(key):
    entry = INDEX[key[:3]]
    name = entry["name"]
    if name not in ARCHIVE["body"]:
        raise ValueError(f"{key} 只做已有实现的功能和兼容性验证")
    code = render([name], ORIGINAL, ARCHIVE["body"].__getitem__)
    if digest(for_template(code)) != entry["paste"]:
        raise ValueError(f"{name} 原始片段与快照指纹不符")
    return code


def current(key, *, override=None, graph=None):
    name = SELECT.get(key, INDEX[key[:3]]["name"])
    deps = graph if graph is not None else parts()

    def get(n):
        return override[n] if override and n in override else body(n)

    return render([name, *EXTRA.get(key, [])], deps, get)


def program(jobs, old):
    # 命名空间隔离各个导出片段。PBDS 的额外系统头须在命名空间外。
    cases, dispatch, headers = [], [], ""
    for key, code, workload in jobs:
        if "__gnu_pbds" in code:
            headers = for_template("__gnu_pbds tree_order_statistics_node_update").split(
                "__gnu_pbds")[0]
        cases.append(f'namespace job{key} {{\n#line 1 "algo/{key}"\n{code}\n'
                     f'#line 1 "{key}.inc"\n{workload}\n}}\n')
        dispatch.append(f'    if (id == "{key}") job{key}::run(mode); else')
    return (environment() + headers + f"#define BASELINE {int(old)}\n"
            + (DATA / "probe.hpp").read_text() + "\n".join(cases)
            + '\nsigned main(signed argc, char** argv) {\n'
              '    assert(argc == 3);\n'
              '    string id = argv[1];\n'
              '    int mode = stoll(argv[2]);\n'
            + "\n".join(dispatch) + " return 2;\n"
              '    watch.report();\n'
              '    cerr << checksum << "\\n";\n}\n')


@contextlib.contextmanager
def lock(exclusive):
    path = ROOT / ".build/opt/serial.lock"
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a") as f:
        fcntl.flock(f, fcntl.LOCK_EX if exclusive else fcntl.LOCK_SH)
        yield


def toolchain():
    command = shlex.split(os.getenv("CXX", "g++"))
    if not command:
        raise ValueError("CXX 不能为空")
    version = subprocess.check_output([*command, "--version"], text=True).splitlines()[0]
    # 原始存档均为默认 g++，保留其版本串。额外开关与包装程序也要参与逐字记录核对。
    if command != ["g++"]:
        version += f" (CXX={shlex.join(command)})"
    return command, version


def compile_one(args):
    name, source, compiler, version = args
    # 部分负载在断言里读写或比对答案。关闭断言会改变工作量。
    source = '#ifdef NDEBUG\n#error "benchmarks require active assertions"\n#endif\n' + source
    # 同名实验可能同时重放不同子集。每份源码使用独立路径，编译成功才发布。
    folder = BUILD / digest(str(compiler + FLAGS) + version + source)
    output = folder / name
    if output.is_file():
        return output
    folder.mkdir(exist_ok=True, parents=True)
    src = folder / (name + ".cpp")
    with src.open("a") as file:
        fcntl.flock(file, fcntl.LOCK_EX)
        if output.is_file():
            return output
        file.truncate(0)
        file.write(source)
        file.flush()
        pending = folder / (name + ".tmp")
        pending.unlink(missing_ok=True)
        with lock(False):
            subprocess.run([*compiler, *FLAGS, src, "-o", pending], cwd=ROOT, check=True)
        pending.replace(output)
    return output


def execute(binary, key, mode):
    proc = subprocess.run([binary, key, str(mode)], stdin=subprocess.DEVNULL,
                          capture_output=True, text=True, timeout=150)
    if proc.returncode:
        raise ValueError(f"{binary} {key}/{mode} 退出码 {proc.returncode}\n{proc.stderr}")
    if proc.stdout:
        raise ValueError(f"{binary} {key}/{mode} 标准输出未校验")
    total, build, peak, checksum = map(int, proc.stderr.split())
    if checksum == 14695981039346656037:
        raise ValueError(f"{binary} {key}/{mode} 未校验结果")
    return total, build, peak, checksum


def run_pair(key, mode, binaries, repeat):
    names = list(binaries)
    samples = {name: [] for name in names}
    expected = None
    for k in range(-1, repeat):
        # 两项时按 AB、BA 交替，更多候选逐轮轮转起点。第 -1 轮预热不计。
        start = k % len(names)
        for name in names[start:] + names[:start]:
            total, build, peak, checksum = execute(binaries[name], key, mode)
            if not (total > 0 and -1 <= build <= total and peak > 0):
                raise ValueError(f"{key}/{mode} {name} 耗时或内存记录无效")
            if expected is None:
                expected, split = checksum, build >= 0
            if (build >= 0) != split:
                raise ValueError(f"{key}/{mode} {name} 分段计时与其他轮次或版本不一致")
            if checksum != expected:
                raise ValueError(f"{key}/{mode} {name} 校验失败，{expected} != {checksum}")
            if k >= 0:
                samples[name].append((total, build, peak))
    return dict(job=key, mode=mode, checksum=expected, samples=samples)


def summarize(rows):
    ms = [v[0] / 1e6 for v in rows]
    times = ([v[1] / 1e6 for v in rows], [(v[0] - v[1]) / 1e6 for v in rows])
    phases = [statistics.median(t) for t in times] if rows[0][1] >= 0 else []
    return statistics.median(ms), max(ms), max(v[2] for v in rows) / 1024, phases


def milliseconds(value):
    if value >= 1:
        return f"{value:.2f}"
    if value >= .01:
        return f"{value:.3f}"
    return f"{value:.6f}"


def display(result):
    items = []
    for name, rows in result["samples"].items():
        med, hi, peak, phases = summarize(rows)
        split = f" ({milliseconds(phases[0])}+{milliseconds(phases[1])})" if phases else ""
        items.append(f"{name} {milliseconds(med)}/{milliseconds(hi)} ms{split} {peak:.2f} MiB")
    print(result["job"], result["mode"], "  ".join(items), flush=True)


def measure(groups, *, repeat=6, jobs=2, cpu=None, output=BUILD / "results.json", modes=None):
    if repeat < 5 or jobs < 1:
        raise ValueError("交替测量至少五次，编译并发数须为正")
    if environment() != ARCHIVE["env"]:
        raise ValueError("请先核对两版的公共环境")
    compiler, version = toolchain()
    model = next((ln.split(":", 1)[1].strip() for ln in Path("/proc/cpuinfo").read_text()
                  .splitlines() if ln.startswith("model name")), platform.machine())
    if cpu is None:
        available = sorted(os.sched_getaffinity(0))
        cpu = available[min(len(available) - 1, 3)]
    build = []
    cases = {}
    hashes = {}
    for group, versions in groups.items():
        for tag, entries in versions.items():
            source = program(entries, tag == "old")
            stem = f"{group}-{tag}"
            build.append((stem, source, compiler, version))
            for key, code, work in entries:
                if tag in cases.setdefault(key, {}):
                    raise ValueError(f"{key} 重复计时 {tag}")
                cases[key][tag] = len(build) - 1
                hashes.setdefault(key, {})[tag] = digest(code + work)
    if any("old" not in bins or len(bins) < 2 for bins in cases.values()):
        raise ValueError("每个负载都应有基线和候选")
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        compiled = list(pool.map(compile_one, build))
    samples = []
    output.parent.mkdir(exist_ok=True, parents=True)
    result = dict(model=model, cpu=cpu, compiler=version, flags=FLAGS, seed=20261224,
                  repeat=repeat, hashes=hashes, probe=digest((DATA / "probe.hpp").read_text()),
                  samples=samples)
    affinity = os.sched_getaffinity(0)
    try:
        os.sched_setaffinity(0, {cpu})
        for key, indices in cases.items():
            binaries = {tag: compiled[i] for tag, i in indices.items()}
            # 一个负载的全部工况连续完成，负载之间让等待的编译或验证任务先行。
            with lock(True):
                for mode in range((modes or MODES).get(key, 3)):
                    item = run_pair(key, mode, binaries, repeat)
                    display(item)
                    samples.append(item)
        output.write_text(json.dumps(result, ensure_ascii=False, separators=(",", ":")) + "\n")
    finally:
        os.sched_setaffinity(0, affinity)
    return result


def workload(key):
    source = (DATA / f"{key}.inc").read_text()
    if key not in BATCHES:
        return source
    times = BATCHES[key]
    if len(times) != MODES.get(key, 3) or min(times) < 1 or source.count("void run(") != 1:
        raise ValueError(f"{key} 批量计时配置不符")
    code = source.replace("void run(", "void one_input(")
    counts = ", ".join(map(str, times))
    return (code + f"\nconstexpr int repeats[] = {{{counts}}};\n"
            + (DATA / "batch.hpp").read_text())


def task_groups(ids):
    groups = {}
    for i in range(0, len(ids), 6):
        batch = ids[i:i + 6]
        groups["_".join(batch)] = {
            tag: [(key, code(key), workload(key)) for key in batch]
            for tag, code in [("old", baseline), ("new", current)]
        }
    return groups


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ids", nargs="*", help="如 001 123 123k。默认全部可计时负载")
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--repeat", type=int, default=6)
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--output", type=Path, default=BUILD / "results.json")
    parser.add_argument("--record", action="store_true", help="用完整复测结果更新存档")
    parser.add_argument("--list-studies", action="store_true", help="列出独立实验及各版名称")
    parser.add_argument("--study", help="重放某次独立实验，含当时的基线、候选与输入")
    parser.add_argument("--history", action="store_true", help="读取已保存的结果")
    parser.add_argument("--show", metavar="VERSION", help="查看给定编号与版本的参测片段")
    args = parser.parse_args()
    sync()
    if args.record and (args.ids or args.study or args.history or args.show or args.list_studies):
        parser.error("--record 仅适用于全量复测")
    if args.list_studies:
        for name, data in read_archive(STUDIES).items():
            print(name, *data["result"]["hashes"], " | ", *data["cases"])
        return
    study = None
    if args.study:
        study = read_archive(STUDIES).get(args.study)
        if not study:
            parser.error("未知实验，请用 --list-studies 查阅名称")
    known = (set(study["result"]["hashes"]) if study else
             {p.stem for p in DATA.glob("*.inc")})
    if set(args.ids) - known or len(set(args.ids)) != len(args.ids):
        parser.error("有重复或未知负载")
    ids = args.ids or sorted(known)
    if args.history:
        result = study["result"] if study else read_archive(RESULTS)
        for row in result["samples"]:
            if row["job"] in ids:
                display(row)
        return
    modes = None
    if study:
        cases = {}
        for tag, batch in study["cases"].items():
            selected = [case for case in batch if case[0] in ids]
            if selected:
                cases[tag] = selected
        groups = {args.study: cases}
        modes = {key: sum(s["job"] == key for s in study["result"]["samples"]) for key in ids}
    else:
        groups = task_groups(ids)
    if args.show:
        if len(ids) != 1:
            parser.error("查看源码时请指定一个编号")
        cases = next(iter(groups.values()))
        if args.show not in cases:
            parser.error(f"可选版本有 {list(cases)}")
        sys.stdout.write(for_template(cases[args.show][0][1].rstrip()) + "\n")
        return
    result = measure(groups, repeat=args.repeat, jobs=args.jobs, cpu=args.cpu,
                     output=args.output, modes=modes)
    if args.record:
        archive(RESULTS, result)


if __name__ == "__main__":
    main()
