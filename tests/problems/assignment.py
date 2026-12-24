from itertools import permutations
from random import Random

PROGRAMS = ["graph_assignment", "graph_balanced"]


def check(run, seed):
    rng = Random(seed)
    lo, hi = -(1 << 63), (1 << 63) - 1

    def weight():
        return rng.choice([lo, hi, -1, 0, 1, rng.randint(-100, 100)])

    n = rng.randint(0, 7)
    ids = list(range(1, n + 1))
    edges = []
    if n:
        for _ in range(rng.randint(0, 2 * n * n)):
            edges.append((rng.choice(ids), rng.choice(ids), weight()))
        if rng.randrange(2):
            edges.extend((i, i, weight()) for i in ids)
    costs = {}
    for i, j, c in edges:
        costs[i, j] = max(costs.get((i, j), c), c)

    def score(p):
        if all(ij in costs for ij in zip(p, ids)):
            return sum(costs[ij] for ij in zip(p, ids))

    value = max((v for p in permutations(ids) if (v := score(p)) is not None), default=None)
    text = f"{n} {len(edges)}\n" + "".join(f"{i} {j} {c}\n" for i, j, c in edges)
    result = run("graph_assignment", text).split()
    if value is None:
        assert result == ["Impossible"]
    else:
        total, *p = map(int, result)
        assert value == total and sorted(p) == ids and score(p) == value

    n = 2 * rng.randrange(5)
    a, b = ([[weight() for _ in range(n)] for _ in range(n)] for _ in range(2))
    # 逐行选择各个空列及其颜色，不使用增广和对偶上界。
    dp = {(0, 0): 0}
    for x, y in zip(a, b):
        nxt = {}
        for (mask, count), value in dp.items():
            for j in range(n):
                bit = 1 << j
                if mask & bit:
                    continue
                for color, z in enumerate((x[j], y[j])):
                    key = (mask | bit, count + color)
                    if key[1] <= n // 2 and (key not in nxt or nxt[key] < value + z):
                        nxt[key] = value + z
        dp = nxt
    text = f"{n}\n" + "".join(" ".join(map(str, row)) + "\n" for row in a + b)
    run("graph_balanced", text, f"{dp[((1 << n) - 1, n // 2)]}\n")
