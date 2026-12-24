"""枚举小图的所有完美匹配，检查右点到左点的对应关系和总权。"""

from itertools import permutations
from pathlib import Path
from sys import argv

it = iter(map(int, Path(argv[1]).read_text().split()))
n, m = next(it), next(it)
edges = {}
for _ in range(m):
    u, v, w = next(it), next(it), next(it)
    edges[u, v] = max(w, edges.get((u, v), w))


def score(order):
    pairs = list(zip(order, range(1, n + 1)))
    if all(p in edges for p in pairs):
        return sum(edges[p] for p in pairs)


ids = list(range(1, n + 1))
best = max((v for p in permutations(ids) if (v := score(p)) is not None), default=None)
tokens = Path(argv[2]).read_text().split()
if best is None:
    if tokens != ["Impossible"]:
        raise SystemExit("不存在完美匹配")
else:
    value, *order = map(int, tokens)
    if sorted(order) != ids or score(order) != best or value != best:
        raise SystemExit("不是最大权完美匹配")
