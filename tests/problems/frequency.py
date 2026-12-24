"""逐祖先统计众数，逐位置模拟区间改色。"""

from random import Random
from collections import Counter

PROGRAMS = ["data_structure_modes", "data_structure_mass_change"]


def check(run, seed):
    def solve(name, rows):
        src = "\n".join(" ".join(map(str, row)) for row in rows) + "\n"
        return list(map(int, run("data_structure_" + name, src).split()))

    g = Random(seed)
    n = g.randint(1, 60)
    V = [1] + g.sample(range(2, n + 1), n - 1)
    par = [0] * (n + 1)
    edges = []
    for i in range(1, n):
        u = V[i]
        par[u] = p = g.choice(V[:i])
        edges.append(g.sample([u, p], 2))
    g.shuffle(edges)
    col = [0] + [g.randint(1, n) for _ in range(n)]
    counts = [Counter() for _ in range(n + 1)]
    for i in range(1, n + 1):
        u = i
        while u:
            counts[u][col[i]] += 1
            u = par[u]
    want = [
        sum(x for x, c in freqs.items() if c == max(freqs.values())) for freqs in counts[1:]
    ]
    assert solve("modes", [[n], col[1:], *edges]) == want, seed
    vals = [-(1 << 63), (1 << 63) - 1] + list(range(-5, 6))
    a = g.choices(vals, k=n)
    before = a.copy()
    ops = []
    for _ in range(g.randint(0, 180)):
        l = g.randint(1, n)
        r = g.randint(l, n)
        x = g.choice(vals) if g.randrange(4) == 0 else g.choice(a[l - 1 : r])
        y = g.choice(vals)
        ops.append([l, r, x, y])
        for i in range(l - 1, r):
            if a[i] == x:
                a[i] = y
    assert solve("mass_change", [[n], before, [len(ops)], *ops]) == a, seed
