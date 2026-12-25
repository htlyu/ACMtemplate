from random import Random

PROGRAMS = ["data_structure_sequence", "data_structure_powers"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 80)
    q = rng.randint(20, 120)
    a = [0] * n
    lines = [f"{n} {q}"]
    output = []
    L = -(10**9)
    M = 10**9
    special = [L, -1, 0, 1, M, L + 1, M - 1]

    def value():
        return rng.choice(special) if rng.randrange(3) == 0 else rng.randint(-(10**12), 10**12)

    for i in range(q):
        l = rng.randint(1, n)
        r = rng.randint(l, n)
        if i % 6 == 0:
            l, r = 1, n
        op = rng.choice([1, 1, 2, 3]) if i + 1 < q else 3
        if op == 1:
            lo = max(L, L - min(a[l - 1 : r]))
            hi = min(M, M - max(a[l - 1 : r]))
            v = max(lo, min(hi, value()))
            lines.append(f"1 {l} {r} {v}")
            for j in range(l - 1, r):
                a[j] += v
        else:
            lines.append(f"{op} {l} {r}")
            if op == 2:
                a[l - 1 : r] = reversed(a[l - 1 : r])
            else:
                output.append(max(a[l - 1 : r]))
    run(PROGRAMS[0], "\n".join(lines) + "\n", " ".join(map(str, output)))
    n = rng.randint(1, 23)
    # 权重最大约 35^10，数取到 300，答案才在 long long 内。
    a = [rng.randint(-300, 300) for _ in range(n)]
    lines = [f"{n} {q}", " ".join(map(str, a))]
    output = []
    for i in range(q):
        op = rng.choice("IDRQQ") if i + 1 < q else "Q"
        n = len(a)
        if n == 1 and op == "D":
            op = "I"
        if n == 35 and op == "I":
            op = "D"
        l = rng.randint(1, n + (op == "I"))
        if op == "D":
            lines.append(f"D {l}")
            del a[l - 1]
        elif op == "Q":
            r = rng.randint(l, n)
            k = rng.randrange(11)
            if i + 1 == q:
                l, r, k = 1, n, 10
            lines.append(f"Q {l} {r} {k}")
            output.append(sum(v * (j + 1) ** k for j, v in enumerate(a[l - 1 : r])))
        else:
            v = rng.randint(-300, 300)
            lines.append(f"{op} {l} {v}")
            if op == "I":
                a.insert(l - 1, v)
            else:
                a[l - 1] = v
    run(PROGRAMS[1], "\n".join(lines) + "\n", " ".join(map(str, output)))
