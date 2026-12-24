"""检查上下界与各点的流量守恒，无解时枚举小网络中的流量。"""

from itertools import product
from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
edges = [tuple(next(it) for _ in range(4)) for _ in range(m)]
tokens = Path(argv[2]).read_text().split()


def valid(flow):
    if len(flow) != m:
        return False
    d = [0] * (n + 1)
    for (u, v, low, high), x in zip(edges, flow):
        if x < low or x > high:
            return False
        d[u] += x
        d[v] -= x
    return not any(d)


if tokens == ["NO"]:
    if any(valid(f) for f in product(*(range(a, b + 1) for _, _, a, b in edges))):
        raise SystemExit("存在可行循环流")
elif tokens[0] != "YES" or not valid(list(map(int, tokens[1:]))):
    raise SystemExit("流量不满足约束")
