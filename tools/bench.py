"""在独立进程测各工作负载，输出中位时间和最大峰值常驻内存。"""

import argparse
import os
import platform
import shlex
import statistics
import subprocess
from pathlib import Path

from catalog import ALGO, CATEGORIES, ROOT
from paste import body, snippet, sync
from compare import lock

BUILD = ROOT / ".build/bench"
# 名称、规模和需要交叉检查输出的组。
WORKLOADS = [
    ("sparse", "稀疏表", "50 万个数、50 万次查询", "rmq"),
    ("block", "掩码分块 RMQ", "50 万个数、50 万次查询", "rmq"),
    ("grid", "二维四倍稀疏表存值", "480×480、15 万次查询", "grid"),
    ("grid_values", "二维二倍稀疏表存值", "480×480、15 万次查询", "grid"),
    ("range_grid", "二维区间加树状数组", "1200×1200、20 万次加与查询", ""),
    ("kth", "波列矩阵", "15 万个数、10 万次查询", "kth"),
    ("kth_sum", "波列矩阵含 i128 和", "15 万个数、10 万次查询", "kth"),
    ("beats", "Segment Tree Beats", "20 万个数、20 万次混合操作", ""),
    ("cards", "三属性卡牌", "20 万张、各维上界 10¹²", ""),
    ("history", "历史和线段树", "50 万个数、30 万次混合操作", ""),
    ("lct", "动态树", "10 万点链、10 万次路径查询", ""),
    ("jumps", "动态正向跳跃", "30 万点长链、30 万次改查", ""),
    ("components", "边区间连通块", "8 万点、20 万边、20 万次查询", ""),
    ("hash", "静态桶哈希", "30 万次插入与查询", "hash"),
    ("unordered", "预留容量的 unordered_map", "30 万次插入与查询", "hash"),
    ("pbds", "PBDS 哈希", "30 万次插入与查询", "hash"),
    ("hld", "重链剖分 LCA", "20 万点、100 万次查询", "lca"),
    ("lca", "Schieber–Vishkin LCA", "20 万点、100 万次查询", "lca"),
    ("dynamic_dp", "动态树上独立集", "10 万点、5 万次修改", ""),
    ("top_k", "决策分治与前 k 大和", "20 万项、求所有 k 的最优值", ""),
    ("dijkstra", "堆优化 Dijkstra", "20 万点、50 万条弧", ""),
    ("dense", "矩阵 Dijkstra", "2000 点完全有向图", "dense"),
    ("dense_heap", "堆优化 Dijkstra", "2000 点完全有向图", "dense"),
    ("scc", "迭代 Tarjan", "50 万点单向链", ""),
    ("sat", "2-SAT 行列互斥", "10 万变量至多选一", ""),
    ("dinic", "Dinic 二分图", "两侧各 2 万点、8 万条匹配边", ""),
    ("balanced", "两表各半完美匹配", "18 阶随机完全图", ""),
    ("suffix", "后缀数组倍增", "50 万随机字符", "random"),
    ("sais", "SA-IS", "50 万随机字符", "random"),
    ("suffix_repeat", "后缀数组倍增", "50 万周期字符", "repeat"),
    ("sais_repeat", "SA-IS", "50 万周期字符", "repeat"),
    ("sam", "后缀自动机", "15 万小写字母", ""),
    ("endpos", "SAM 结束位置索引", "10 万随机字符、10 万次查询", ""),
    ("endpos_repeat", "SAM 结束位置索引", "10 万相同字符、10 万次查询", ""),
    ("persistent_trie", "可持久化 Trie", "15 万个 30 位数、10 万次查询", ""),
    ("comb", "低位 Trie 合并", "53 万点梳状树、32 位值域", ""),
    ("sieve", "线性筛", "上界 500 万", ""),
    ("xor", "异或线性基", "50 万个 64 位整数", ""),
    ("bitset", "动态位集", "2²⁰ 位、1000 次移位与或", "bits"),
    ("fixed", "标准 bitset", "2²⁰ 位、1000 次移位与或", "bits"),
    ("iostream", "关闭同步的 iostream", "读写 50 万个有符号整数", "io"),
    ("fast_io", "FastIo", "读写 50 万个有符号整数", "io"),
]


def code_stats():
    lines = ["| 分类 | 头文件 | 本体 | 粘贴片段 | 含组合保护的头文件 |", "|---|---:|---:|---:|---:|"]
    total = count = copy = core = 0
    for key, title in CATEGORIES.items():
        paths = sorted((ALGO / key).glob("*.hpp"))
        names = [f"{key}/{p.stem}" for p in paths]
        code = sum(len(snippet([name]).splitlines()) for name in names)
        local = sum(len(body(name).splitlines()) for name in names)
        size = sum(len(p.read_text().splitlines()) for p in paths)
        count += len(paths)
        core += local
        copy += code
        total += size
        lines.append(f"| {title} | {len(paths)} | {local} | {code} | {size} |")
    lines.append(f"| **合计** | **{count}** | **{core}** | **{copy}** | **{total}** |")
    return lines


