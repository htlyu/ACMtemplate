"""枚举小图的所有选边集合，验证两类匹配约束和最优瓶颈。"""

from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
edges = [tuple(next(it) for _ in range(4)) for _ in range(m)]
tokens = Path(argv[2]).read_text().split()


def score(mask):
    used = set()
    maximum = 0
    for i, (a, b, color, w) in enumerate(edges):
        selected = mask >> i & 1
        for vertex in [a, b]:
            key = (vertex, None if selected else color)
            if key in used:
                return None
            used.add(key)
        if selected:
            maximum = max(maximum, w)
    return maximum


best = min((w for mask in range(1 << m) if (w := score(mask)) is not None), default=None)
if best is None:
    if tokens != ["No"]:
        raise SystemExit("无解应输出 No")
else:
    if tokens[0] != "Yes":
        raise SystemExit("存在合法匹配")
    value, count, *chosen = map(int, tokens[1:])
    if len(set(chosen)) != count or len(chosen) != count or any(not 1 <= i <= m for i in chosen):
        raise SystemExit("边号错误")
    if value != best or score(sum(1 << (i - 1) for i in chosen)) != best:
        raise SystemExit("不是最优合法匹配")
