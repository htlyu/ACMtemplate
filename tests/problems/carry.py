"""逐祖先累加距离，显式更新与查询邻居。"""

import random

PROGRAMS = ["string_neighbors", "string_subtree"]


def check(run, seed):
    def launch(name, lines, answer):
        run("string_" + name, "\n".join(lines) + "\n", " ".join(map(str, answer)))

    rng = random.Random(seed)
    n = rng.randrange(1, 89)
    order = list(range(2, n + 1))
    rng.shuffle(order)
    order.insert(0, 1)
    p = [0] * (n + 1)
    adj = [[] for _ in p]
    edges = []
    for i, v in enumerate(order[1:], start=1):
        u = order[rng.randrange(i) if seed % 4 else 0]
        p[v] = u
        adj[u].append(v)
        adj[v].append(u)
        edges.append((u, v) if rng.getrandbits(1) else (v, u))
    rng.shuffle(edges)
    a = [0] + [rng.randrange(1, 525011) for _ in range(n)]
    want = [0] * (n + 1)
    for v in range(1, n + 1):
        x = a[v]
        while v:
            want[v] ^= x
            v = p[v]
            x += 1
    launch(
        "subtree", [str(n), " ".join(map(str, a[1:])), " ".join(map(str, p[2:]))], [sum(want)]
    )
    q = rng.randrange(1, 135)
    a = [0] + [rng.randrange(100001) for _ in range(n)]
    data = [f"{n} {q}"] + [f"{u} {v}" for u, v in edges] + [" ".join(map(str, a[1:]))]
    answer = []
    for i in range(q):
        u = rng.randrange(1, n + 1) if i % 5 else 1
        kind = rng.randrange(1, 4) if i else 3
        if kind == 1:
            for v in adj[u]:
                a[v] += 1
            data.append(f"1 {u}")
        elif kind == 2 and a[u] > 0:
            x = rng.randrange(1, a[u] + 1)
            a[u] -= x
            data.append(f"2 {u} {x}")
        else:
            z = 0
            for v in adj[u]:
                z ^= a[v]
            answer.append(z)
            data.append(f"3 {u}")
    launch("neighbors", data, answer)
