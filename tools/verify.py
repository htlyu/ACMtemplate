"""在独立目录重放研究期的穷举、边界和反例检查。当前定稿还须运行 make check。"""

import argparse
import os
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

from compare import DATA, ROOT, digest, lock, read_archive

CASES = DATA / "verification.json.xz"
OUT = ROOT / ".build/verify"


def sources():
    cases = read_archive(CASES)
    seen = {}
    for key, row in cases.items():
        if digest(row["source"]) != row["sha"] or not row["args"] or not row["san"]:
            raise ValueError(f"{key} 测试快照不完整")
        signature = (row["sha"], tuple(map(tuple, row["args"])), tuple(map(tuple, row["san"])))
        if signature in seen:
            raise ValueError(f"{key} 与 {seen[signature]} 的程序和参数相同，请合并覆盖编号")
        seen[signature] = key
    return cases


def execute(key, entry, sanitize):
    folder = OUT / ("sanitize" if sanitize else "normal")
    folder.mkdir(exist_ok=True, parents=True)
    source, binary = folder / (key + ".cpp"), folder / key
    source.write_text(entry["source"])
    flags = ["-std=gnu++20", "-D_GLIBCXX_ASSERTIONS", "-UNDEBUG", "-I.", "-O2"]
    if sanitize:
        flags += ["-O1", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                  "-fno-omit-frame-pointer", "-no-pie"]
    compiler = shlex.split(os.getenv("CXX", "g++"))
    log = folder / (key + ".log")
    with lock(False), log.open("w") as output:
        subprocess.run([*compiler, *flags, source, "-o", binary], cwd=ROOT,
                       stdout=output, stderr=subprocess.STDOUT, check=True)
        # tests/test.hpp 会继承外部随机组参数，重放时以归档参数为准。
        env = os.environ.copy()
        for name in ("GROUP", "ROUNDS", "SEED", "CASE_FILE"):
            env.pop(name, None)
        for args in entry["san"] if sanitize else entry["args"]:
            print("$", key, *args, file=output, flush=True)
            subprocess.run([binary, *args], cwd=folder, env=env, stdin=subprocess.DEVNULL,
                           stdout=output, stderr=subprocess.STDOUT, check=True)
    print(key, "通过", log.relative_to(ROOT), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("groups", nargs="*", help="如 sa-prompt kmp-anchor。省略时全部重放")
    parser.add_argument("--list", action="store_true", help="列出复核程序和原编号")
    parser.add_argument("--show", action="store_true", help="打印某个程序的完整源码")
    parser.add_argument("--sanitize", action="store_true", help="以 ASan 和 UBSan 重放消毒参数组")
    parser.add_argument("--jobs", type=int, default=1)
    args = parser.parse_args()
    cases = sources()
    names = args.groups or sorted(cases)
    if not set(names) <= set(cases) or len(set(names)) != len(names) or args.jobs < 1:
        parser.error("程序名重复、未找到或并发数无效，请用 --list 核对")
    if args.list:
        for name in names:
            print(name, *cases[name]["ids"])
    elif args.show:
        if len(names) != 1:
            parser.error("--show 需要一个程序名")
        sys.stdout.write(cases[names[0]]["source"])
    else:
        failed = []
        with ThreadPoolExecutor(args.jobs) as pool:
            tasks = {k: pool.submit(execute, k, cases[k], args.sanitize) for k in names}
            for name, task in tasks.items():
                try:
                    task.result()
                except subprocess.CalledProcessError as error:
                    failed.append(name)
                    print(name, error, file=sys.stderr)
        if failed:
            sys.exit(f"{failed} 重放失败，详见 {OUT} 下的日志")


if __name__ == "__main__":
    main()
