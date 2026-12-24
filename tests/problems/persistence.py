"""每次整表复制，按版本重现查询与回滚。"""

import random

PROGRAMS = ["data_structure_history"]


def check(run, seed):
    g = random.Random(seed)
    n = g.randint(1, 50)
    a = [g.choice([g.randint(-100, 100), -(1 << 63), (1 << 63) - 1]) for _ in range(n)]
    q = 90
    rows = [f"{n} {q}", " ".join(map(str, a))]
    versions = [a]
    expected = []
    for pos in range(q):
        l = g.randint(1, n)
        r = g.randint(l, n)
        t = g.randrange(len(versions))
        op = g.choice("CCCQHBQ")
        if op == "C":
            add = g.randint(-(1 << 35), 1 << 35)
            rows.append(f"C {l} {r} {add}")
            b = versions[-1].copy()
            for i in range(l - 1, r):
                b[i] += add
            versions.append(b)
        elif op == "B":
            rows.append(f"B {t}")
            versions = versions[: t + 1]
        else:
            if op == "H":
                rows.append(f"H {l} {r} {t}")
            else:
                rows.append(f"Q {l} {r}")
                t = len(versions) - 1
            expected.append(sum(versions[t][l - 1 : r]))
    run("data_structure_history", "\n".join(rows) + "\n", " ".join(map(str, expected)))
