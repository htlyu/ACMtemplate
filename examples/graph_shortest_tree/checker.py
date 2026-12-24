"""小图枚举所有候选树。接受任意最优边集和任意顺序。"""

from itertools import combinations
from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
edges = [(next(it), next(it), next(it)) for _ in range(m)]
s = next(it)
total, *ids = map(int, Path(argv[2]).read_text().split())


def distances(selected):
    d = [float("inf")] * (n + 1)
    d[s] = 0
    for _ in range(n - 1):
        for i in selected:
            u, v, w = edges[i - 1]
            d[u] = min(d[u], d[v] + w)
            d[v] = min(d[v], d[u] + w)
    return d


def cost(selected):
    return sum(edges[i - 1][2] for i in selected)


all_ids = range(1, m + 1)
target = distances(all_ids)
size = sum(x < float("inf") for x in target) - 1
if len(set(ids)) != size or len(ids) != size or any(i not in all_ids for i in ids):
    raise SystemExit("边号或树边数量错误")
if distances(ids) != target or total != cost(ids):
    raise SystemExit("最短距离或边权和错误")
for other in combinations(all_ids, size):
    if cost(other) < total and distances(other) == target:
        raise SystemExit("存在更轻的最短路径树")
