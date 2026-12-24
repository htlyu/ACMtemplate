"""以独立种子生成输入，比较两个程序或调用构造题校验器。"""

import argparse
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path


def command(text):
    parts = shlex.split(text)
    if not parts:
        raise argparse.ArgumentTypeError("命令不能为空")
    return parts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--generator", required=True, type=command, help="末尾追加种子参数")
    parser.add_argument("--candidate", required=True, type=command)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--reference", type=command)
    mode.add_argument("--checker", type=command, help="末尾追加入、输出文件路径")
    parser.add_argument("--seed", type=int, default=20261224)
    parser.add_argument("--rounds", type=int, default=1000)
    parser.add_argument("--timeout", type=float, default=3.0, help="每个进程的秒数上限")
    parser.add_argument("--failures", type=Path, default=Path(".build/failures"))
    args = parser.parse_args()
    if args.rounds <= 0 or args.timeout <= 0:
        parser.error("轮数和超时必须为正")

    def execute(key, cmd, data=b""):
        proc = subprocess.run(cmd, input=data, capture_output=True, timeout=args.timeout)
        files[key] = proc.stdout
        if proc.stderr:
            files[key + ".err"] = proc.stderr
        if proc.returncode:
            raise RuntimeError(f"{shlex.join(cmd)} 返回 {proc.returncode}")
        return proc.stdout

    with tempfile.TemporaryDirectory(prefix="duel-") as tmp:
        source, result = Path(tmp) / "case.in", Path(tmp) / "candidate.out"
        for seed in range(args.seed, args.seed + args.rounds):
            files = {"seed.txt": f"{seed}\n".encode()}
            try:
                data = execute("case.in", [*args.generator, str(seed)])
                out = execute("candidate.out", args.candidate, data)
                if args.reference:
                    expected = execute("reference.out", args.reference, data)
                    if expected.rstrip() != out.rstrip():
                        raise RuntimeError("输出与参考程序不一致")
                else:
                    source.write_bytes(data)
                    result.write_bytes(out)
                    execute("checker.log", [*args.checker, str(source), str(result)])
            except (OSError, RuntimeError, subprocess.TimeoutExpired) as exc:
                args.failures.mkdir(parents=True, exist_ok=True)
                folder = Path(tempfile.mkdtemp(prefix=f"seed-{seed}-", dir=args.failures))
                for name, content in files.items():
                    (folder / name).write_bytes(content)
                message = f"seed={seed}，{exc}\n{shlex.join(sys.argv)}\n"
                (folder / "failure.txt").write_text(message)
                sys.exit(f"{message}反例保存在 {folder}")
    print(f"通过 {args.rounds} 组，起始种子 {args.seed}")


if __name__ == "__main__":
    main()
