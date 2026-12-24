"""换根重建、逐边改权与逐点赋值。"""

import random

PROGRAMS = ["tree_hld", "tree_qtree", "data_structure_assign"]


def check(run, seed):
    def solve(name, lines, answers, _):
        run(name, "\n".join(lines) + "\n", " ".join(map(str, answers)))

    def generate(g):
        n = g.randint(1, 38)
        ids = list(range(1, n + 1))
        g.shuffle(ids)
        e = [(ids[i], g.choice(ids[:i])) for i in range(1, n)]
        g.shuffle(e)
        adj = [[] for _ in range(n + 1)]
        for k, (x, y) in enumerate(e):
            adj[x].append((y, k))
            adj[y].append((x, k))
        return n, e, adj

    def path(adj, a, b, start=0):
        line = [a]
        pre = {a: (a, -1)}
        for u in line:
            if u == b:
                break
            for v, i in adj[u]:
                if v not in pre:
                    pre[v] = (u, i)
                    line.append(v)
        nodes = [b]
        edges = []
        while b != a:
            b, i = pre[b]
            edges.append(i)
            nodes.append(b)
        return nodes if not start else edges

    def reroot(g, seed):
        n, e, adj = generate(g)
        root = g.randint(1, n)
        mod = g.choice([1, 7, 1000000007, 1 << 30, g.randint(2, 1 << 30)])
        a = [g.randint(0, 2**31 - 1) for _ in range(n + 1)]
        rows = [f"{n} 80 {root} {mod}", " ".join(map(str, a[1:]))] + [f"{u} {v}" for u, v in e]
        ans = []
        sub = [[] for _ in range(n + 1)]
        for u in range(1, n + 1):
            for p in path(adj, root, u):
                sub[p].append(u)
        for _ in range(80):
            op = g.randint(1, 4)
            x = g.randint(1, n)
            row = f"{op} {x}"
            if op <= 2:
                y = g.randint(1, n)
                row += f" {y}"
                span = path(adj, x, y)
            else:
                span = sub[x]
            if op % 2:
                z = g.randint(0, 2**31 - 1)
                row += f" {z}"
                for u in span:
                    a[u] += z
            else:
                ans.append(sum(a[u] for u in span) % mod)
            rows.append(row)
        solve("tree_hld", rows, ans, seed)

    def qtree(g, seed):
        rows = ["3"]
        ans = []

        def weight():
            return g.choice([-(1 << 63), (1 << 63) - 1, g.randint(-10000, 10000)])

        for _ in range(3):
            n, e, adj = generate(g)
            w = [weight() for _ in e]
            rows.append(str(n))
            rows.extend(f"{u} {v} {d}" for (u, v), d in zip(e, w))
            for _ in range(50):
                if n > 1 and g.randrange(3) == 0:
                    k = g.randrange(n - 1)
                    w[k] = weight()
                    rows.append(f"CHANGE {k + 1} {w[k]}")
                else:
                    x = g.randint(1, n)
                    y = g.randint(1, n)
                    rows.append(f"QUERY {x} {y}")
                    ids = path(adj, x, y, 1)
                    ans.append(max([w[i] for i in ids], default=0))
            rows.append("DONE")
        solve("tree_qtree", rows, ans, seed)

    def assignment(g, seed):
        n = g.choice([1, 10**9, (1 << 63) - 1, g.randint(2, 61)])
        rows = [f"{n} 90"]
        live = [(1, n)]
        ans = []
        for _ in range(90):
            l, r = sorted([g.randint(1, n), g.randint(1, n)])
            if g.randrange(6) == 0:
                l = 1
            if g.randrange(6) == 0:
                r = n
            if g.randrange(4) == 0:
                r = l
            v = g.randrange(2)
            rows.append(f"{l} {r} {v + 1}")
            # Remove the overwritten portion from every live interval, leaving disjoint spans.
            fresh = []
            for a, b in live:
                if a < l:
                    fresh.append((a, min(b, l - 1)))
                if b > r:
                    fresh.append((max(a, r + 1), b))
            if v:
                fresh.append((l, r))
            live = fresh
            ans.append(sum(b - a + 1 for a, b in live))
        solve("data_structure_assign", rows, ans, seed)

    g = random.Random(seed)
    reroot(g, seed)
    qtree(g, seed)
    assignment(g, seed)
