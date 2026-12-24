from random import Random

PROGRAMS = [
    "data_structure_affine",
    "data_structure_edge_product",
    "data_structure_jump",
    "data_structure_lca",
    "data_structure_lct_xor",
]


def check(run, seed):
    rng = Random(seed)
    L = -(1 << 63)
    M = (1 << 63) - 1

    def value():
        return (
            rng.choice([L, M, -1, 0, 1])
            if rng.randrange(4) == 0
            else rng.randint(-(10**14), 10**14)
        )

    def vertex():
        return rng.randint(1, n)

    def parents(x):
        a = [-1] * (n + 1)
        a[x] = 0
        q = [x]
        for u in q:
            for v in sorted(adj[u]):
                if a[v] < 0:
                    a[v] = u
                    q.append(v)
        return a, q

    def path(x, y):
        p, _ = parents(x)
        assert p[y] >= 0
        z = []
        while y:
            z.append(y)
            y = p[y]
        return z

    def link(x, y):
        adj[x].add(y)
        adj[y].add(x)

    def cut(x, y):
        adj[x].discard(y)
        adj[y].discard(x)

    def dispatch(i):
        run(PROGRAMS[i], "\n".join(lines) + "\n", " ".join(map(str, out)))

    n = rng.randint(1, 28)
    q = rng.randint(48, 120)
    adj = [set() for _ in range(n + 1)]
    edges = []
    lines = [f"{n} {q}"]
    out = []
    for i in range(2, n + 1):
        j = rng.randint(1, i - 1)
        edges.append((i, j))
        link(i, j)
        lines.append(f"{i} {j}")
    a = [1] * (n + 1)
    for _ in range(q):
        op = rng.choice("++**//-" if edges else "+*/")
        if op == "-":
            k = rng.randrange(n - 1)
            x, y = edges[k]
            cut(x, y)
            u = rng.choice(parents(x)[1])
            v = rng.choice(parents(y)[1])
            link(u, v)
            edges[k] = (u, v)
            lines.append(f"- {x} {y} {u} {v}")
            continue
        x, y = vertex(), vertex()
        z = path(x, y)
        if op == "/":
            lines.append(f"/ {x} {y}")
            out.append(sum(a[u] for u in z) % 51061)
        else:
            d = value()
            lines.append(f"{op} {x} {y} {d}")
            for i in z:
                a[i] = (a[i] + d if op == "+" else a[i] * d) % 51061
    dispatch(0)

    n = rng.randint(2, 29)
    adj = [set() for _ in range(n + 1)]
    edges = []
    lines = [f"{n} {q}"]
    out = []
    for _ in range(q):
        if not edges or len(edges) < n - 1 and rng.randrange(3) == 0:
            x = vertex()
            p, _ = parents(x)
            y = rng.choice([u for u in range(1, n + 1) if p[u] < 0])
            link(x, y)
            edges.append((x, y))
            lines.append(f"A {x} {y}")
        else:
            x, y = rng.choice(edges)
            if rng.randrange(2):
                x, y = y, x
            cut(x, y)
            out.append(len(parents(x)[1]) * len(parents(y)[1]))
            link(x, y)
            lines.append(f"Q {x} {y}")
    dispatch(1)

    n = rng.randint(1, 170)

    def power():
        return rng.choice([M, 1, 2, rng.randint(1, n)])

    jump = [0] + [power() for _ in range(n)]
    lines = [f"{n} {q}", " ".join(map(str, jump[1:]))]
    out = []
    for _ in range(q):
        i = vertex()
        if rng.randrange(2):
            v = jump[i] = power()
            lines.append(f"0 {i} {v}")
        else:
            lines.append(f"1 {i}")
            k = 0
            while i <= n:
                k += 1
                i += jump[i]
            out.append(k)
    dispatch(2)

    n = rng.randint(1, 35)
    a = [0] * (n + 1)
    lines = [f"{n} {q}"]
    out = []

    def ancestors(i):
        z = []
        while i:
            z.append(i)
            i = a[i]
        return z

    for _ in range(q):
        x, y = vertex(), vertex()
        op = rng.randrange(6)
        root = ancestors(x)[-1]
        if op < 3 and root != ancestors(y)[-1]:
            a[root] = y
            lines.append(f"link {root} {y}")
        elif op == 3 and a[x]:
            a[x] = 0
            lines.append(f"cut {x}")
        else:
            z = set(ancestors(y))
            out.append(next((i for i in ancestors(x) if i in z), 0))
            lines.append(f"lca {x} {y}")
    dispatch(3)

    n = rng.randint(1, 22)
    adj = [set() for _ in range(n + 1)]
    a = [0] + [value() for _ in range(n)]
    lines = [f"{n} {q}", " ".join(map(str, a[1:]))]
    out = []
    for _ in range(q):
        x, y = vertex(), vertex()
        op = rng.choice([0, 0, 1, 1, 2, 3])
        if op == 0:
            y = rng.choice(parents(x)[1])
            v = 0
            for i in path(x, y):
                v ^= a[i]
            out.append(v)
        if op == 1 and parents(x)[0][y] < 0:
            link(x, y)
        if op == 2:
            if adj[x] and rng.randrange(2):
                y = rng.choice(sorted(adj[x]))
            cut(x, y)
        if op == 3:
            y = a[x] = value()
        lines.append(f"{op} {x} {y}")
    dispatch(4)
