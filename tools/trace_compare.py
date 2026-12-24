"""独立于计时，逐字比较旧版和定稿的输出、阶段位置及开表时生成器副本的连续取样。"""

import argparse
import hashlib
import os
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

import compare as c

TRACE = c.DATA / "trace.json.xz"
TRACE_CODE = """
int words;
void put_word(u64 x) {
    if (fwrite(&x, sizeof(x), 1, stdout) != 1) abort();
}
void mark(u64 event) {
    put_word(event);
    put_word(words);
    if (event == 1) {
        auto state = rng;
        for (size_t i = 0; i <= state.state_size; ++i) put_word(state());
    }
}
"""


def instrument(entries, old):
    source = c.program(entries, old)
    for fragment, prefix in [
        ("struct Watch {", TRACE_CODE),
        ("zero = Clock::now();", "mark(1); "),
        ("mid = Clock::now();", "mark(2); "),
        ("end = Clock::now();", "mark(3); "),
        ("checksum = (checksum ^ x)", "++words; put_word(x); "),
        ("watch.report();", ""),
    ]:
        if source.count(fragment) != 1:
            raise ValueError(f"测量器已变动，请重新核对 {fragment}")
        source = source.replace(fragment, prefix + fragment)
    return source.replace("watch.report();",
                          'watch.report(); if (fflush(stdout)) abort(); cerr << words << " ";')


def capture(exe, key, mode, dest):
    job = subprocess.run(
        [exe, key, str(mode)],
        stdin=subprocess.DEVNULL,
        stdout=dest,
        stderr=subprocess.PIPE,
        text=True,
        timeout=300,
        cwd=c.ROOT,
    )
    if job.returncode:
        raise ValueError(f"{key}/{mode} 退出码 {job.returncode} {job.stderr}")
    total, split, peak, count, result = map(int, job.stderr.split())
    if not (total > 0 and -1 <= split <= total and peak > 0 and count > 0):
        raise ValueError(f"{key}/{mode} 缺少结果或计时段")
    # 每次开始、结束各写两字，分段时再写两字。开头另有 mt19937_64 的 312+1 个值。
    runs = c.BATCHES[key][mode] if key in c.BATCHES else 1
    size = 8 * (count + runs * (4 + 313 + 2 * (split >= 0)))
    actual = dest.seek(0, os.SEEK_END)
    if actual != size:
        raise ValueError(f"{key}/{mode} 应写入 {size} 字节，实得 {actual}")
    dest.seek(0)
    return count, result, split >= 0


def compare_one(old, new, key, mode):
    name = f"{key}/{mode}"
    with (
        c.lock(False),
        tempfile.TemporaryFile(dir=c.BUILD) as a,
        tempfile.TemporaryFile(dir=c.BUILD) as b,
    ):
        reference = capture(old, key, mode, a)
        actual = capture(new, key, mode, b)
        if actual != reference:
            raise ValueError(f"{name} 输出项数、校验值或阶段不同 {reference} 和 {actual}")
        stamp = hashlib.sha256()
        offset = 0
        while True:
            x, y = a.read(1 << 20), b.read(1 << 20)
            if x != y:
                raise ValueError(f"{name} 从字节 {offset} 起的块有差异")
            if not x:
                break
            stamp.update(x)
            offset += len(x)
    return dict(words=actual[0], checksum=actual[1], split=actual[2], sha=stamp.hexdigest())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ids", nargs="*", help="可指定 114 114s 等负载，缺省全部运行")
    parser.add_argument("--jobs", type=int, default=2, help="仅用于编译的并行度")
    parser.add_argument("--record", action="store_true", help="全量通过后更新逐字核对存档")
    args = parser.parse_args()
    c.sync()
    keys = sorted(p.stem for p in c.DATA.glob("*.inc"))
    if len(set(args.ids)) != len(args.ids) or not set(args.ids) <= set(keys):
        parser.error("负载未知或重复")
    if args.jobs < 1 or (args.record and args.ids):
        parser.error("并行度须为正数，记录时需要全部负载")
    if c.environment() != c.ARCHIVE["env"]:
        parser.error("两版公共环境不同")
    cc, version = c.toolchain()
    out = {
        "compiler": version,
        "flags": c.FLAGS,
        "hashes": {},
        "trace": {},
        "probe": c.digest((c.DATA / "probe.hpp").read_text()),
    }
    jobs, names = [], {}
    for group, sources in c.task_groups(args.ids or keys).items():
        for tag, entries in sources.items():
            binary = f"trace-{group}-{tag}"
            jobs.append((binary, instrument(entries, tag == "old"), cc, version))
            for key, src, load in entries:
                names.setdefault(key, {})[tag] = len(jobs) - 1
                out["hashes"].setdefault(key, {})[tag] = c.digest(src + load)
    with ThreadPoolExecutor(args.jobs) as pool:
        compiled = list(pool.map(c.compile_one, jobs))
    for key, indices in names.items():
        exes = {tag: compiled[i] for tag, i in indices.items()}
        for mode in range(c.MODES.get(key, 3)):
            info = compare_one(exes["old"], exes["new"], key, mode)
            out["trace"][f"{key}/{mode}"] = info
            print(key, mode, info["words"], info["checksum"], flush=True)
    print(
        len(names),
        "组负载",
        len(out["trace"]),
        "个工况",
        sum(x["words"] for x in out["trace"].values()),
        "个输出字一致",
    )
    if args.record:
        c.archive(TRACE, out)


if __name__ == "__main__":
    main()
