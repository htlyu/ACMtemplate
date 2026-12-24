"""核对相邻最小值和最大值构成的多重集，无解时枚举所有边的排列和方向。"""

from collections import Counter
from itertools import permutations, product
from pathlib import Path
from sys import argv

n, *data = map(int, Path(argv[1]).read_text().split())
edges = list(zip(data[: n - 1], data[n - 1 :]))
answer = list(map(int, Path(argv[2]).read_text().split()))
valid = all(a <= b for a, b in edges)
if answer == [-1] and n > 1:
    if valid:
        for order in permutations(edges):
            for direction in product([0, 1], repeat=n - 1):
                walk = [edge[::-1] if rev else edge for edge, rev in zip(order, direction)]
                if all(x[1] == y[0] for x, y in zip(walk, walk[1:])):
                    raise SystemExit("存在可行序列")
else:
    actual = Counter((min(a, b), max(a, b)) for a, b in zip(answer, answer[1:]))
    if not valid or len(answer) != n or actual != Counter(edges):
        raise SystemExit("相邻数对不符")
