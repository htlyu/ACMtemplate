from itertools import permutations
from random import Random

PROGRAMS = ["graph_assignment"]


def check(run, seed):
    rng = Random(seed)
    lo, hi = -(10**9), 10**9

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
