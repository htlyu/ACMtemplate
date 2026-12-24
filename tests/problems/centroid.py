from random import Random

PROGRAMS = ["tree_pairs"]


def check(run, seed):
    g = Random(seed)
    rows, answer = [], []
    for _ in range(g.randint(1, 5)):
        n = g.randint(1, 23)
        k = g.choice([0, -1, 1, 2**63 - 1, -(2**63), g.randint(-100, 100)])
        vertices = list(range(1, n + 1))
        g.shuffle(vertices)
        rows.append(f"{n} {k}")
        parent = [0] * (n + 1)
        weight = [0] * (n + 1)
        edges = []
        for i in range(1, n):
            u, v = vertices[i], vertices[g.randrange(i)]
            parent[u] = v
            weight[u] = g.choice([-(2**63), 2**63 - 1, -1, 1, g.randint(-100, 100)])
            edges.append((u, v, weight[u]))
        g.shuffle(edges)
        rows.extend(f"{u} {v} {w}" for u, v, w in edges)
        ans = 0
        for u in range(1, n + 1):
            d, x, total = {}, u, 0
            while x:
                d[x] = total
                total += weight[x]
                x = parent[x]
            for v in range(1, u):
                y, total = v, 0
                while y not in d:
                    total += weight[y]
                    y = parent[y]
                ans += total + d[y] <= k
        answer.append(str(ans))
    rows.append("0 0")
    run("tree_pairs", "\n".join(rows) + "\n", "\n".join(answer) + "\n")
