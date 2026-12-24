"""枚举所有保留距离的边子集，直接校验树上跳转。"""

from random import Random
from itertools import combinations

from heapq import heappop, heappush

PROGRAMS = ["graph_shortest_tree", "tree_journey"]


def check(run, seed):
    def read(stem, src):
        return run(stem, src).split()

    def lines(rows):
        return "".join(" ".join(map(str, row)) + "\n" for row in rows)

    def sssp(n, s, edges, both=True):
        d = [10**30] * (n + 1)
        d[s] = 0
        for i in range(n):
            old = d[:]
            for u, v, w, *_ in edges:
                d[v] = min(d[v], old[u] + w)
                if both:
                    d[u] = min(d[u], old[v] + w)
            if old == d:
                break
        return d

    def shortest(r):
        n = r.randint(1, 8)
        s = r.randint(1, n)
        edges = [
            (r.randint(1, n), r.randint(1, n), r.randint(0, 8)) for _ in range(r.randint(0, 11))
        ]
        src = f"{n} {len(edges)}\n" + lines(edges) + str(s) + "\n"
        d = sssp(n, s, edges)
        k = sum(x < 10**30 for x in d) - 1
        best = min(
            sum(e[2] for e in candidate)
            for candidate in combinations(edges, k)
            if sssp(n, s, candidate) == d
        )
        value, *ids = map(int, read("graph_shortest_tree", src))
        assert all(1 <= i <= len(edges) for i in ids) and len(ids) == len(set(ids)) == k, (
            src,
            ids,
        )
        chosen = [edges[i - 1] for i in ids]
        assert value == best == sum(e[2] for e in chosen) and sssp(n, s, chosen) == d, (
            src,
            value,
            best,
        )

    def journey(r):
        n = r.randint(1, 20)
        edges = [
            (r.randint(1, v - 1), v, r.randint(0, 100), r.randint(0, 25))
            for v in range(2, n + 1)
        ]
        edges += [
            (r.randint(1, n), r.randint(1, n), r.randint(0, 100), r.randint(0, 25))
            for _ in range(r.randint(0, 25))
        ]
        d = sssp(n, 1, edges)
        k = r.randint(0, 1)
        last = 0
        queries = []
        answers = []
        for _ in range(30):
            u = r.randint(1, n)
            p = r.randint(0, 25)
            queries.append((u, p))
            u = (u + k * last - 1) % n + 1
            p = (p + k * last) % 26
            pool = {u}
            for _ in range(n):
                for a, b, w, h in edges:
                    if h > p and (a in pool or b in pool):
                        pool |= {a, b}
            last = min(d[v] for v in pool)
            answers.append(last)
        src = f"1\n{n} {len(edges)}\n" + lines(edges) + f"30 {k} 25\n" + lines(queries)
        got = list(map(int, read("tree_journey", src)))
        assert got == answers, (src, answers, got)

    shortest(Random(seed))
    journey(Random(seed))

    check_states(run, seed)


def check_states(run, seed):
    """在两种行进状态构成的图上直接搜索。"""
    r = Random(seed)
    cases = r.randint(1, 3)
    rows, results = [str(cases)], []
    for _ in range(cases):
        n, s = r.randint(2, 18), r.randint(1, 100)
        roads = [(r.randrange(1, i), i) for i in range(2, n + 1)]
        for _ in range(r.randint(0, 20)):
            roads.append(tuple(r.sample(range(1, n + 1), 2)))
        g = [[] for _ in range(n + 1)]
        rows.append(f"{n} {len(roads)}")
        for u, v in roads:
            length, height = r.randint(1, 10000), r.randint(0, s)
            rows.append(f"{u} {v} {length} {height}")
            g[u].append((v, length, height))
            g[v].append((u, length, height))
        q, k, last = r.randint(1, 28), r.randint(0, 1), 0
        rows.append(f"{q} {k} {s}")
        for _ in range(q):
            a, b = r.randint(1, n), r.randint(0, s)
            rows.append(f"{a} {b}")
            start = (a + k * last - 1) % n + 1
            water = (b + k * last) % (s + 1)
            pq, seen = [(0, start, True)], set()
            while pq:
                d, u, drive = heappop(pq)
                if u == 1:
                    last = d
                    results.append(str(d))
                    break
                if (u, drive) in seen:
                    continue
                seen.add((u, drive))
                if drive:
                    heappush(pq, (d, u, False))
                for v, length, height in g[u]:
                    if not drive or height > water:
                        heappush(pq, (d if drive else d + length, v, drive))
    run("tree_journey", "\n".join(rows) + "\n", "\n".join(results) + "\n")
