"""核对环中每颗珍珠的编号以及瓶颈值，穷举小样例的最优排列。"""

from itertools import permutations, product
from pathlib import Path
from sys import argv

n, *values = map(int, Path(argv[1]).read_text().split())
k, *order = map(int, Path(argv[2]).read_text().split())
if sorted(order) != list(range(1, 2 * n + 1)):
    raise SystemExit("珍珠编号有重复或遗漏")
order = [x - 1 for x in order]
if any(order[2 * i] ^ 1 != order[2 * i + 1] for i in range(n)):
    raise SystemExit("未保留原有连线")


def score(path):
    diff = 0
    for i in range(0, 2 * n, 2):
        diff |= values[path[i - 1]] ^ values[path[i]]
    return (diff & -diff).bit_length() - 1 if diff else 20


if score(order) != k:
    raise SystemExit("输出方案与 k 不符")
for p in permutations(range(n)):
    for dirs in product([0, 1], repeat=n):
        path = [2 * i + (d ^ b) for i, d in zip(p, dirs) for b in (0, 1)]
        if score(path) > k:
            raise SystemExit("存在更优排列")
