"""直接对独立整题程序做可重放的随机对拍。每一轮至少启动每个目标程序一次。"""

import argparse
import json
import runpy
import subprocess
from collections import Counter

from check import Builder
from compare import DATA, ROOT, digest, lock
from paste import EXAMPLES

TESTS = ROOT / "tests/problems"
REPORT = DATA / "programs.json"
BUILD = ROOT / ".build/problems"


def scripts():
    cases = {}
    owners = {}
    for path in sorted(TESTS.glob("*.py")):
        script = runpy.run_path(str(path))
        programs = script["PROGRAMS"]
        if not programs or not callable(script["check"]):
            raise ValueError(f"{path} 缺少整题或校验入口")
        for name in programs:
            if (
                name in owners
                or not name.isidentifier()
                or not (EXAMPLES / (name + ".cpp")).is_file()
            ):
                raise ValueError(f"整题 {name} 重复或不存在，见 {path}")
            owners[name] = path.stem
        cases[path.stem] = (programs, script["check"])
    return cases


def hashes(group, programs):
    return {
        "test": digest((TESTS / (group + ".py")).read_text()),
        "programs": {
            name: digest((EXAMPLES / (name + ".cpp")).read_text()) for name in programs
        },
    }


def execute(group, case, binaries, seed, rounds):
    names, check = case
    totals = Counter()
    folder = BUILD / group
    folder.mkdir(exist_ok=True, parents=True)
    last = {}

    def run(name, source, expected=None):
        if name not in names:
            raise ValueError(f"{name} 未登记在 {group} 中")
        last.clear()
        last.update(program=name, input=source, expected=expected)
        try:
            p = subprocess.run(
                [binaries[name]],
                input=source,
                text=True,
                encoding="utf-8",
                errors="backslashreplace",
                capture_output=True,
                timeout=15,
                check=False,
            )
        except subprocess.TimeoutExpired as error:
            # 即使启用了 text，超时异常中的部分输出也可能仍是 bytes。
            def partial(data):
                return data.decode("utf-8", "backslashreplace") if isinstance(data, bytes) else data or ""

            last.update(output=partial(error.stdout), stderr=partial(error.stderr), timeout=error.timeout)
            raise
        last.update(output=p.stdout, stderr=p.stderr, returncode=p.returncode)
        if p.returncode:
            raise RuntimeError(f"{name} 退出码 {p.returncode}，{p.stderr}")
        if expected is not None and p.stdout.split() != str(expected).split():
            raise AssertionError(f"{name} 输出不符，期望 {expected!r}，实际 {p.stdout!r}")
        totals[name] += 1
        return p.stdout

    for i in range(seed, seed + rounds):
        before = totals.copy()
        last.clear()
        try:
            check(run, i)
            if any(totals[name] == before[name] for name in names):
                raise AssertionError(f"{group} 存在本轮未运行的整题")
        except Exception as e:
            log = folder / f"{i}.json"
            log.write_text(json.dumps({"seed": i, **last}, ensure_ascii=False, indent=2) + "\n")
            raise RuntimeError(f"{group} 第 {i} 号种子失败，输入输出见 {log}") from e
    result = {**hashes(group, names), "seed": seed, "rounds": rounds, "runs": dict(totals)}
    print(group, " ".join(f"{k} × {v}" for k, v in totals.items()), flush=True)
    return group, result


def validate():
    cases = scripts()
    report = json.loads(REPORT.read_text())
    if set(cases) != set(report):
        raise ValueError("整题随机测试清单发生变化")
    programs = {f.stem for f in EXAMPLES.glob("*.cpp")}
    checked = set()
    for group, (names, _) in cases.items():
        got = report[group]
        if any(got.get(k) != v for k, v in hashes(group, names).items()):
            raise ValueError(f"{group} 的整题或真值程序已改变，请重新对拍")
        if (
            type(got.get("seed")) is not int
            or type(got.get("rounds")) is not int
            or got["rounds"] < 1000
            or not isinstance(got.get("runs"), dict)
            or set(got["runs"]) != set(names)
            or any(type(n) is not int or n < got["rounds"] for n in got["runs"].values())
        ):
            raise ValueError(f"{group} 的种子或对拍次数不完整")
        checked.update(names)
    if checked != programs:
        raise ValueError(f"整题随机测试遗漏 {sorted(programs - checked)}")
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("groups", nargs="*")
    p.add_argument("--seed", type=int, default=20261224)
    p.add_argument("--rounds", type=int, default=1000)
    p.add_argument("--jobs", type=int, default=3)
    p.add_argument("--sanitize", action="store_true")
    p.add_argument("--list", action="store_true")
    p.add_argument("--record", action="store_true")
    p.add_argument("--check", action="store_true")
    args = p.parse_args()
    if args.check:
        report = validate()
        print(
            "已核对", sum(len(s["runs"]) for s in report.values()), "份整题源码与独立真值记录"
        )
        return
    cases = scripts()
    if args.list:
        for k, (names, _) in cases.items():
            print(k, *names)
        all_programs = {f.stem for f in EXAMPLES.glob("*.cpp")}
        missing = all_programs.difference(*(names for names, _ in cases.values()))
        if missing:
            print("未登记", *sorted(missing))
        return
    if not __debug__:
        p.error("随机校验需要启用 Python 断言")
    groups = args.groups or list(cases)
    if not groups or set(groups) - cases.keys() or len(set(groups)) != len(groups):
        p.error("测试组缺失或重复，请用 --list 查看")
    if min(args.rounds, args.jobs) < 1 or (
        args.record and (args.sanitize or args.rounds < 1000)
    ):
        p.error("轮数和并发数必须为正，正式记录须在普通模式下对拍至少 1000 轮")
    with lock(False):
        frozen = {g: hashes(g, cases[g][0]) for g in groups}
        builder = Builder(args.sanitize, args.jobs)
        paths = [EXAMPLES / (x + ".cpp") for k in groups for x in cases[k][0]]
        binaries = {path.name: path for path in builder.parallel(builder.example, paths)}

        def work(group):
            return execute(group, cases[group], binaries, args.seed, args.rounds)

        result = dict(builder.parallel(work, groups))
        for g in groups:
            if any(result[g][k] != v for k, v in frozen[g].items()):
                raise ValueError(f"{g} 在对拍期间有改动，请重新对拍")
    if args.record:
        # 局部复测保留其他组。完整重测时清除已更名或已合并的旧组。
        report = json.loads(REPORT.read_text()) if args.groups and REPORT.exists() else {}
        report.update(result)
        REPORT.write_text(
            json.dumps(report, sort_keys=True, ensure_ascii=False, indent=2) + "\n"
        )
    print(
        len(paths),
        "份整题，",
        sum(sum(r["runs"].values()) for r in result.values()),
        "次进程对拍通过",
    )


if __name__ == "__main__":
    main()
