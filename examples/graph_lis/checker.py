"""小样例枚举删除集合，独立重算严格 LIS 长度及优先级。"""

from bisect import bisect_left
from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
out = iter(map(int, Path(argv[2]).read_text().split()))


def lis(values):
    tails = []
    for x in values:
        j = bisect_left(tails, x)
        if j == len(tails):
            tails.append(x)
        else:
            tails[j] = x
    return len(tails)


for _ in range(next(it)):
    n = next(it)
    a, b, c = [[next(it) for _ in range(n)] for _ in range(3)]
    priority = sorted(range(n), key=lambda i: (c[i], i))
    length = lis(a)
    best = None
    for mask in range(1 << n):
        if lis(a[i] for i in range(n) if not mask >> i & 1) >= length:
            continue
        cost = sum(b[i] for i in range(n) if mask >> i & 1)
        rank = tuple(not (mask >> i & 1) for i in priority)
        if best is None or (cost, rank) < best[:2]:
            best = (cost, rank, mask)
    cost, count = next(out), next(out)
    indices = [next(out) for _ in range(count)]
    target = [i + 1 for i in range(n) if best[2] >> i & 1]
    if cost != best[0] or count != len(target) or indices != target:
        raise SystemExit("删除代价、数量或优先级不符")
if next(out, None) is not None:
    raise SystemExit("多余输出")
