"""导出比赛模板片段或完整程序，核对算法与整题中的内嵌实现。"""

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ALGO = ROOT / "algo"
EXAMPLES = ROOT / "examples"
DRIVER = "// 主程序\n"
TEMPLATE = ROOT / "template.cpp"


def environment() -> str:
    """比赛模板中 solve 之前的公共环境，保留末尾空行。"""
    env, marker, _ = TEMPLATE.read_text().partition("void solve()")
    if not marker or not env.startswith("#include <bits/stdc++.h>\n"):
        raise ValueError("template.cpp 缺少公共环境或 void solve()")
    return env


def source(name: str) -> Path:
    path = (ALGO / (name.removesuffix(".hpp") + ".hpp")).resolve()
    if not path.is_relative_to(ALGO) or not path.is_file():
        raise ValueError(f"找不到算法 {name}，请使用 graph/dinic 形式的名称")
    return path


def parts() -> dict[str, list[str]]:
    graph = {}
    for line in (ROOT / "tools/parts.txt").read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        name, *deps = line.split()
        if name in graph or len(set(deps)) != len(deps):
            raise ValueError(f"重复登记 {line}")
        graph[name] = deps
    return graph


def order(names: list[str], graph: dict[str, list[str]]) -> list[str]:
    """只排列整块代码，不解析或改写其中的 C++。"""
    result, seen, active = [], set(), set()

    def visit(name):
        if name in active:
            raise ValueError(f"发现循环引用 {name}")
        if name in seen:
            return
        active.add(name)
        for dep in graph.get(name, []):
            visit(dep)
        active.remove(name)
        result.append(name)
        seen.add(name)

    for name in names:
        visit(name)
    return result


def guard(name: str) -> str:
    key = "ACM_" + name.replace("/", "_").upper()
    return f"#ifndef {key}\n#define {key}\n"


def body(name: str) -> str:
    # 每个文件最后一个保护块是本算法的唯一维护位置。
    text = source(name).read_text(encoding="utf-8")
    _, sep, code = text.partition(guard(name))
    if not sep or not code.endswith("\n#endif\n"):
        raise ValueError(f"{name} 缺少本体保护块或末尾 #endif")
    return code.removesuffix("#endif\n").strip()


def extra_headers(code: str) -> str:
    if "__gnu_pbds" not in code:
        return ""
    headers = "#include <ext/pb_ds/assoc_container.hpp>\n"
    if "tree_order_statistics_node_update" in code:
        headers += "#include <ext/pb_ds/tree_policy.hpp>\n"
    return headers


def for_template(code: str) -> str:
    # 粘贴位置已有 int 宏。只在 PBDS 系统头中临时关闭，随后原样恢复。
    headers = extra_headers(code)
    if not headers:
        return code
    return ('#pragma push_macro("int")\n#undef int\n' + headers
            + '#pragma pop_macro("int")\n\n' + code)


def program(code: str, *, full=False) -> str:
    env = environment()
    if full:
        code += "\n" + TEMPLATE.read_text().removeprefix(env)
    else:
        # 整题只带实际用到的类型别名和常量。
        env = "".join(line for line in env.splitlines(keepends=True)
                      if " = " not in line
                      or re.search(rf"\b{line.split(' = ')[0].split()[-1]}\b", code))
    first, rest = env.split("\n", 1)
    return first + "\n" + extra_headers(code) + rest + code


def render(names, graph, bodies, *, guarded=False):
    chunks = []
    for name in order(names, graph):
        code = bodies(name)
        chunks.append(guard(name) + code + "\n#endif" if guarded else code)
    return "\n\n".join(chunks) + "\n" if chunks else ""


def collisions(names, graph):
    # 同名接口的两版不能混用。每个依赖保留一条最短来源链，便于定位。
    paths = {n: [n] for n in names}
    todo = list(paths)
    for name in todo:
        for dep in graph.get(name, []):
            if dep not in paths:
                paths[dep] = paths[name] + [dep]
                todo.append(dep)
    return [(paths[n], paths[n + "_fast"]) for n in paths if n + "_fast" in paths]


def check_versions(names, graph, full=False):
    conflicts = collisions(names, graph)
    if not conflicts:
        return
    message = ["普通版和优化版重名，请统一以下依赖的版本"]
    for a, b in conflicts:
        message.append("  " + " → ".join(a) + "  /  " + " → ".join(b))
    normal = list(dict.fromkeys(x.removesuffix("_fast") for x in names))
    fast = [x + "_fast" if (ALGO / (x + "_fast.hpp")).is_file() else x for x in normal]
    for roots in [normal] + ([fast] if fast != normal else []):
        if not collisions(roots, graph):
            message.append('  make paste NAME="' + " ".join(roots) + '"' + (" FULL=1" if full else ""))
    raise ValueError("\n".join(message))


