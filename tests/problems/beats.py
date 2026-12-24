"""逐项核对当前值与历史峰值，枚举所有可选卡牌。"""

from random import Random

PROGRAMS = ["data_structure_cards", "data_structure_beats"]


def check(run, seed):
    M = (1 << 63) - 1
    L = -M - 1

    def query(name, stream):
        return list(map(int, run("data_structure_" + name, stream).split()))

    g = Random(seed)

    def number():
        return g.choice([L, L + 1, M, M - 1, -1, 0, 1, g.randint(L, M)])

    n = g.randint(1, 70)
    q = 80
    a = [number() for i in range(n)]
    h = a.copy()
    inp = f"{n} {q}\n" + " ".join(map(str, a)) + "\n"
    out = []
    for _ in range(q):
        op = g.randint(1, 5)
        l = g.randint(0, n - 1)
        r = g.randint(l + 1, n)
        if g.randrange(3) == 0:
            l = 0
            r = n
        inp += f"{op} {l + 1} {r}"
        if op <= 2:
            v = number()
            if op == 1:
                v = min(M - max(a[l:r]), max(L - min(a[l:r]), v))
            for i in range(l, r):
                a[i] = a[i] + v if op == 1 else min(a[i], v)
                h[i] = max(h[i], a[i])
            inp += f" {v}"
        elif op == 3:
            out.append(sum(a[l:r]))
        elif op == 4:
            out.append(max(a[l:r]))
        else:
            out.append(max(h[l:r]))
        inp += "\n"
    assert query("beats", inp) == out
    p, q, r = (g.randint(0, 8) for i in range(3))
    cards = [
        [number() if g.randrange(4) == 0 else g.randint(-1, 9) for j in range(3)]
        for i in range(g.randint(0, 12))
    ]
    ans = sum(
        all((i > x) + (j > y) + (k > z) >= 2 for x, y, z in cards)
        for i in range(1, p + 1)
        for j in range(1, q + 1)
        for k in range(1, r + 1)
    )
    inp = f"{len(cards)} {p} {q} {r}\n" + "".join(" ".join(map(str, c)) + "\n" for c in cards)
    assert query("cards", inp) == [ans]
