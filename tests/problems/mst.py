from random import Random

PROGRAMS = ["tree_mst"]


def check(run, seed):
    r = Random(seed)
    n = r.randint(1, 8)
    edges = []
    if r.randrange(2):
        for v in range(2, n + 1):
            edges.append((r.randrange(1, v), v, r.randint(-10, 10)))
    for _ in range(r.randrange(20)):
        edges.append(
            (
                r.randint(1, n),
                r.randint(1, n),
                r.choice([-(2**63), 2**63 - 1, -1, 0, 1, r.randint(-10000, 10000)]),
            )
        )
    r.shuffle(edges)
    dp = [None] * (1 << n)
    dp[1] = 0
    for mask in range(1, len(dp), 2):
        if dp[mask] is None:
            continue
        for u, v, w in edges:
            x, y = 1 << (u - 1), 1 << (v - 1)
            if bool(mask & x) == bool(mask & y):
                continue
            t = mask | x | y
            value = dp[mask] + w
            if dp[t] is None or value < dp[t]:
                dp[t] = value
    rows = [f"{n} {len(edges)}", *(f"{u} {v} {w}" for u, v, w in edges)]
    run("tree_mst", "\n".join(rows) + "\n", ("orz" if dp[-1] is None else str(dp[-1])) + "\n")
