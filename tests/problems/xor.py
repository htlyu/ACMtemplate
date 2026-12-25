from random import Random

PROGRAMS = ["linear_algebra_range", "linear_algebra_walk"]


def check(run, seed):
    rng = Random(seed)
    hi = (1 << 64) - 1
    values = [0, 1, 1 << 63, hi, hi - 1, rng.getrandbits(64), rng.getrandbits(64)]
    n = rng.randint(1, 12)
    a = [rng.choice(values) if rng.randrange(2) else rng.getrandbits(64) for _ in range(n)]
    a[rng.randrange(n)] = [0, 1 << 63, hi][seed % 3]
    q = [(1, n), (n, n)]
    for _ in range(rng.randrange(16)):
        i = rng.randint(1, n)
        q.append((i, rng.randint(i, n)))
    rng.shuffle(q)
    answers = []
    for l, r in q:
        masks = {0}
        for v in a[l - 1 : r]:
            masks.update([x ^ v for x in masks])
        answers.append(str(max(masks)))
    query = (
        f"{n} {len(q)}\n" + " ".join(map(str, a)) + "\n" + "".join(f"{l} {r}\n" for l, r in q)
    )
    run("linear_algebra_range", query, "\n".join(answers))

    # 图上的边权读进 long long，最大 2^63 - 1。
    hi >>= 1
    values = [v & hi for v in values] + [1 << 62]
    n = rng.randint(1, 10)
    edges = [
        (rng.randint(1, n), rng.randint(1, n), rng.choice(values))
        for _ in range(rng.randrange(17))
    ]
    if seed % 4 == 0:
        edges.extend([(1, n, 0), (1, n, hi), (1, 1, 1 << 62)])
    elif seed % 4 == 1:
        edges.append((n, n, hi))
    elif seed % 4 == 2:
        edges.extend((i, i + 1, rng.choice(values)) for i in range(1, n))
    graph = [[] for _ in range(n + 1)]
    for u, v, w in edges:
        graph[u].append((v, w))
        graph[v].append((u, w))
    states = [(1, 0)]
    seen = set(states)
    for u, x in states:
        for v, w in graph[u]:
            nxt = (v, x ^ w)
            if nxt not in seen:
                seen.add(nxt)
                states.append(nxt)
    best = max((x for v, x in states if v == n), default=-1)
    data = f"{n} {len(edges)}\n" + "".join(f"{u} {v} {w}\n" for u, v, w in edges)
    run("linear_algebra_walk", data, str(best))
