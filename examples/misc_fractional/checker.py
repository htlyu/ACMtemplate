"""小数据枚举所有中间停靠站，允许等价最优路径。"""

from decimal import Decimal, getcontext
import sys
from pathlib import Path


def score(path):
    total = gain = last = 0
    for i in path:
        if not last < i <= n:
            sys.exit("路线不是递增的站点编号")
        total += Decimal(abs(x[i] - x[last] - length)).sqrt()
        gain += b[i]
        last = i
    if last != n:
        sys.exit("没有到达终点")
    return total / gain


n, length, *values = map(int, Path(sys.argv[1]).read_text().split())
x, b = [0] + values[::2], [0] + values[1::2]
getcontext().prec = 70
actual = score(list(map(int, Path(sys.argv[2]).read_text().split())))
best = min(score([i + 1 for i in range(n - 1) if mask >> i & 1] + [n])
           for mask in range(1 << (n - 1)))
if abs(actual - best) > best * Decimal("2e-13"):
    sys.exit("总路费与收益之比非最优")
