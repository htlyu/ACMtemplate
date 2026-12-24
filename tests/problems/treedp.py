from random import Random

PROGRAMS = ["dp_reroot", "dp_party"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 25)
    pairs = [(i, rng.randrange(i)) for i in range(1, n)]
    rng.shuffle(pairs)
    g = [[] for _ in range(n)]
    for u, v in pairs:
        g[u].append(v)
        g[v].append(u)
    w = [rng.choice([-(2**63), 2**63 - 1, 0, rng.randint(-(10**12), 10**12)]) for _ in range(n)]
    best = None
    for i in range(n):
        d = [-1] * n
        q = [i]
        d[i] = 0
        for x in q:
            for y in g[x]:
                if d[y] < 0:
                    d[y] = d[x] + 1
                    q.append(y)
        value = sum(a * b for a, b in zip(d, w))
        best = value if best is None else max(best, value)
    run(
        "dp_reroot",
        str(n)
        + "\n"
        + " ".join(map(str, w))
        + "\n"
        + "".join(f"{u + 1} {v + 1}\n" for u, v in pairs),
        str(best),
    )
    n = rng.randint(1, 10)
    pairs = [(i, rng.randrange(i)) for i in range(1, n)]
    rng.shuffle(pairs)
    w = [rng.choice([-(2**63), rng.randint(-10000, 10000)]) for _ in range(n)]
    masks = [
        [i for i in range(n) if (m >> i) & 1]
        for m in range(1 << n)
        if all(not ((m >> x) & (m >> y) & 1) for x, y in pairs)
    ]
    q = rng.randint(1, 25)
    data = [f"{n} {q}", " ".join(map(str, w))] + [f"{u + 1} {v + 1}" for u, v in pairs]
    answers = []
    for _ in range(q):
        i = rng.randrange(n)
        w[i] = rng.choice([-(2**63), 0, rng.randint(-(10**10), 10**10)])
        data.append(f"{i + 1} {w[i]}")
        answers.append(max(sum(w[v] for v in row) for row in masks))
    run("dp_party", "\n".join(data) + "\n", " ".join(map(str, answers)))