def size_section():
    return ["## 源码规模", "", "统一统计包括注释和空行的物理行数。"
            "本体列把共享实现只计一次。粘贴片段列逐份累加 `make paste` 的完整输出，"
            "计入内嵌算法和必要的额外头文件。最后一列再计入组合保护宏。"
            "三列均不含只写一次的公共环境和调用端的 `main`。", "", *code_stats()]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repeat", type=int, default=6)
    parser.add_argument("--record", action="store_true", help="将本机结果记入 docs/benchmarks.md")
    args = parser.parse_args()
    if args.repeat < 5:
        parser.error("请预热后至少交替运行 5 次")
    os.chdir(ROOT)
    sync()
    BUILD.mkdir(parents=True, exist_ok=True)
    binary = BUILD / "suite"
    cxx = shlex.split(os.getenv("CXX", "g++"))
    compiler = subprocess.check_output([*cxx, "--version"], text=True).splitlines()[0]
    with lock(False):
        subprocess.run([*cxx, "-std=gnu++20", "-O2", "-Wall", "-Wextra", "-I.",
                        "bench/suite.cpp", "-o", binary], check=True)
    cpu = platform.machine()
    if Path("/proc/cpuinfo").exists():
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.startswith("model name"):
                cpu = line.partition(":")[2].strip()
                break
    numbers = BUILD / "io.in"
    with numbers.open("w") as f:
        for i in range(500000):
            print((i - 250000) * 1000003, file=f)
    lines = [
        "# 性能与内存记录", "",
        "此处是跨实现的固定负载。改前改后与手写长度见[逐项实验](optimization.md)。", "",
        f"在 {platform.system()} {platform.machine()}、{cpu} 上使用 {compiler}，以 GNU++20、"
        f"`-O2` 编译。固定种子 20261224，每项预热一次，正逆序交替，各自独立运行 {args.repeat} 次，"
        "表中给出中位时间和最慢一次，峰值常驻内存取最大值。", "",
        "时间包括进程内生成数据、构建结构和执行操作，不含编译与进程启动。"
        "内存取 Linux 的 VmHWM，包含输入和程序本身。输入输出测试逐字节核对后，计时阶段输出写入空设备。"
        "同一任务的不同实现必须通过结果校验。稠密图对照只比较距离，堆版还会维护最短路径树。"
        "实测受机器负载与编译器影响，最慢一次并非理论最坏界。", "",
        "| 模板 | 工作量 | 中位 (ms) | 最慢 (ms) | 峰值 (MiB) | 校验值 |",
        "|---|---|---:|---:|---:|---:|",
    ]
    results = {name: ([], []) for name, *_ in WORKLOADS}
    checks = {}
    with lock(True):
        for name, _, _, group in WORKLOADS:
            if group != "io":
                continue
            data = numbers.read_bytes()
            result = subprocess.run([binary, name], input=data, capture_output=True,
                                    timeout=120, check=True)
            if result.stdout != data:
                raise ValueError(f"{name} 未能原样读写输入")
        for k in range(-1, args.repeat):
            for name, _, _, group in (reversed(WORKLOADS) if k % 2 else WORKLOADS):
                with numbers.open("rb") as data:
                    p = subprocess.run([binary, name], stdin=data, stdout=subprocess.DEVNULL,
                                       stderr=subprocess.PIPE, text=True, timeout=120, check=True)
                ms, kb, result = p.stderr.strip().split()
                if checks.setdefault(group or name, result) != result:
                    raise ValueError(f"{name} 与同组或前一轮校验值不一致")
                if k >= 0:
                    times, peaks = results[name]
                    times.append(float(ms))
                    peaks.append(int(kb))
    for name, title, workload, group in WORKLOADS:
        times, peaks = results[name]
        result = checks[group or name]
        row = (f"| {title} | {workload} | {statistics.median(times):.2f} | "
               f"{max(times):.2f} | {max(peaks)/1024:.2f} | {result} |")
        print(row, flush=True)
        lines.append(row)
    lines += ["", *size_section()]
    output = "\n".join(lines) + "\n"
    (BUILD / "results.md").write_text(output, encoding="utf-8")
    if args.record:
        (ROOT / "docs/benchmarks.md").write_text(output, encoding="utf-8")


if __name__ == "__main__":
    main()
