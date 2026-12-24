"""按已经折返的次数分层松弛。"""

from random import Random

PROGRAMS = ["graph_negate"]


def check(run, seed):
    r = Random(seed)
    n = r.randint(1, 8)
    m = r.randint(0, 16)
    k = r.randint(0, 7)
    e = [(r.randint(1, n), r.randint(1, n), r.randint(0, 50)) for _ in range(m)]
    src = f"{n} {m} {k}\n" + "".join(f"{i} {j} {w}\n" for i, j, w in e)
    inf = 10**60
    cost = [[inf] * (n + 1) for _ in range(k + 1)]
    cost[0][1] = 0
    for _ in range(n * (k + 1) - 1):
        prev = [row[:] for row in cost]
        for layer in range(k + 1):
            for u, v, w in e:
                if prev[layer][u] == inf:
                    continue
                cost[layer][v] = min(cost[layer][v], prev[layer][u] + w)
                if layer < k:
                    cost[layer + 1][v] = min(cost[layer + 1][v], prev[layer][u] - w)
        if prev == cost:
            break
    ans = min(row[n] for row in cost)
    run("graph_negate", src, ans if ans < inf else "IMPOSSIBLE")
