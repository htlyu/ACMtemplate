from itertools import product
from random import Random

PROGRAMS = ["graph_circulation", "graph_lis"]


def circulation(run, rng):
    n = rng.randint(1, 6)
    edges = []
    if rng.randrange(2):
        for _ in range(rng.randrange(1, 4)):
            u, v = rng.randint(1, n), rng.randint(1, n)
            lo = rng.randrange(4)
            edges.extend([(u, v, lo, lo + rng.randrange(3)), (v, u, max(0, lo - 1), lo + 1)])
    else:
        for _ in range(rng.randrange(9)):
            u, v = rng.randint(1, n), rng.randint(1, n)
            lo = rng.randrange(3)
            edges.append((u, v, lo, lo + rng.randrange(3)))
    rng.shuffle(edges)

    def valid(values):
        if len(values) != len(edges):
            return False
        d = [0] * (n + 1)
        for (u, v, lo, hi), x in zip(edges, values):
            if not lo <= x <= hi:
                return False
            d[u] += x
            d[v] -= x
        return not any(d)

    data = f"{n} {len(edges)}\n" + "".join("%d %d %d %d\n" % edge for edge in edges)
    tok = run("graph_circulation", data).split()
    if tok == ["NO"]:
        assert not any(valid(f) for f in product(*(range(a, b + 1) for _, _, a, b in edges)))
    else:
        assert tok and tok[0] == "YES" and valid([int(x) for x in tok[1:]])


def lis(run, rng):
    data, answer = [], []
    for _ in range(rng.randint(1, 3)):
        n = rng.randint(1, 10)
        a = [rng.randint(-4, 4) for _ in range(n)]
        b = [rng.randint(1, 6) for _ in range(n)]
        c = [rng.randint(1, n) for _ in range(n)]
        if rng.randrange(12) == 0:
            b[rng.randrange(n)] += (1 << 63) - 2 - sum(b)
        data.append(str(n) + "\n" + "".join(" ".join(map(str, x)) + "\n" for x in (a, b, c)))
        order = sorted(range(n), key=lambda i: (c[i], i))
        whole = (1 << n) - 1
        longest, good = 0, []
        for mask in range(1, whole + 1):
            if mask.bit_count() < longest:
                continue
            seq = [a[i] for i in range(n) if mask >> i & 1]
            if any(x >= y for x, y in zip(seq, seq[1:])):
                continue
            if len(seq) > longest:
                longest, good = len(seq), []
            good.append(mask)
        best = None
        for removed in range(1, whole + 1):
            if any(not removed & path for path in good):
                continue
            cost = sum(b[i] for i in range(n) if removed >> i & 1)
            rank = tuple(1 - (removed >> i & 1) for i in order)
            if best is None or (cost, rank) < best[:2]:
                best = cost, rank, removed
        cost, _, mask = best
        ids = [str(i + 1) for i in range(n) if mask >> i & 1]
        answer.append(f"{cost} {len(ids)}\n" + " ".join(ids) + "\n")
    run("graph_lis", str(len(data)) + "\n" + "".join(data), "".join(answer))


def check(run, seed):
    rng = Random(seed)
    circulation(run, rng)
    lis(run, rng)
