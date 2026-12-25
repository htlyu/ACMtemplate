"""独立编译并运行每份模板及整题，检查组合，执行回归与随机对拍。"""

import argparse
import hashlib
import json
import os
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from catalog import by_version, catalog, demo, migration, rows
from paste import ROOT, EXAMPLES, environment, snippet, sync

BUILD = ROOT / ".build"
TESTS = ROOT / "tests"
CXX = shlex.split(os.getenv("CXX", "g++"))


def run(cmd, **kwargs):
    return subprocess.run(cmd, cwd=ROOT, check=True, **kwargs)


def write_if_changed(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text(encoding="utf-8") != text:
        path.write_text(text, encoding="utf-8")


def includes(path):
    """只供测试、基准及组合编译追踪实际使用的本地头。"""
    seen = set()

    def visit(p):
        p = p.resolve()
        if p in seen:
            return
        if not p.is_relative_to(ROOT) or not p.is_file():
            raise ValueError(f"本地头不存在或路径越界 {p}")
        seen.add(p)
        yield p
        for line in p.read_text().splitlines():
            if line.startswith('#include "'):
                filename = line.split('"')[1]
                local = p.parent / filename
                yield from visit(local if local.exists() else ROOT / filename)

    return list(visit(path))


def test_source(path):
    return "\n".join(p.read_text() for p in includes(path))


def independent(text, name):
    if '#include "' in text or "#include <bits/stdc++.h>" not in text:
        raise ValueError(f"{name} 必须自带头文件且不能引用本地源码")
    if "#define int long long" not in text or "signed main()" not in text:
        raise ValueError(f"{name} 未使用比赛整数和主函数约定")
    return text


def sample_checks(entries):
    """只对有稳定输出或可检验局部变量的示例补充检查。"""
    known = {entry.name for entry in entries}
    outputs, checks = {}, {}
    for name, result, expr in rows(TESTS / "sample_checks.tsv", 3):
        if name not in known or name in outputs or name in checks:
            raise ValueError(f"示例核验条目缺失或重复 {name}")
        if result == expr == "-":
            raise ValueError(f"示例核验不能同时省略输出和条件 {name}")
        if result != "-":
            expected = json.loads(result)
            if not isinstance(expected, str):
                raise ValueError(f"示例预期输出应为 JSON 字符串 {name}")
            outputs[name] = expected.encode()
        if expr != "-":
            checks[name] = expr
    return outputs, checks


def sample_block(entry, checks):
    # 后置条件只加入组合测试的局部作用域，独立编译仍直接使用手册代码。
    body = entry.usage.replace("\\n", "\n        ")
    if entry.name in checks:
        body += (f'\n        if (!({checks[entry.name]})) {{ '
                 f'cerr << "示例结果不符 {entry.name}" << endl; exit(1); }}')
    return "    [] {\n        " + body + "\n    }();"


class Builder:
    def __init__(self, sanitize, jobs):
        self.jobs = jobs
        self.dir = BUILD / ("sanitize" if sanitize else "normal")
        self.dir.mkdir(parents=True, exist_ok=True)
        version = subprocess.check_output(CXX + ["--version"], text=True)
        self.flags = ["-std=gnu++20", "-Wall", "-Wextra", "-D_GLIBCXX_ASSERTIONS"]
        if sanitize:
            self.flags += [
                "-O1", "-g1", "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                "-fno-sanitize-recover=all", "-fno-pie", "-no-pie",
            ]
        else:
            self.flags += ["-O2"]
        self.flags += shlex.split(os.getenv("ACM_CXXFLAGS", ""))
        # 最小调用、回归和整题可能把实际操作放在 assert 内。
        self.flags.append("-UNDEBUG")
        self.compiler = version + str(CXX + self.flags)

    def compile(self, src, dest, content, flags=()):
        # 缓存键含编译器、参数及全部本地依赖。失败时不复用半成品。
        data = self.compiler + str(flags) + content
        digest = hashlib.sha256(data.encode()).hexdigest()
        stamp = dest.with_name(dest.name + ".sha256")
        if dest.is_file() and stamp.exists() and stamp.read_text() == digest:
            return
        dest.parent.mkdir(parents=True, exist_ok=True)
        stamp.unlink(missing_ok=True)
        run([*CXX, *self.flags, *flags, src, "-o", dest])
        stamp.write_text(digest)

    def generated(self, name, cpp, *, native=False, expected=None):
        dest = self.dir / name
        path = dest.with_suffix(".cpp")
        write_if_changed(path, cpp)
        flags = ["-Wno-unused-parameter", "-Wno-unused-variable", "-Wno-unused-but-set-variable"]
        content = test_source(path) if native else independent(cpp, name)
        self.compile(path, dest, content, flags + ["-I."] if native else flags)
        result = run([dest], stdout=subprocess.PIPE, stdin=subprocess.DEVNULL, timeout=60)
        if expected is not None and result.stdout != expected:
            raise ValueError(f"{name} 示例期望 {expected!r}，实际 {result.stdout!r}")

    def parallel(self, fn, tasks):
        with ThreadPoolExecutor(max_workers=self.jobs) as pool:
            return list(pool.map(fn, tasks))

    def headers(self):
        entries = catalog()
        migration(entries)
        env = environment()
        outputs, checks = sample_checks(entries)
        print(f"在公共环境下逐份编译运行 {len(entries)} 个模板条目及对应的手册代码", flush=True)

        def check_entry(entry):
            # 每个文件只拼接一次公共环境、单份算法及最小调用，不借用其他模板。
            driver = "\n" + demo(entry)
            out = outputs.get(entry.name)
            self.generated("headers/" + entry.name, env + entry.path.read_text() + driver,
                           expected=out)
            self.generated("paste/" + entry.name, env + snippet([entry.name]) + driver,
                           expected=out)

        self.parallel(check_entry, entries)
        # 正序直接 include，逆序整体导出。每个调用拥有独立作用域。两份模板重名，分两批组合。
        for suffix, group in zip(("", "_fast"), by_version(entries)):
            native = '#include "contest.hpp"\n'
            native += "".join(f'#include "algo/{e.name}.hpp"\n' for e in group)
            snippets = "\n".join(sample_block(e, checks) for e in group)
            driver = "\nsigned main()\n{\n" + snippets + "\n}\n"
            self.generated("native" + suffix, native + driver, native=True)
            self.generated("combined" + suffix,
                           env + snippet([e.name for e in reversed(group)]) + driver)
        template = ROOT / "template.cpp"
        self.compile(template, self.dir / "template", independent(template.read_text(), "template"))
        run([self.dir / "template"], stdin=subprocess.DEVNULL, timeout=5)
        print("原始头、导出代码、两种组合及比赛模板通过", flush=True)

    def test_program(self, src):
        dest = self.dir / "tests" / src.stem
        self.compile(src, dest, test_source(src), ["-I."])
        return dest

    def example(self, src):
        dest = self.dir / "examples" / src.stem
        self.compile(src, dest, independent(src.read_text(), src.name))
        return dest


def run_suite(binary, rounds):
    trace = binary.with_suffix(".case")
    trace.unlink(missing_ok=True)
    env = dict(os.environ, ROUNDS=str(rounds), CASE_FILE=str(trace))
    try:
        proc = subprocess.run([binary], env=env, text=True, capture_output=True, timeout=300)
        if proc.returncode:
            raise RuntimeError(f"退出码 {proc.returncode}\n{proc.stdout}{proc.stderr}")
        print(f"  {binary.name}: {proc.stdout.strip()}", flush=True)
    except (RuntimeError, subprocess.TimeoutExpired) as exc:
        info = trace.read_text().split("\n--\n")[0] if trace.exists() else ""
        log = BUILD / "failures" / f"{binary.name}.txt"
        params = info.split("\n", 1)[0]
        command = f"{params} {binary.relative_to(ROOT)}".strip()
        write_if_changed(log, f"{command}\n{info}\n{exc}\n")
        raise RuntimeError(f"{binary.name} 失败，详情保存在 {log}\n{info}\n{exc}") from exc
    finally:
        trace.unlink(missing_ok=True)


def run_example(binary):
    folder = EXAMPLES / binary.name
    inputs = sorted(folder.glob("*.in"))
    checker = folder / "checker.py"
    if len(inputs) < 2 or {p.with_suffix(".out") for p in inputs} != set(folder.glob("*.out")):
        raise ValueError(f"{folder} 应含至少两套完整的输入和输出")
    for path in inputs:
        proc = subprocess.run([binary], input=path.read_bytes(), stdout=subprocess.PIPE, timeout=30)
        if proc.returncode:
            raise RuntimeError(f"{path} 运行失败，返回 {proc.returncode}")
        answer = path.with_suffix(".out")
        if checker.exists():
            result = binary.with_suffix(".out")
            result.write_bytes(proc.stdout)
            for candidate in (answer, result):
                run([sys.executable, checker, path, candidate], timeout=30)
        else:
            expected = answer.read_text().rstrip()
            actual = proc.stdout.decode().rstrip()
            if actual != expected:
                raise RuntimeError(f"{path} 输出不符\n期望 {expected!r}\n实际 {actual!r}")
    return len(inputs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=["test", "stress", "sanitize", "headers", "examples"])
    parser.add_argument("--rounds", type=int)
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--only", help="单个测试文件名，不含 .cpp")
    args = parser.parse_args()
    defaults = {"test": 5, "stress": 1000, "sanitize": 1000}
    rounds = args.rounds if args.rounds is not None else defaults.get(args.mode, 1)
    if args.jobs < 1 or rounds < 1:
        parser.error("并行度和对拍轮数均应为正整数")
    os.chdir(ROOT)
    sync()
    builder = Builder(args.mode == "sanitize", args.jobs)
    group = os.environ.get("GROUP")
    focused = args.only or group
    if args.mode == "headers" or (args.mode == "test" and not focused):
        builder.headers()
    if args.mode in defaults:
        suites = sorted(TESTS.glob("*.cpp"))
        if args.only:
            suites = [path for path in suites if path.stem == args.only]
        if group:
            suites = [path for path in suites if f'stress("{group}"' in path.read_text()]
        if not suites:
            raise ValueError("没有匹配的测试")
        print(f"编译并运行 {len(suites)} 个测试程序，每组 {rounds} 轮", flush=True)
        for binary in builder.parallel(builder.test_program, suites):
            run_suite(binary, rounds)
        if not focused:
            io = TESTS / "misc_io.cpp"
            local = builder.dir / "tests/misc_io_local"
            builder.compile(io, local, test_source(io), ["-I.", "-DLOCAL"])
            run_suite(local, 1)
    if args.mode == "examples" or (not focused and args.mode in ("test", "sanitize")):
        programs = sorted(EXAMPLES.glob("*.cpp"))
        binaries = builder.parallel(builder.example, programs)
        cases = sum(run_example(binary) for binary in binaries)
        print(f"{len(programs)} 个单文件例题通过 {cases} 组输入", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, RuntimeError, OSError, subprocess.SubprocessError) as exc:
        sys.exit(str(exc))
