"""穷举糖果数量和二进制序列，比较目标值并校验输出方案。"""

from itertools import product
from random import Random

PROGRAMS = ["graph_candies", "graph_minimum_ones"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 5)
    edges = [(g.randint(1, 5), g.randrange(n), g.randrange(n)) for _ in range(g.randrange(11))]

    # 任一可行方案按值压成 1 至 n 的秩后仍满足全部关系。
    def feasible(a):
        for kind, u, v in edges:
            x, y = a[u], a[v]
            if not (x == y, x < y, x >= y, x > y, x <= y)[kind - 1]:
                return False
        return True

    best = min((sum(a) for a in product(range(1, n + 1), repeat=n) if feasible(a)), default=-1)
    rows = [f"{n} {len(edges)}", *(f"{k} {u + 1} {v + 1}" for k, u, v in edges)]
    run(PROGRAMS[0], "\n".join(rows) + "\n", best)
    n = g.randint(1, 10)
    bounds = []
    for _ in range(g.randrange(16)):
        l = g.randrange(n)
        r = g.randrange(l + 1, n + 1)
        k = g.randint(0, r - l + (seed % 6 == 0))
        bounds.append((l, r, k))

    def valid(a):
        return all(sum(a[l:r]) >= k for l, r, k in bounds)

    best = min((sum(a) for a in product([0, 1], repeat=n) if valid(a)), default=None)
    rows = [f"{n} {len(bounds)}", *(f"{l + 1} {r} {k}" for l, r, k in bounds)]
    ans = list(map(int, run(PROGRAMS[1], "\n".join(rows) + "\n").split()))
    if best is None:
        assert ans == [-1]
    else:
        assert len(ans) == n and set(ans) <= {0, 1} and sum(ans) == best and valid(ans)
