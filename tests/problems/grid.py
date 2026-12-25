from random import Random

PROGRAMS = ["dp_flips", "dp_dice", "dp_layout", "dp_schedule"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 35)
    windows = []
    t = rng.randrange(3)
    f = {0: 0}
    while t <= 2 * n:
        b = min(t + rng.randrange(6), 2 * n)
        windows.append((t, b))
        for j in range(t, b + 1):
            g = f.copy()
            for x, z in f.items():
                g[j - x] = min(g.get(j - x, z + 1), z + 1)
            f = g
        t = b + 1 + rng.randrange(8)
    data = f"{n} {len(windows)}\n" + "".join(f"{u} {v}\n" for u, v in windows)
    run("dp_flips", data, f"Full\n{f[n]}\n" if n in f else "Hungry\n")
    n = rng.randrange(60)
    m = rng.randrange(12)
    s = "".join(rng.choice("001") if 0 < i < n else "0" for i in range(n + 1))
    best = {0: []}
    q = [0]
    for i in q:
        for j in range(i + 1, min(n, i + m) + 1):
            if s[j] == "0" and j not in best:
                best[j] = best[i] + [j - i]
                q.append(j)
    run("dp_dice", f"{n} {m}\n{s}\n", " ".join(map(str, best.get(n, [-1]))))
    n = rng.randint(1, 55)
    a = [rng.randrange(100000) if rng.randrange(4) else 0 for _ in range(n)]
    t = rng.randint(-(10**7), 10**7)
    h = 10**9
    if seed % 9 == 0:
        n = max(2, n)
        a = [h - n] + [1] * (n - 2) + [h]
        t = h
    elif seed % 9 == 1:
        t = -(10**9)
    p = [0]
    f = [0]
    for i, v in enumerate(a, 1):
        p.append(p[-1] + v)
        f.append(min(f[j] + (p[i] - p[j] - t) ** 2 for j in range(i)))
    run("dp_layout", f"{n} {t}\n" + " ".join(map(str, a)) + "\n", str(f[-1]))
    n = rng.randint(1, 55)
    # 时间和与费用和的乘积要在 long long 内，单项取到 10^7。
    s = rng.randint(-(10**7), 10**7)
    pairs = [
        (rng.randint(-(10**7), 10**7), rng.choice([0, 1, rng.randint(1, 10**7)]))
        for _ in range(n)
    ]
    # 只有最后一项时间非零，前面各项费用很大，最优值很小。
    if seed % 9 == 0:
        n = max(n, 4)
        pairs = [(0, 10**7)] * (n - 1) + [(10**7, 1)]
        s = 0
    elif seed % 9 == 1:
        pairs = [(rng.choice([h, -h]), rng.randrange(1000)) for _ in range(n)]
        s = rng.choice([h, -h])
    T = [0]
    C = [0]
    f = [0]
    for t, c in pairs:
        T.append(T[-1] + t)
        C.append(C[-1] + c)
    for i in range(1, n + 1):
        f.append(min(f[j] + T[i] * (C[i] - C[j]) + s * (C[n] - C[j]) for j in range(i)))
    data = f"{n} {s}\n" + "".join(f"{t} {c}\n" for t, c in pairs)
    run("dp_schedule", data, str(f[-1]))
