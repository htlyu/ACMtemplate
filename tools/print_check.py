"""回读仓库 PDF，核对代码行，再从读出的文本独立编译并执行每个示例。"""

import argparse
import re
import subprocess

from check import Builder, sample_checks
from compare import lock
from docs import ROOT, TITLE, catalog, number, printed
from paste import environment, order, parts, sync


def recover(pdf, expected):
    raw = subprocess.check_output(["pdftotext", "-raw", pdf, "-"]).decode()
    # Poppler 会折叠缩进和对齐空格。带引号的行保留字面量内的全部空白。
    # 整行注释里的全角标点旁会多出空格，注释不影响编译，去掉空格再比。
    def key(line):
        if line.startswith("//"):
            return line.replace(" ", "")
        return line if '"' in line or "'" in line else re.sub(" +", " ", line)

    rows = [s.strip() for s in raw.splitlines()
            if s.strip() and not re.match(r"^ACM / ICPC GNU\+\+20 .*回到目录 \d+$", s)]
    lines = [key(s) for s in rows]
    out = {}
    at = 0
    for name, code in expected.items():
        wanted = [key(s.strip()) for s in code.splitlines() if s.strip()]
        end = len(lines) - len(wanted) + 1
        for i in range(at, end):
            if lines[i] == wanted[0] and lines[i:i + len(wanted)] == wanted:
                at = i + len(wanted)
                out[name] = "\n".join(lines[k] if rows[k].startswith("//") else rows[k]
                                      for k in range(i, at)) + "\n"
                break
        else:
            raise ValueError(f"印刷代码与模板的行或次序不符 {name}")
    return out


def combine(blocks, checks):
    # 后置条件可借用同册的其他函数。先核对依赖前缀，再将本体各保留一份。
    deps, cores, calls = parts(), {}, []
    for name in order(list(checks), deps):
        code, usage = blocks[name].rsplit("signed main()\n{\n", 1)
        prefix = "".join(cores[k] for k in order([name], deps)[:-1])
        if not code.startswith(prefix) or not usage.endswith("}\n"):
            raise ValueError(f"无法分离印刷依赖与调用 {name}")
        cores[name] = code[len(prefix):]
        if name in checks:
            calls.append(f"[] {{\n{usage[:-2]}assert(({checks[name]}));\n}}();\n")
    return "".join(cores.values()) + "signed main()\n{\n" + "".join(calls) + "}\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--extract", action="store_true", help="只逐行核对，不编译")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("并行度应为正数")
    sync()
    entries = catalog()
    expected = {"env": environment()}
    expected.update((e.name, code) for _, _, e, code in printed(number(entries)))
    blocks = recover(ROOT / (TITLE + ".pdf"), expected)
    env = blocks.pop("env")
    count = sum(s.count("\n") for s in blocks.values())
    print(f"从 PDF 核对公共环境和 {len(blocks)} 个条目，共 {count} 行非空代码和调用", flush=True)
    outputs, checks = sample_checks(entries)
    combined = combine(blocks, checks)
    if args.extract:
        return
    builder = Builder(False, args.jobs)

    def test(name):
        builder.generated("print/" + name, env + blocks[name], expected=outputs.get(name, b""))

    with lock(False):
        builder.parallel(test, blocks)
        builder.generated("print/combined", env + combined)
    print(f"逐份编译运行、{len(outputs)} 个预期输出与 {len(checks)} 项组合检查通过")


if __name__ == "__main__":
    main()
