"""对照 3 道 2-SAT 与 1 道最小割整题。从仓库根运行，附加依赖为 Linux /usr/bin/time。"""

import argparse
from bisect import bisect_left
import hashlib
import json
import os
import random
import subprocess
import sys
from pathlib import Path
from time import perf_counter_ns

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
import compare
import paste

SOURCE = json.loads(Path(__file__).with_name("original_programs.json").read_text())
SEED = 20261224


def original(key):
    row = SOURCE[key]
    code = paste.render(row["deps"], compare.ORIGINAL, compare.ARCHIVE["body"].__getitem__)
    source = (
        row["intro"] + "\n" + paste.program(code + "\n" + paste.DRIVER + row["main"] + "\n")
    )
    assert compare.digest(source) == row["hash"], key
    return source


def data(key, mode):
    rng = random.Random(SEED)
    if key == "graph_lis":
        # 500 点输入批处理以降低毫秒级启动噪声。其他两组分别为双层满连、交错双层。
        n, count = ((500, 24), (700, 4), (640, 5))[mode]
        rows = [str(count)]
        cases = []
        size = (n, count)
        answer = "cost and lexicographic cut"

        def length(a):
            ends = []
            for x in a:
                k = bisect_left(ends, x)
                if k == len(ends):
                    ends.append(x)
                else:
                    ends[k] = x
            return len(ends)

        for _ in range(count):
            c = rng.sample(range(1, n + 1), n)
            if mode == 0:
                a = rng.sample(range(1, n + 1), n)
                b = [rng.randint(1, 1000) for _ in a]
            else:
                a = [1 + (i >= n // 2 if mode == 1 else i % 2) for i in range(n)]
                b = [1] * n
            rows.append(str(n))
            rows.extend(" ".join(map(str, values)) for values in (a, b, c))
            cases.append((a, b, c, length(a)))
        expected = None

        def check(output):
            nonlocal expected
            values = list(map(int, output.split()))
            if expected is None:
                expected = values
            assert values == expected
            q = iter(values)
            for a, b, c, best in cases:
                cost, k = next(q), next(q)
                ids = [next(q) - 1 for _ in range(k)]
                removed = set(ids)
                assert ids == sorted(removed) and all(0 <= j < n for j in ids)
                assert sum(b[j] for j in ids) == cost
                assert length(x for j, x in enumerate(a) if j not in removed) < best
                if mode:
                    # 两组均有 n/2 对不交上升对，删除较小值一侧就能达到此下界。
                    assert cost == n // 2
                if mode == 1:
                    assert ids[0] == n // 2 * (c.index(1) >= n // 2)
            assert next(q, None) is None
    elif key == "graph_colored_matching":
        m = (20000, 100000, 100000)[mode]
        edges = []
        answer = 0
        if mode == 2:
            n = m + 1
            for i in range(1, m + 1):
                edges.append((1, i + 1, max(i, 2), rng.randrange(10**9)))
            answer = min(edges[0][-1], edges[1][-1])
        else:
            # 路径上各条边同色，每对相邻边恰选其一，独立比较两种交替方案。
            n = 0
            while len(edges) < m:
                cap = m - len(edges)
                k = cap if mode == 1 else min(cap, rng.randrange(1, 16))
                weights = [rng.randrange(10**9) for _ in range(k)]
                answer = max(answer, min(max(weights[::2]), max(weights[1::2], default=0)))
                for i, w in enumerate(weights, n + 1):
                    edges.append((i, i + 1, 1, w))
                n += k + 1
        rows = [f"{n} {m}"] + [f"{u} {v} {c} {w}" for u, v, c, w in edges]
        size = (n, m)

        def check(output):
            tokens = output.split()
            assert tokens[0] == b"Yes"
            val, count, *ids = map(int, tokens[1:])
            chosen = set(ids)
            assert len(chosen) == len(ids) == count and all(1 <= i <= m for i in ids)
            if mode == 2:
                assert chosen == {1} or chosen == {2}
            else:
                for i in range(1, m):
                    if edges[i - 1][1] == edges[i][0]:
                        assert (i in chosen) != (i + 1 in chosen)
            assert max((edges[i - 1][-1] for i in ids), default=0) == val == answer
    elif key == "graph_spaced_cover":
        n = (12000, 100000, 30000)[mode]
        if mode == 2:
            edges = [(n // 2, i) for i in range(1, n + 1) if i != n // 2]
            answer = n
        else:
            # 完美匹配要求至少选 n/2 点，全部奇数恰好可行，故最小间距为 2。
            edges = [(i, i + 1) for i in range(1, n, 2)]
            while len(edges) < 2 * n:
                edges.append((rng.randrange(1, n, 2), rng.randrange(1, n + 1)))
            rng.shuffle(edges)
            answer = 2
        rows = [f"{n} {len(edges)}"] + [f"{u} {v}" for u, v in edges]
        size = (n, len(edges))

        def check(output):
            assert output.split() == [str(answer).encode()]
    else:
        n = (10000, 30000, 30000)[mode]
        if mode == 0:
            cards = [(1, rng.randrange(1, 2000001)) for _ in range(n)]
            cards[0] = (2000000, 1)
        elif mode == 1:
            cards = [(510510, 1)] * n
            cards[-1] = (1, 2000000)
        else:
            cards = [(510510, 510510)] * n
        answer = "No" if mode == 2 else "Yes"
        rows = [str(n)] + [f"{x} {y}" for x, y in cards]
        size = (n, max(map(max, cards)))

        def check(output):
            assert output.split() == [answer.encode()]

    return ("\n".join(rows) + "\n").encode(), check, size, answer


def samples(work, key, mode, programs, repeat):
    raw, check, size, expected = data(key, mode)
    src = work / (key + str(mode) + ".in")
    src.write_bytes(raw)
    result = dict(
        job=key,
        mode=mode,
        size=size,
        input=hashlib.sha256(raw).hexdigest(),
        expected=expected,
        samples={name: [] for name in programs},
        output={},
    )
    peak = work / "peak.txt"
    with compare.lock(True):
        for k in range(-1, repeat):
            names = list(programs)
            start_index = k % len(names)
            for name in names[start_index:] + names[:start_index]:
                with src.open("rb") as f:
                    start = perf_counter_ns()
                    p = subprocess.run(
                        ["/usr/bin/time", "-f", "%M", "-o", peak, programs[name]],
                        stdin=f,
                        capture_output=True,
                        check=True,
                        timeout=90,
                    )
                    elapsed = perf_counter_ns() - start
                check(p.stdout)
                stamp = hashlib.sha256(p.stdout).hexdigest()
                assert result["output"].setdefault(name, stamp) == stamp
                if k >= 0:
                    result["samples"][name].append((elapsed, -1, int(peak.read_text())))
    compare.display(result)
    return result


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repeat", type=int, default=6)
    ap.add_argument("--work", type=Path, default=Path(".build/whole"))
    ap.add_argument("--study", action="store_true", help="重放 LIS 的十三个构图与选割组合")
    ap.add_argument("--show", help="打印 LIS 研究候选，例如 shared-queue")
    ap.add_argument("--record", action="store_true", help="重写本组实测存档")
    args = ap.parse_args()
    if args.repeat < 5 or not __debug__:
        ap.error("需要预热后至少五轮，且不得关闭答案检查")
    work = args.work.resolve()
    work.mkdir(exist_ok=True, parents=True)
    compare.BUILD = work
    cc, version = compare.toolchain()
    candidates = compare.read_archive(compare.DATA / "lis_study.json.xz")
    if args.show:
        if args.show not in candidates:
            ap.error("可选 " + ", ".join(candidates))
        sys.stdout.write(candidates[args.show])
        return
    print(version, *compare.FLAGS, flush=True)
    cpus = sorted(os.sched_getaffinity(0))
    cpu = cpus[min(3, len(cpus) - 1)]
    output = dict(
        compiler=version,
        flags=compare.FLAGS,
        seed=SEED,
        cpu=cpu,
        repeat=args.repeat,
        results=[],
        sources={},
    )
    jobs = {}
    for key in ["graph_lis"] if args.study else SOURCE:
        texts = {"old": original(key)}
        if args.study:
            texts.update(candidates)
        else:
            texts["new"] = (ROOT / "examples" / (key + ".cpp")).read_text()
        output["sources"][key] = {k: compare.digest(v) for k, v in texts.items()}
        jobs[key] = {
            name: compare.compile_one((key + "-" + name, text, cc, version))
            for name, text in texts.items()
        }
    os.sched_setaffinity(0, {cpu})
    for key, entries in jobs.items():
        for mode in range(3):
            output["results"].append(samples(work, key, mode, entries, args.repeat))
            (work / "raw.json").write_text(json.dumps(output, indent=2) + "\n")
    if args.record:
        name = "lis_study_results.json.xz" if args.study else "whole_results.json.xz"
        compare.archive(compare.DATA / name, output)


if __name__ == "__main__":
    main()
