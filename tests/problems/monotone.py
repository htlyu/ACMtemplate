from random import Random

PROGRAMS = ["dp_choose", "dp_pairs"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 11)

    def z():
        return g.choice(
            [-(2**63), 2**63 - 1, -1, 0, g.randint(-1000, 1000), g.randint(-(10**18), 10**18)]
        )

    rows = [(z(), z()) for _ in range(n)]
    ans = [None] * (n + 1)
    for s in range(1, 1 << n):
        t = [i for i in range(n) if (s >> i) & 1]
        v = sum(rows[i][0] for i in t) - max(rows[i][1] for i in t)
        k = len(t)
        if ans[k] is None or v > ans[k]:
            ans[k] = v
    data = f"{n}\n" + "".join(f"{x} {y}\n" for x, y in rows)
    run("dp_choose", data, "\n".join(map(str, ans[1:])))
    n = g.randint(1, 34)
    k = g.randint(0, n + 1)
    a = [g.choice([-(2**63), 2**63 - 1, 0, 1, 2, 3, g.randint(-4, 4)]) for _ in range(n)]
    f = [[10**9] * (n + 1) for _ in range(k + 1)]
    f[0][0] = 0
    for i in range(n):
        seen = {}
        v = 0
        for j in range(i, n):
            v += seen.get(a[j], 0)
            seen[a[j]] = seen.get(a[j], 0) + 1
            for t in range(1, k + 1):
                f[t][j + 1] = min(f[t][j + 1], f[t - 1][i] + v)
    data = f"{n} {k}\n" + " ".join(map(str, a)) + "\n"
    run("dp_pairs", data, str(f[k][n] if f[k][n] < 10**9 else -1))
