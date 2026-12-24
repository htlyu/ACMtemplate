"""枚举简单路径并检查嵌套仙人掌。"""

from random import Random

PROGRAMS = ["graph_cactus", "graph_block_paths"]


def check(run, seed):
    M = (1 << 63) - 1

    def blocks(seed):
        r = Random(seed)
        n = r.randint(1, 8)
        m = r.randint(0, 15)
        q = 36
        vertex = lambda: r.randint(1, n)
        value = lambda: r.choice([M, -M - 1, r.randint(-32, 32)])
        w = [0] + [value() for _ in range(n)]
        e = [(vertex(), vertex()) for _ in range(m)]
        g = [set() for _ in w]
        for x, y in e:
            g[x].add(y)
            g[y].add(x)
        src = (
            f"{n} {m} {q}\n"
            + " ".join(map(str, w[1:]))
            + "\n"
            + "".join(f"{x} {y}\n" for x, y in e)
        )
        ans = []
        for _ in range(q):
            op = r.choice("AMCC")
            s = vertex()
            t = value() if op == "C" else vertex()
            src += f"{op} {s} {t}\n"
            if op == "C":
                w[s] = t
                continue
            paths = []

            def dfs(v, seen):
                if v == t:
                    paths.append(seen)
                    return
                for u in g[v] - seen:
                    dfs(u, seen | {u})

            dfs(s, {s})
            if not paths:
                ans.append("0" if op == "M" else "NA")
            elif op == "M":
                ans.append(str(len(set.intersection(*paths))))
            else:
                ans.append(str(min(w[x] for x in set.union(*paths))))
        run("graph_block_paths", src, " ".join(ans))

    def rings(seed):
        r = Random(seed)
        n = r.randint(1, 20)
        e = []

        def add(x, y):
            if r.randrange(2):
                x, y = y, x
            e.append((x, y, r.choice([0, r.randint(0, 50), M])))

        i = 2
        while i <= n:
            j = r.randint(i, min(n, i + 5))
            p = r.randint(1, i - 1)
            if r.randrange(5):
                add(p, i)
            for k in range(i, j):
                add(k, k + 1)
            if r.randrange(4):
                add(j, p)
            if r.randrange(2):
                add(j, j)
            i = j + 1
        r.shuffle(e)
        inf = 10**60
        d = [[inf] * (n + 1) for _ in range(n + 1)]
        for i in range(n + 1):
            d[i][i] = 0
        for x, y, z in e:
            d[x][y] = d[y][x] = min(d[x][y], z)
        for k in range(1, n + 1):
            for i in range(1, n + 1):
                for j in range(1, n + 1):
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j])
        src = f"{n} {len(e)} {n * n}\n" + "".join(f"{x} {y} {z}\n" for x, y, z in e)
        ans = []
        for x in range(1, n + 1):
            for y in range(1, n + 1):
                src += f"{x} {y}\n"
                ans.append(str(d[x][y] if d[x][y] < inf else -1))
        run("graph_cactus", src, " ".join(ans))

    blocks(seed)
    rings(seed)
