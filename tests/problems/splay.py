from random import Random

PROGRAMS = ["data_structure_reverse", "data_structure_subtract"]


def check(run, seed):
    rng = Random(seed)
    n = rng.randint(1, 95)
    q = rng.randint(0, 135)
    a = list(range(1, n + 1))
    lines = [f"{n} {q}"]
    for i in range(q):
        l = rng.randint(1, n)
        r = rng.randint(l, n)
        if i % 9 == 0:
            l, r = 1, n
        lines.append(f"{l} {r}")
        a[l - 1 : r] = reversed(a[l - 1 : r])
    run(PROGRAMS[0], "\n".join(lines) + "\n", " ".join(map(str, a)))
    low = -(1 << 63)
    high = (1 << 63) - 1
    special = [low, -1, 0, 1, 2, 3, high, high - 1]
    a = [rng.choice(special) if rng.randrange(2) else rng.randint(0, 10000) for _ in range(n)]
    count = [0] * n
    lines = [f"{n} {q}", " ".join(map(str, a))]
    for _ in range(q):
        c = (
            rng.choice([0, 1, high, high // 2])
            if rng.randrange(3) == 0
            else rng.randint(1, 5000)
        )
        lines.append(str(c))
        for i, v in enumerate(a):
            if v >= c:
                count[i] += 1
                a[i] -= c
    run(PROGRAMS[1], "\n".join(lines) + "\n", " ".join(map(str, count)))
