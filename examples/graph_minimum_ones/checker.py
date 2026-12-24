"""小规模穷举，比较可行性和 1 的最小数量。"""

from itertools import product
from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
limits = [(next(it), next(it), next(it)) for _ in range(m)]
answer = list(map(int, Path(argv[2]).read_text().split()))


def valid(a):
    return all(sum(a[l - 1 : r]) >= k for l, r, k in limits)


best = min((sum(a) for a in product([0, 1], repeat=n) if valid(a)), default=None)
if best is None:
    if answer != [-1]:
        raise SystemExit("无解应输出 -1")
elif len(answer) != n or any(x not in (0, 1) for x in answer):
    raise SystemExit("序列格式错误")
elif not valid(answer) or sum(answer) != best:
    raise SystemExit("限制未满足或 1 的个数未达到最少")
