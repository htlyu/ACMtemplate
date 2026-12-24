from random import Random

PROGRAMS = ["tree_cut", "tree_colors"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(2, 10)
    adj = [[] for _ in range(n + 1)]
    edges = []
    nodes = list(range(1, n + 1))
    g.shuffle(nodes)
    for i in range(1, n):
        u, v = nodes[i], nodes[g.randrange(i)]
        adj[u].append(v)
        adj[v].append(u)
        edges.append((u, v, g.choice([1, 2, 3, 100000, g.randint(1, 100000)])))
    q = g.randint(1, 8)
    values = []
    for mask in range(1 << len(edges)):
        dsu = list(range(n + 1))
        cost = 0
        for i, (u, v, w) in enumerate(edges):
            if (mask >> i) & 1:
                cost += w
            else:
                a, b = dsu[u], dsu[v]
                dsu = [b if j == a else j for j in dsu]
        reached = {i for i in nodes if dsu[i] == dsu[1]}
        values.append((cost, reached))
    lines = [str(n), *(f"{u} {v} {w}" for u, v, w in edges), str(q)]
    expected = []
    for _ in range(q):
        keys = g.sample(range(2, n + 1), g.randint(1, n - 1))
        lines.append(f"{len(keys)} " + " ".join(map(str, keys)))
        expected.append(str(min(c for c, red in values if red.isdisjoint(keys))))
    run("tree_cut", "\n".join(lines) + "\n", "\n".join(expected) + "\n")
    lines = [str(n), *(f"{u} {v}" for u, v, _ in edges), str(q)]
    expected = []
    for _ in range(q):
        starts = g.sample(nodes, g.randint(1, n))
        speeds = [g.choice([1, 1, 2, 3, 10**6]) for _ in starts]
        targets = g.sample(nodes, g.randint(1, n))
        lines.append(f"{len(starts)} {len(targets)}")
        lines.extend(f"{u} {v}" for u, v in zip(starts, speeds))
        lines.append(" ".join(map(str, targets)))
        color = {u: i for i, u in enumerate(starts, 1)}
        while len(color) < n:
            for i, speed in enumerate(speeds, 1):
                for _ in range(min(speed, n)):
                    add = {
                        v
                        for u, owner in color.items()
                        if owner == i
                        for v in adj[u]
                        if v not in color
                    }
                    if not add:
                        break
                    color.update((v, i) for v in add)
        expected.append(" ".join(str(color[u]) for u in targets))
    run("tree_colors", "\n".join(lines) + "\n", "\n".join(expected) + "\n")
