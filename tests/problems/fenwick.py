"""直接排序与受限可达集交。"""

import random

from collections import deque

PROGRAMS = ["offline_kth", "tree_werewolf"]


def check(run, seed):
    def solve(name, lines, answers, _):
        run(name, "\n".join(lines) + "\n", " ".join(map(str, answers)))

    def kth(g, seed):
        n = g.randint(1, 55)

        def value():
            return g.choice(
                [-(1 << 63), (1 << 63) - 1, g.randint(-10, 10), g.randint(-(10**14), 10**14)]
            )

        a = [value() for _ in range(n + 1)]
        rows = [f"{n} 65", " ".join(map(str, a[1:]))]
        ans = []
        for _ in range(65):
            l = g.randint(1, n)
            if g.randrange(2):
                r = g.randint(l, n)
                k = g.randint(1, r - l + 1)
                rows.append(f"Q {l} {r} {k}")
                ans.append(sorted(a[l : r + 1])[k - 1])
            else:
                a[l] = value()
                rows.append(f"C {l} {a[l]}")
        solve("offline_kth", rows, ans, seed)

    def werewolf(g, seed):
        n = g.randint(1, 43)
        m = g.randint(0, 70)
        adj = [[] for _ in range(n + 1)]
        rows = [f"{n} {m} 70"]
        ans = []
        for i in range(m):
            x, y = g.randint(1, n), g.randint(1, n)
            rows.append(f"{x} {y}")
            adj[x].append(y)
            adj[y].append(x)

        def reach(s, a, b):
            if not a <= s <= b:
                return set()
            q = [s]
            seen = {s}
            for u in q:
                for v in adj[u]:
                    if a <= v <= b and v not in seen:
                        seen.add(v)
                        q.append(v)
            return seen

        for _ in range(70):
            x, y, l, r = (g.randint(1, n) for _ in range(4))
            rows.append(f"{x} {y} {l} {r}")
            ans.append(int(bool(reach(x, l, n) & reach(y, 1, r))))
        solve("tree_werewolf", rows, ans, seed)

    g = random.Random(seed)
    kth(g, seed)
    wide_values(run, seed)
    werewolf(g, seed)

    check_states(run, seed)


def check_states(run, seed):
    """在两种行进状态构成的图上直接搜索。"""
    r = random.Random(seed)
    n, m, q = r.randint(1, 20), r.randint(0, 40), r.randint(1, 40)
    g = [[] for _ in range(n + 1)]
    rows, results = [f"{n} {m} {q}"], []
    for _ in range(m):
        u, v = r.randint(1, n), r.randint(1, n)
        rows.append(f"{u} {v}")
        g[u].append(v)
        g[v].append(u)
    for _ in range(q):
        s, t, a, b = (r.randint(1, n) for _ in range(4))
        rows.append(f"{s} {t} {a} {b}")
        todo, seen = deque(), set()
        if s >= a:
            todo.append((s, False))
        while todo:
            u, wolf = todo.popleft()
            if (u, wolf) in seen:
                continue
            seen.add((u, wolf))
            if not wolf and u <= b:
                todo.append((u, True))
            for v in g[u]:
                if v <= b if wolf else v >= a:
                    todo.append((v, wolf))
        results.append(str(int((t, True) in seen)))
    run("tree_werewolf", "\n".join(rows) + "\n", "\n".join(results) + "\n")


def wide_values(run, seed):
    """覆盖全宽赋值、多次改同位置和读写比例极端的历史。"""
    rng = random.Random(seed)
    n, q = rng.randint(1, 150), rng.randint(0, 300)
    low, high = -(1 << 63), (1 << 63) - 1
    values = [low, high, -1, 0, 1] + [rng.randint(low, high) for _ in range(n // 3)]
    a = [rng.choice(values) for _ in range(n + 1)]
    lines = [f"{n} {q}", " ".join(map(str, a[1:]))]
    expected = []
    p = rng.randrange(11)
    for _ in range(q):
        x = rng.randint(1, n)
        if rng.randrange(10) < p:
            a[x] = rng.choice(values)
            lines.append(f"C {x} {a[x]}")
        else:
            x, y = sorted([x, rng.randint(1, n)])
            k = rng.randint(1, y - x + 1)
            lines.append(f"Q {x} {y} {k}")
            expected.append(sorted(a[x : y + 1])[k - 1])
    run("offline_kth", "\n".join(lines) + "\n", " ".join(map(str, expected)))
