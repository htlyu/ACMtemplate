from collections import Counter
from random import Random

PROGRAMS = ["offline_colors", "offline_product", "offline_tree_colors"]


def check(run, seed):
    rng = Random(seed)
    for stem in PROGRAMS:
        n = rng.randint(1, 50)
        m = rng.randint(0, 85)
        lo, hi = (0 if stem == "offline_product" else -(1 << 63)), (1 << 63) - 1
        domain = [lo, hi, 0, 1, n] + [rng.randint(lo, hi) for _ in range(n // 3)]
        a = [rng.choice(domain) for _ in range(n + 1)]
        data = [f"{n} {m}", " ".join(map(str, a[1:]))]
        expected = []
        if stem == "offline_tree_colors":
            g = [[] for _ in a]
            labels = rng.sample(range(1, n + 1), n)
            for i in range(1, n):
                u, v = labels[i], labels[rng.randrange(i)]
                g[u].append(v)
                g[v].append(u)
                data.append(f"{u} {v}")
        for _ in range(m):
            u, v = rng.randint(1, n), rng.randint(1, n)
            l, r = sorted([u, v])
            if stem == "offline_colors":
                if rng.randrange(2):
                    data.append(f"Q {l} {r}")
                    expected.append(len(set(a[l : r + 1])))
                else:
                    a[u] = rng.choice(domain)
                    data.append(f"R {u} {a[u]}")
            elif stem == "offline_product":
                data.append(f"{l} {r}")
                expected.append(max(x * y for x, y in Counter(a[l : r + 1]).items()))
            else:
                data.append(f"{u} {v}")
                parent = {u: 0}
                bfs = [u]
                for x in bfs:
                    for y in g[x]:
                        if y not in parent:
                            parent[y] = x
                            bfs.append(y)
                colors = set()
                while v:
                    colors.add(a[v])
                    v = parent[v]
                expected.append(len(colors))
        run(stem, "\n".join(data) + "\n", "\n".join(map(str, expected)))
