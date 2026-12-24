from random import Random

PROGRAMS = ["data_structure_range_components", "data_structure_width"]


def components(n, edges):
    rows = [{i} for i in range(n + 1)]
    for u, v in edges:
        merged = rows[u] | rows[v]
        for k in merged:
            rows[k] = merged
    return sum(min(rows[i]) == i for i in range(1, n + 1))


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 12)
    m = rng.choice([rng.randint(1, 48), 63, 64, 65, 127, 128, 129])
    online = rng.randrange(2)
    edges = [(rng.randint(1, n), rng.randint(1, n)) for _ in range(m)]
    queries = [(0 if online else 1, m - 1 if online else m), (1, 1)]
    for _ in range(rng.randint(5, 50)):
        if online:

            def raw():
                return rng.choice([rng.randrange(2 * m), 2**63 - 1, rng.randrange(2**63)])

            queries.append((raw(), raw()))
        else:
            queries.append((rng.randint(1, m), rng.randint(1, m)))
    lines = [f"{n} {m} {len(queries)} {online}"] + [f"{u} {v}" for u, v in edges + queries]
    last = 0
    want = []
    for l, r in queries:
        if online:
            l, r = (l + last) % m + 1, (r + last) % m + 1
        if l > r:
            l, r = r, l
        last = components(n, edges[l - 1 : r])
        want.append(str(last))
    run(PROGRAMS[0], "\n".join(lines) + "\n", "\n".join(want) + "\n")
    n = rng.randint(1, 9)
    m = rng.randint(0, 20)
    e = [
        (
            rng.randint(1, n),
            rng.randint(1, n),
            rng.choice(
                [-(2**63), 2**63 - 1, rng.randint(-8, 8), rng.randint(-(10**12), 10**12)]
            ),
        )
        for _ in range(m)
    ]
    lines = [f"{n} {m}"] + [f"{x} {y} {w}" for x, y, w in e]
    values = {w for _, _, w in e}
    ans = (
        0
        if n == 1
        else min(
            (
                b - a
                for a in values
                for b in values
                if a <= b and components(n, [(x, y) for x, y, w in e if a <= w <= b]) == 1
            ),
            default=-1,
        )
    )
    run(PROGRAMS[1], "\n".join(lines) + "\n", str(ans) + "\n")
