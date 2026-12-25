from random import Random

PROGRAMS = ["dp_choose"]


def check(run, seed):
    g = Random(seed)
    n = g.randint(1, 11)

    def z():
        return g.choice(
            [-(10**9), 10**9, -1, 0, g.randint(-1000, 1000), g.randint(-(10**18), 10**18)]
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
