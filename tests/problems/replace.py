"""展开全部区间边，每次改边独立重算最短路。"""

from random import Random

PROGRAMS = ["graph_replacement", "graph_segment_paths"]


def check(run, seed):
    # M 是最大边权，INF 表示走不到。
    M, INF = 10**9, 10**18

    def verify(stem, src, ans):
        run(stem, src, " ".join(map(str, ans)))

    def lines(rows):
        return "".join(" ".join(map(str, row)) + "\n" for row in rows)

    def sssp(n, s, edges, both=False):
        d = [INF] * (n + 1)
        d[s] = 0
        for _ in range(1, n):
            prev = d[:]
            for u, v, w in edges:
                d[v] = min(d[v], prev[u] + w)
                if both:
                    d[u] = min(d[u], prev[v] + w)
        return [x if x < INF else -1 for x in d]

    def segment(r):
        n = r.randint(1, 20)
        s = r.randint(1, n)
        ops = []
        edges = []
        for _ in range(r.randint(1, 50)):
            t = r.randint(1, 3)
            x = r.randint(1, n)
            a = r.randint(1, n)
            b = r.randint(a, n)
            w = r.randint(0, 100)
            if r.randrange(8) == 0:
                w = M - w
            if t == 1:
                ops.append([t, x, a, w])
                edges.append((x, a, w))
            else:
                ops.append([t, x, a, b, w])
                for y in range(a, b + 1):
                    edges.append((x, y, w) if t == 2 else (y, x, w))
        src = f"{n} {len(ops)} {s}\n" + lines(ops)
        verify("graph_segment_paths", src, sssp(n, s, edges)[1:])

    def replace(r):
        n = r.randint(1, 10)
        m = r.randint(1, 18)
        e = []
        q = []
        ans = []
        for _ in range(m):
            u = r.randint(1, n)
            v = r.randint(1, n)
            w = r.randint(0, 20)
            e.append((u, v, w if r.randrange(4) else M - w))
        for _ in range(32):
            i = r.randrange(m)
            w = r.choice([-1, 0, r.randint(0, 25), M - r.randint(0, 25)])
            q.append((i + 1, w))
            edges = e[:i] + e[i + 1 :]
            if w >= 0:
                edges.append((*e[i][:2], w))
            ans.append(sssp(n, 1, edges, True)[-1])
        verify("graph_replacement", f"{n} {m} {len(q)}\n" + lines(e) + lines(q), ans)

    segment(Random(seed))
    replace(Random(seed))