def snippet(names, *, full=False):
    normalized = [source(n).relative_to(ALGO).with_suffix("").as_posix() for n in names]
    graph = parts()
    check_versions(normalized, graph, full)
    code = render(normalized, graph, body)
    return program(code, full=True) if full else for_template(code)


def example_parts(path):
    text = path.read_text(encoding="utf-8")
    intro, start, rest = text.partition("#include <bits/stdc++.h>")
    _, marker, driver = rest.partition(DRIVER)
    if not start or not marker or "signed main(" not in driver:
        raise ValueError(f"整题 {path} 缺少系统头、主程序标记或 signed main")
    return intro.rstrip(), driver.strip()


def sync(write=False):
    graph = parts()
    sources = {p.relative_to(ALGO).with_suffix("").as_posix(): p for p in ALGO.rglob("*.hpp")}
    programs = {p.relative_to(ROOT).as_posix(): p for p in EXAMPLES.glob("*.cpp")}
    if unknown := set(graph) - sources.keys() - programs.keys():
        raise ValueError(f"登记了不存在的文件 {unknown}")
    if unlisted := programs.keys() - set(graph):
        raise ValueError(f"例题未登记 {unlisted}")
    for deps in graph.values():
        if missing := set(deps) - sources.keys():
            raise ValueError(f"缺少实现 {missing}")
    bodies = {name: body(name) for name in sources}
    changes = {}
    env = ROOT / "contest.hpp"
    expected = "#pragma once\n\n" + environment().rstrip() + "\n"
    if not env.is_file() or env.read_text() != expected:
        changes[env] = expected
    for name, path in sources.items():
        code = for_template(render([name], graph, bodies.__getitem__, guarded=True))
        if path.read_text() != code:
            changes[path] = code
    for name, path in programs.items():
        intro, driver = example_parts(path)
        code = render(graph[name], graph, bodies.__getitem__)
        code = program(code + ("\n" if code else "") + DRIVER + driver + "\n")
        if intro:
            code = intro + "\n" + code
        if path.read_text() != code:
            changes[path] = code
    if changes and not write:
        changed = ", ".join(str(p.relative_to(ROOT)) for p in changes)
        raise ValueError(f"内嵌实现与原件不一致，请运行 make sync 后检查差异。涉及 {changed}")
    for path, code in changes.items():
        path.write_text(code, encoding="utf-8")
    if write:
        print(f"已同步 {len(changes)} 个文件")


def submission(path: Path) -> str:
    path = path.resolve()
    if path.parent != EXAMPLES or path.suffix != ".cpp" or not path.is_file():
        raise ValueError("请指定 examples 目录下的整题 .cpp")
    sync()
    return path.read_text(encoding="utf-8")


def with_demo(name: str):
    from catalog import catalog, demo

    path = source(name)
    entry = next(e for e in catalog() if e.path == path)
    return environment() + snippet([name]) + "\n" + demo(entry)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("names", nargs="*", help="例如 graph/dinic")
    parser.add_argument("--full", action="store_true", help="附加公共环境、solve 和 signed main")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--standalone", action="store_true", help="含公共环境，不附主函数")
    group.add_argument("--file", type=Path, help="输出完整例题")
    group.add_argument("--sync", action="store_true", help="同步各处内嵌的算法")
    group.add_argument("--check", action="store_true", help="核对算法和例题")
    group.add_argument("--demo", metavar="NAME", help="输出与手册相同的最小可运行程序")
    args = parser.parse_args()
    try:
        if (args.file or args.sync or args.check or args.demo) and (args.names or args.full):
            parser.error("文件操作不能与模板名或 --full 同时使用")
        if args.sync or args.check:
            sync(args.sync)
        elif args.file:
            print(submission(args.file), end="")
        elif args.demo:
            print(with_demo(args.demo), end="")
        elif args.names:
            if args.standalone and args.full:
                parser.error("--standalone 与 --full 不能同时使用")
            prefix = environment() if args.standalone else ""
            print(prefix + snippet(args.names, full=args.full), end="")
        else:
            parser.error("请提供算法名或 --file")
    except (ValueError, OSError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
